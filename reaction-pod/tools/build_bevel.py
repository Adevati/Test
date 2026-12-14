#!/usr/bin/env python3
"""Bevel halo (concept mock-up): export the meshes for disc/index.html and check them.

  disc/mesh/<part>.json   every part in disc/bevel.scad (bv_* in the ring's frame, bp_* on the ground)
  checks                  clashes (on its own, the diffuser as it drops on, on the spring base resting and
                          slapped flat, and hung), the spring's contact and force, print sizes against
                          the Adventurer 5M's 220 mm bed, filament by colour, the glowing area, the swing

Usage:  python3 tools/build_bevel.py        (needs openscad, trimesh + manifold3d)
"""
import itertools, os, subprocess, sys, tempfile, warnings
from concurrent.futures import ThreadPoolExecutor
import numpy as np
import trimesh

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from build import write_mesh_json             # noqa: E402
from check_stick3 import printed_mass, overlap   # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SCAD = os.path.join(ROOT, "disc", "bevel.scad")
OUT = os.path.join(ROOT, "disc", "mesh")

RING = ["bv_base", "bv_diffuser", "bv_striker", "bv_v", "bv_strip", "bv_bank", "bv_plug", "bv_board", "bv_imu",
        "bv_switch", "bv_joint", "bv_socket"]
SHELL = ["bv_base", "bv_diffuser", "bv_striker", "bv_v"]
PAD = ["bp_plate", "bp_pin", "bp_bumpers", "bp_spring", "bp_plunger", "bp_stakes"]
RIG = ["rig_loop", "rig_carabiner"]
CHECK_ONLY = ["bp_plunger_flat", "bp_spring_flat", "bv_diffuser_in"]
PARTS = RING + PAD + RIG + CHECK_ONLY
STICK3_G = 688
SAUCER_G = 830                    # the saucer ring (disc/saucer.scad), with its bought parts

# bevel.scad
H_PIN, ZF, B_TILT = (-112.0, -13.5), 45.0, 20.0
PIN_G = (H_PIN[0], ZF + H_PIN[1])
EYE_TOP, EYE_Z = 121 + 6.5, (-20 - 13) / 2
CARABINER_Z = -109.7              # bar coordinates: where the eye's top edge rests on the carabiner (checked below)
GLOW = (86.5, 107.5)              # face on: from the striker's edge to the diffuser's outside
WALL = (0.0, 12.0)                # the diffuser's wall glows from the base's top to the bevel
EXPECTED = {("bv_striker", "bv_v")}

PETG, TPU = 1.27e-3, 1.21e-3
MASS = {"bv_base": (PETG, 0.15, "black"), "bv_diffuser": (PETG, 1, "natural"), "bv_striker": (PETG, 0.4, "black"),
        "bv_v": (PETG, 1, "black"),
        "bp_plate": (PETG, 0.4, "black"), "bp_pin": (PETG, 1, "black"), "bp_stakes": (PETG, 1, "black"),
        "bp_plunger": (PETG, 1, "black"), "bp_bumpers": (TPU, 1, "TPU")}
