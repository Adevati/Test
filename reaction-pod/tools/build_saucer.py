#!/usr/bin/env python3
"""Saucer ring (concept mock-up): export the meshes for disc/saucer.html and check them.

  disc/mesh/<part>.json   every part in disc/saucer.scad (sc_* in the ring's frame, sp_* on the ground)
  checks                  clashes (on its own, the hub as it drops in, on the spring base resting and
                          slapped flat, and hung), the spring's contact and force, print sizes against
                          the Adventurer 5M's 220 mm bed, filament by colour, the glowing area, the swing

Usage:  python3 tools/build_saucer.py        (needs openscad, trimesh + manifold3d)
"""
import itertools, os, subprocess, sys, tempfile, warnings
from concurrent.futures import ThreadPoolExecutor
import numpy as np
import trimesh

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from build import write_mesh_json             # noqa: E402
from check_stick3 import printed_mass, overlap   # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SCAD = os.path.join(ROOT, "disc", "saucer.scad")
OUT = os.path.join(ROOT, "disc", "mesh")

RING = ["sc_saucer", "sc_back", "sc_hub", "sc_cover", "sc_v", "sc_bail", "sc_hinge", "sc_ties", "sc_paper",
        "sc_strip", "sc_bank", "sc_plug", "sc_board", "sc_imu", "sc_switch", "sc_joint", "sc_socket"]
SHELL = ["sc_saucer", "sc_back", "sc_hub", "sc_cover", "sc_bail", "sc_hinge", "sc_ties"]
PAD = ["sp_plate", "sp_pin", "sp_bumpers", "sp_spring", "sp_plunger", "sp_stakes"]
RIG = ["rig_loop", "rig_carabiner"]
CHECK_ONLY = ["sp_plunger_flat", "sp_spring_flat", "sc_back_q", "sc_hub_in"]
PARTS = RING + PAD + RIG + CHECK_ONLY
STICK3_G = 688
RING_G = 960                      # the printed wide ring (disc/ring.scad), with its bought parts

# saucer.scad
H_PIN, ZF, B_TILT = (-148.0, -15.0), 29.0, 20.0
PIN_G = (H_PIN[0], ZF + H_PIN[1])
EYE_TOP, EYE_Z = 172 + 6, 1
CARABINER_Z = -111.2              # bar coordinates: where the eye's top edge rests on the carabiner
GLOW = (72.0, 130.4)              # the face glows from the cover's edge to the cone under the saucer's corner
EXPECTED = {("sc_cover", "sc_v")}
PVC = 1.35e-3

PETG, TPU = 1.27e-3, 1.21e-3
MASS = {"sc_back": (PETG, 0.25, "natural"), "sc_hub": (PETG, 0.3, "black"), "sc_cover": (PETG, 0.4, "black"),
        "sc_v": (PETG, 1, "black"), "sc_bail": (PETG, 1, "black"), "sc_hinge": (PETG, 1, "black"),
        "sp_plate": (PETG, 0.4, "black"), "sp_pin": (PETG, 1, "black"), "sp_stakes": (PETG, 1, "black"),
        "sp_plunger": (PETG, 1, "black"), "sp_bumpers": (TPU, 1, "TPU")}
BOUGHT = {"bank": 160, "strip": 30, "board": 5, "imu": 2, "switch": 10, "plug": 12, "socket": 15, "joint": 10,
          "wires, screws, ties and paper": 40}


def run(p):
    with tempfile.TemporaryDirectory() as td:
        tmp = os.path.join(td, "o.stl")
        r = subprocess.run(["openscad", "-o", tmp, "-D", f'part="{p}"', SCAD], capture_output=True, text=True)
        if r.returncode != 0 or not os.path.exists(tmp):
            print(r.stderr[-2000:])
            raise SystemExit(f"openscad failed for {p}")
        m = trimesh.load(tmp, force="mesh")
        if p not in CHECK_ONLY:
            write_mesh_json(m, os.path.join(OUT, f"{p}.json"))
        return p, m


def T_base(tilt):
    """ring frame -> ground frame, on the spring base, tilted by tilt degrees about the pin"""
    A = trimesh.transformations.translation_matrix([0, -PIN_G[0], ZF - PIN_G[1]])
    R = trimesh.transformations.rotation_matrix(np.radians(tilt), [1, 0, 0])
    B = trimesh.transformations.translation_matrix([0, PIN_G[0], PIN_G[1]])
    return B @ R @ A


def T_hang():
    """ring frame -> bar frame, as build_ring.py: the eye's middle on the carabiner, the face along +x"""
    R = trimesh.transformations.rotation_matrix(np.radians(90), [0, 0, 1]) @ trimesh.transformations.rotation_matrix(np.radians(90), [1, 0, 0])
    R[0, 3] = -EYE_Z
    R[2, 3] = CARABINER_Z - EYE_TOP
    return R


def clashes(M, names, label):
    bad = 0
    for a, b in itertools.combinations(names, 2):
        v = overlap(M[a], M[b])
        if v > 0.05:
            tag = "expected" if (a, b) in EXPECTED or (b, a) in EXPECTED else "CHECK"
            bad += tag == "CHECK"
            print(f"  {label}: {a:13s} x {b:13s} {v:9.2f} mm3  {tag}")
    return bad


def bed_fit(m):
    """the smallest footprint over turns about z, and the height"""
    pts = m.vertices[:, :2]
    best = None
    for d in range(0, 90):
        a = np.radians(d)
        q = pts @ np.array([[np.cos(a), -np.sin(a)], [np.sin(a), np.cos(a)]])
        e = q.max(0) - q.min(0)
        if best is None or max(e) < max(best):
            best = e
    return [best[0], best[1], m.extents[2]]