BOUGHT = {"bank": 160, "strip": 30, "board": 5, "imu": 2, "switch": 10, "plug": 12, "socket": 15, "joint": 10,
          "wires and screws": 20}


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
    Q = {"bv_base": P["bv_base"], "bv_diffuser": P["bv_diffuser_in"]}          # dropped on: lugs in the channels
    bad += clashes(Q, ["bv_base", "bv_diffuser"], "diffuser dropped on")
    Q = {"bv_base": P["bv_base"], "bv_strip": P["bv_strip"], "bv_diffuser": P["bv_diffuser_in"]}
    for dz in [10.0, 20.0, 30.0, 40.0]:                                           # on the way down
        Q["bv_diffuser"] = P["bv_diffuser_in"].copy().apply_transform(trimesh.transformations.translation_matrix([0, 0, dz]))
        bad += clashes(Q, ["bv_base", "bv_strip", "bv_diffuser"], f"diffuser {dz:.0f} mm up")
    up = P["bv_diffuser"].copy().apply_transform(trimesh.transformations.translation_matrix([0, 0, 1.0]))
    v = overlap(P["bv_base"], up)
    print(f"  twisted shut: the lugs hold the diffuser down {'(touching when pulled up 1 mm)' if v > 0 else 'LOOSE'}")
    bad += v <= 0
    turn = P["bv_diffuser"].copy().apply_transform(trimesh.transformations.rotation_matrix(np.radians(1.5), [0, 0, 1]))
    v = overlap(P["bv_striker"], turn)
    print(f"  the striker's keys: {'the diffuser cannot untwist (it hits the keys within 1.5 deg)' if v > 0 else 'DO NOT LOCK'}")
    bad += v <= 0
    for tilt, lab in [(B_TILT, "on the base, resting"), (0.0, "on the base, slapped flat")]:
        Q = {n: P[n].copy().apply_transform(T_base(tilt)) for n in SHELL}
        Q.update({n: P[n] for n in PAD})
        if tilt == 0:
            Q["bp_plunger"], Q["bp_spring"] = P["bp_plunger_flat"], P["bp_spring_flat"]
        bad += clashes(Q, SHELL + PAD, lab)
    # hung: find where the eye's top edge rests on the carabiner, then check
    global CARABINER_Z
    eye = P["bv_base"]
    lo = None
    for z in np.arange(-109.0, -114.01, -0.1):
        CARABINER_Z = z
        if overlap(eye.copy().apply_transform(T_hang()), P["rig_carabiner"]) > 0.05:
            break
        lo = z
    CARABINER_Z = lo
    print(f"  hung: the eye's top edge rests at bar z {lo:.1f} (the carabiner's wire)")
    Q = {n: P[n].copy().apply_transform(T_hang()) for n in SHELL}
    Q.update({n: P[n] for n in RIG})
    bad += clashes(Q, SHELL + RIG, "hung")
    print("  no unexpected clashes" if not bad else f"  {bad} to check")

    # the plunger: its dome against the back at rest, and the spring
    back = P["bv_base"].copy().apply_transform(T_base(B_TILT))
    pl = P["bp_plunger"]
    pts = trimesh.sample.sample_surface_even(pl, 40000, seed=1)[0]
    top = pts[pts[:, 2] > pl.bounds[1, 2] - 3]
    gap = trimesh.proximity.signed_distance(back, top)
    sp, spf = P["bp_spring"], P["bp_spring_flat"]
    L_rest, L_flat = sp.bounds[1, 2] - sp.bounds[0, 2], spf.bounds[1, 2] - spf.bounds[0, 2]
    print(f"\nPlunger: its dome is {-gap.max():.2f} mm from the ring's back at rest; a slap pushes it down"
          f" {pl.bounds[1, 2] - P['bp_plunger_flat'].bounds[1, 2]:.1f} mm. The spring: {L_rest:.1f} mm long at rest, {L_flat:.1f} mm flat")
    g_all, cgw = 0.0, np.zeros(3)
    for n in MASS:
        if n.startswith("bv_"):
            w = printed_mass(P[n], MASS[n][0], MASS[n][1]); g_all += w; cgw += w * P[n].center_mass
    for n, w in [("bv_bank", 160), ("bv_strip", 30)] + [(k, 10) for k in ["bv_plug", "bv_board", "bv_imu", "bv_switch", "bv_joint", "bv_socket"]]:
        g_all += w; cgw += w * P[n].center_mass
    cg_ring = cgw / g_all
    cg = T_base(B_TILT) @ np.append(cg_ring, 1)
    contact = top[np.argmax(gap)]
    F = (g_all + 20) / 1000 * 9.81 * (cg[1] - PIN_G[0]) / (contact[1] - PIN_G[0])
    k_lo, k_hi = F / (64 - L_rest), F / (76 - L_rest)
    print(f"  it holds about {F:.0f} N at rest ({F / 9.81:.1f} kg). A 64 mm (2.5 in) spring then needs about {k_lo:.2f} N/mm,"
          f" a 76 mm (3 in) one {k_hi:.2f} N/mm. Squashed to half its length: {k_lo * 32 / 9.81:.1f} kg or {k_hi * 38 / 9.81:.1f} kg on a scale")
    rest = {n: P[n].copy().apply_transform(T_base(B_TILT)) for n in ["bv_base", "bv_diffuser", "bv_striker"]}
    print(f"Resting at {B_TILT:.0f} deg: the far edge is {max(m.bounds[1, 2] for m in rest.values()):.0f} mm off the ground,"
          f" the near edge {min(m.bounds[0, 2] for m in rest.values()):.1f} mm")

    print("\nPrint sizes (Adventurer 5M bed: 220 x 220 x 220), each turned to its smallest footprint:")
    for n in ["bv_base", "bv_diffuser", "bv_striker", "bp_plate", "bp_plunger", "bp_pin"]:
        ext = bed_fit(P[n])
        ok = all(e <= 220 for e in ext)
        print(f"  {n:13s} {ext[0]:6.1f} x {ext[1]:6.1f} x {ext[2]:5.1f}  {'fits' if ok else 'TOO BIG'}")
        bad += not ok

    print("\nFilament and mass (printed estimate + bought parts):")
    col = {}
    ring_g = 0.0
    for n, (rho, inf, c) in MASS.items():
        w = printed_mass(P[n], rho, inf)
        col.setdefault(c, {})[n] = w
        ring_g += w if n.startswith("bv_") else 0
    for c, d in col.items():
        print(f"  {c}: " + ", ".join(f"{n.split('_', 1)[1]} {w:.0f} g" for n, w in d.items()) + f"  = {sum(d.values()):.0f} g")
    bought = sum(BOUGHT.values())
    print(f"  the ring: printed {ring_g:.0f} g, with the bought parts {ring_g + bought:.0f} g"
          f" (the saucer ring: {SAUCER_G} g, stick v3: {STICK3_G} g)")
    for c, d in col.items():
        print(f"  two rings and two bases: {c} {2 * sum(d.values()):.0f} g")

    print("\nThe glow:")
    a, b = GLOW
    print(f"  face on: {np.pi * (b ** 2 - a ** 2) / 100:.0f} cm2 (r {a:.1f} to {b:.1f}, {b - a:.0f} mm wide);"
          f" the side: {2 * np.pi * b * (WALL[1] - WALL[0]) / 100:.0f} cm2 ({WALL[1] - WALL[0]:.0f} mm tall)."
          f" The striker {2 * 86.5:.0f} mm across. (Stick v3: 166 cm2)")
    print(f"  LEDs: 69 on each level turn ({513.3 * 336 / 360:.0f} mm, r 81.7), 6 in the lift between them: all 144")

    L = (EYE_TOP - cg_ring[1] - CARABINER_Z) / 1000
    print(f"\nHung on the rig: centre {L * 1000:.0f} mm below the bar, swings at about {np.sqrt(9.81 / L) / (2 * np.pi):.2f} Hz;"
          f" its weight sits {cg_ring[2] - EYE_Z:.1f} mm in front of the eye, so the face tips {np.degrees(np.arctan2(cg_ring[2] - EYE_Z, EYE_TOP - cg_ring[1])):.1f} deg")
    print("\nAll checks passed." if not bad else "\nSOME CHECKS FAILED")


if __name__ == "__main__":
    main()