def main():
    warnings.filterwarnings("ignore", category=RuntimeWarning)
    os.makedirs(OUT, exist_ok=True)
    P = {}
    with ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as ex:
        for p, m in ex.map(run, PARTS):
            P[p] = m
            print(f"{p:16s} {len(m.faces):7d} faces  watertight={m.is_watertight}  bounds={m.bounds.round(1).tolist()}")

    print("\nClashes (mm3 over 0.05):")
    bad = clashes(P, RING, "ring")
    Q = dict(P); Q["sc_hub"] = P["sc_hub_in"]                     # dropping in: lugs in the notches
    bad += clashes(Q, ["sc_back", "sc_hub"], "hub dropping in")
    Q = {n: P[n] for n in ["sc_back", "sc_hub"]}
    Q["sc_hub"] = P["sc_hub"].copy().apply_transform(trimesh.transformations.translation_matrix([0, 0, -1.0]))
    v = overlap(Q["sc_back"], Q["sc_hub"])
    print(f"  locked: the lugs and the ledge hold the back {'(touching when pushed 1 mm)' if v > 0 else 'LOOSE'}")
    for tilt, lab in [(B_TILT, "on the base, resting"), (0.0, "on the base, slapped flat")]:
        Q = {n: P[n].copy().apply_transform(T_base(tilt)) for n in SHELL}
        Q.update({n: P[n] for n in PAD})
        if tilt == 0:
            Q["sp_plunger"], Q["sp_spring"] = P["sp_plunger_flat"], P["sp_spring_flat"]
        bad += clashes(Q, SHELL + PAD, lab)
    Q = {n: P[n].copy().apply_transform(T_hang()) for n in SHELL}
    Q.update({n: P[n] for n in RIG})
    bad += clashes(Q, SHELL + RIG, "hung")
    print("  no unexpected clashes" if not bad else f"  {bad} to check")

    # the plunger: its dome against the back's underside at rest, and the spring
    back = P["sc_back"].copy().apply_transform(T_base(B_TILT))
    pl = P["sp_plunger"]
    pts = trimesh.sample.sample_surface_even(pl, 40000, seed=1)[0]
    top = pts[pts[:, 2] > pl.bounds[1, 2] - 3]
    gap = trimesh.proximity.signed_distance(back, top)
    sp, spf = P["sp_spring"], P["sp_spring_flat"]
    L_rest, L_flat = sp.bounds[1, 2] - sp.bounds[0, 2], spf.bounds[1, 2] - spf.bounds[0, 2]
    print(f"\nPlunger: its dome is {-gap.max():.2f} mm from the ring's back at rest; a slap pushes it down"
          f" {pl.bounds[1, 2] - P['sp_plunger_flat'].bounds[1, 2]:.1f} mm. The spring: {L_rest:.1f} mm long at rest, {L_flat:.1f} mm flat")
    saucer_g = P["sc_saucer"].volume * PVC
    g_all, cgw = 0.0, np.zeros(3)
    for n in MASS:
        if n.startswith("sc_"):
            w = printed_mass(P[n], MASS[n][0], MASS[n][1]); g_all += w; cgw += w * P[n].center_mass
    for n, w in [("sc_saucer", saucer_g), ("sc_bank", 160), ("sc_strip", 30)] + [(k, 10) for k in
                 ["sc_plug", "sc_board", "sc_imu", "sc_switch", "sc_joint", "sc_socket", "sc_ties"]]:
        g_all += w; cgw += w * P[n].center_mass
    cg_ring = cgw / g_all
    cg = T_base(B_TILT) @ np.append(cg_ring, 1)
    contact = top[np.argmax(gap)]
    F = (g_all + 30) / 1000 * 9.81 * (cg[1] - PIN_G[0]) / (contact[1] - PIN_G[0])
    k_lo, k_hi = F / (64 - L_rest), F / (76 - L_rest)
    print(f"  it holds about {F:.0f} N at rest ({F / 9.81:.1f} kg). A 64 mm (2.5 in) spring then needs about {k_lo:.2f} N/mm,"
          f" a 76 mm (3 in) one {k_hi:.2f} N/mm. Squashed to half its length: {k_lo * 32 / 9.81:.1f} kg or {k_hi * 38 / 9.81:.1f} kg on a scale")
    rest = {n: P[n].copy().apply_transform(T_base(B_TILT)) for n in ["sc_back", "sc_saucer", "sc_hinge", "sc_ties"]}
    print(f"Resting at {B_TILT:.0f} deg: the far edge is {max(m.bounds[1, 2] for m in rest.values()):.0f} mm off the ground,"
          f" the near edge {min(m.bounds[0, 2] for m in rest.values()):.1f} mm")

    print("\nPrint sizes (Adventurer 5M bed: 220 x 220 x 220), each turned to its smallest footprint:")
    for n in ["sc_back_q", "sc_hub", "sc_cover", "sc_bail", "sc_hinge", "sp_plate", "sp_plunger", "sp_pin"]:
        ext = bed_fit(P[n])
        ok = all(e <= 220 for e in ext)
        note = "  (one of 4 quarters)" if n == "sc_back_q" else ""
        print(f"  {n:13s} {ext[0]:6.1f} x {ext[1]:6.1f} x {ext[2]:5.1f}  {'fits' if ok else 'TOO BIG'}{note}")
        bad += not ok

    print("\nFilament and mass (printed estimate + bought parts):")
    col = {}
    ring_g = 0.0
    for n, (rho, inf, c) in MASS.items():
        w = printed_mass(P[n], rho, inf)
        col.setdefault(c, {})[n] = w
        ring_g += w if n.startswith("sc_") else 0
    for c, d in col.items():
        print(f"  {c}: " + ", ".join(f"{n.split('_', 1)[1]} {w:.0f} g" for n, w in d.items()) + f"  = {sum(d.values()):.0f} g")
    bought = sum(BOUGHT.values()) + saucer_g
    print(f"  the saucer: about {saucer_g:.0f} g of vinyl")
    print(f"  the ring: printed {ring_g:.0f} g, with the saucer and the bought parts {ring_g + bought:.0f} g"
          f" (the printed wide ring: {RING_G} g, stick v3: {STICK3_G} g)")
    for c, d in col.items():
        print(f"  two rings and two bases: {c} {2 * sum(d.values()):.0f} g")

    print("\nThe glow:")
    a, b = GLOW
    print(f"  the face, face on: {np.pi * (b ** 2 - a ** 2) / 100:.0f} cm2 (r {a:.0f} to {b:.0f}, {b - a:.0f} mm wide);"
          f" the whole ring {np.pi * 152.5 ** 2 / 100:.0f} cm2 (the printed wide ring: 522 cm2, stick v3: 166 cm2)")
    print(f"  LEDs: 123 in one turn at r {137.4 - 0.25:.1f} ({2 * np.pi * 137.15:.0f} mm round); 21 left over")

    L = (EYE_TOP - cg_ring[1] - CARABINER_Z) / 1000
    print(f"\nHung on the rig: centre {L * 1000:.0f} mm below the bar, swings at about {np.sqrt(9.81 / L) / (2 * np.pi):.2f} Hz;"
          f" its weight sits {cg_ring[2] - EYE_Z:.1f} mm in front of the eye")
    print("\nAll checks passed." if not bad else "\nSOME CHECKS FAILED")


if __name__ == "__main__":
    main()
