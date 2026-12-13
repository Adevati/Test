#!/usr/bin/env python3
"""Wide ring (concept mock-up): export the meshes for disc/index.html and check them.

  disc/mesh/<part>.json   every part in disc/ring.scad, in its own frame (the ring's, or the ground's for pad_*)
  checks                  clashes (on its own, on the spring base resting and slapped flat, and hung),
                          the spring's contact, print sizes against the Adventurer 5M's 220 mm bed,
                          filament by colour, the glowing area and the swing

Usage:  python3 tools/build_ring.py        (needs openscad, trimesh + manifold3d)
"""
import itertools, os, subprocess, sys, tempfile, warnings
from concurrent.futures import ThreadPoolExecutor
import numpy as np
import trimesh

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from build import write_mesh_json             # noqa: E402
from check_stick3 import printed_mass, overlap   # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SCAD = os.path.join(ROOT, "disc", "ring.scad")
OUT = os.path.join(ROOT, "disc", "mesh")

RING = ["ring_face", "ring_back", "ring_rim", "ring_hub", "ring_cover", "ring_v", "ring_bail", "ring_hinge",
        "ring_strip", "ring_bank", "ring_plug", "ring_board", "ring_imu", "ring_switch", "ring_joint", "ring_socket"]
SHELL = ["ring_face", "ring_back", "ring_rim", "ring_hub", "ring_cover", "ring_bail", "ring_hinge"]
PAD = ["pad_plate", "pad_pin", "pad_bumpers", "pad_spring", "pad_plunger", "pad_stakes"]
FLAT = ["pad_plunger_flat", "pad_spring_flat"]        # the plunger pushed down, for the check only
RIG = ["rig_loop", "rig_carabiner"]
PARTS = RING + PAD + RIG + FLAT

EXPECTED = {("ring_cover", "ring_v")}          # the V is part of the cover
STEEL = 7.85e-3

PETG, TPU = 1.27e-3, 1.21e-3
# printed: (density, infill, colour)
MASS = {"ring_face": (PETG, 1, "natural"), "ring_back": (PETG, 1, "natural"), "ring_rim": (PETG, 0.3, "black"),
        "ring_hub": (PETG, 0.3, "black"), "ring_cover": (PETG, 0.4, "black"), "ring_v": (PETG, 1, "black"),
        "ring_bail": (PETG, 1, "black"), "ring_hinge": (PETG, 1, "black"),
        "pad_plate": (PETG, 0.4, "black"), "pad_pin": (PETG, 1, "black"), "pad_stakes": (PETG, 1, "black"),
        "pad_plunger": (PETG, 1, "black"), "pad_bumpers": (TPU, 1, "TPU")}
BOUGHT = {"bank": 160, "strip": 30, "board": 5, "imu": 2, "switch": 10, "plug": 12, "socket": 15, "joint": 10,
          "wires, screws and paper": 40}
STICK3_G = 688

# ring.scad
H_PIN, ZF, B_TILT = (-148.0, -12.0), 31.0, 20.0
PIN_G = (H_PIN[0], ZF + H_PIN[1])
EYE_TOP, EYE_Z = 184 + 6, 10
CARABINER_Z = -111.2               # bar coordinates: where the eye's top edge rests on the carabiner
QUARTER = {"ring_face": 162.4, "ring_back": 166.6, "ring_rim": 166.6}


def run(p):
    with tempfile.TemporaryDirectory() as td:
        tmp = os.path.join(td, "o.stl")
        r = subprocess.run(["openscad", "-o", tmp, "-D", f'part="{p}"', SCAD], capture_output=True, text=True)
        if r.returncode != 0 or not os.path.exists(tmp):
            print(r.stderr[-2000:])
            raise SystemExit(f"openscad failed for {p}")
        m = trimesh.load(tmp, force="mesh")
        if p not in FLAT:                              # the check-only poses aren't shown in the viewer
            write_mesh_json(m, os.path.join(OUT, f"{p}.json"))
        return p, m


def T_base(tilt):
    """ring frame -> ground frame, on the spring base, tilted by tilt degrees about the pin"""
    A = trimesh.transformations.translation_matrix([0, -PIN_G[0], ZF - PIN_G[1]])
    R = trimesh.transformations.rotation_matrix(np.radians(tilt), [1, 0, 0])
    B = trimesh.transformations.translation_matrix([0, PIN_G[0], PIN_G[1]])
    return B @ R @ A


def T_hang():
    """ring frame -> bar frame: hung from the carabiner, which hangs in the bar's plane, so the eye's hole
    runs along the bar and the ring faces along it (+x). The eye's middle (ring z 10) is on the carabiner."""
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


def main():
    warnings.filterwarnings("ignore", category=RuntimeWarning)
    os.makedirs(OUT, exist_ok=True)
    P = {}
    with ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as ex:
        for p, m in ex.map(run, PARTS):
            P[p] = m
            print(f"{p:14s} {len(m.faces):7d} faces  watertight={m.is_watertight}  bounds={m.bounds.round(1).tolist()}")

    print("\nClashes (mm3 over 0.05):")
    bad = clashes(P, RING, "ring")
    for tilt, lab in [(B_TILT, "on the base, resting"), (0.0, "on the base, slapped flat")]:
        Q = {n: P[n].copy().apply_transform(T_base(tilt)) for n in SHELL}
        Q.update({n: P[n] for n in PAD})
        if tilt == 0:                                   # slapped flat: the plunger is pushed down
            Q["pad_plunger"], Q["pad_spring"] = P["pad_plunger_flat"], P["pad_spring_flat"]
        bad += clashes(Q, SHELL + PAD, lab)
    Q = {n: P[n].copy().apply_transform(T_hang()) for n in SHELL}
    Q.update({n: P[n] for n in RIG})
    bad += clashes(Q, SHELL + RIG, "hung")
    print("  no unexpected clashes" if not bad else f"  {bad} to check")

    # the plunger: its dome against the back's rib when resting, and how far a slap pushes it down
    back = P["ring_back"].copy().apply_transform(T_base(B_TILT))
    pl = P["pad_plunger"]
    pts = trimesh.sample.sample_surface_even(pl, 40000, seed=1)[0]
    top = pts[pts[:, 2] > pl.bounds[1, 2] - 3]                  # the dome
    gap = trimesh.proximity.signed_distance(back, top)
    sp, spf = P["pad_spring"], P["pad_spring_flat"]
    L_rest, L_flat = sp.bounds[1, 2] - sp.bounds[0, 2], spf.bounds[1, 2] - spf.bounds[0, 2]
    print(f"\nPlunger: its dome is {-gap.max():.2f} mm from the ring's back rib at rest; a slap pushes it down"
          f" {pl.bounds[1, 2] - P['pad_plunger_flat'].bounds[1, 2]:.1f} mm. The spring: {L_rest:.1f} mm long at rest, {L_flat:.1f} mm flat")
    # the force it must hold at rest: the ring's weight about the pin, against the dome's contact
    g_all, cgw = 0.0, np.zeros(3)
    for n in MASS:
        if n.startswith("ring_"):
            w = printed_mass(P[n], MASS[n][0], MASS[n][1]); g_all += w; cgw += w * P[n].center_mass
    for n in ["ring_bank", "ring_plug", "ring_board", "ring_imu", "ring_switch", "ring_joint", "ring_socket", "ring_strip"]:
        w = {"ring_bank": 160, "ring_strip": 30}.get(n, 10); g_all += w; cgw += w * P[n].center_mass
    cg = T_base(B_TILT) @ np.append(cgw / g_all, 1)
    contact = top[np.argmax(gap)]
    F = (g_all + 30) / 1000 * 9.81 * (cg[1] - PIN_G[0]) / (contact[1] - PIN_G[0])
    k_lo, k_hi = F / (64 - L_rest), F / (76 - L_rest)
    print(f"  it holds about {F:.0f} N at rest ({F / 9.81:.1f} kg). A 64 mm (2.5 in) spring then needs about {k_lo:.2f} N/mm,"
          f" a 76 mm (3 in) one {k_hi:.2f} N/mm; flat it pushes {F + k_lo * (L_rest - L_flat):.0f} N or {F + k_hi * (L_rest - L_flat):.0f} N."
          f" Squashed to half its length: {k_lo * 32 / 9.81:.1f} kg or {k_hi * 38 / 9.81:.1f} kg on a scale")
    rest = {n: P[n].copy().apply_transform(T_base(B_TILT)) for n in ["ring_rim", "ring_hinge"]}
    print(f"Resting at {B_TILT:.0f} deg: the far edge is {rest['ring_rim'].bounds[1, 2]:.0f} mm off the ground,"
          f" the near edge {min(m.bounds[0, 2] for m in rest.values()):.1f} mm")

    print("\nPrint sizes (Adventurer 5M bed: 220 x 220 x 220):")
    for n in [k for k in MASS if k != "ring_v"]:
        b = P[n].bounds
        ext = b[1] - b[0]
        note = ""
        if n in QUARTER:
            ext = [QUARTER[n], QUARTER[n], ext[2]]
            note = "  (4 quarters)"
        if n in ("pad_bumpers", "pad_stakes"):
            note = "  (each piece)"
            ext = [18, 18, ext[2]] if n == "pad_bumpers" else [28, 6, 148]
        ok = all(e <= 220 for e in ext)
        print(f"  {n:13s} {ext[0]:6.1f} x {ext[1]:6.1f} x {ext[2]:5.1f}  {'fits' if ok else 'TOO BIG'}{note}")

    print("\nFilament and mass (printed estimate + bought parts):")
    col = {}
    ring_g, cg = 0.0, np.zeros(3)
    for n, (rho, inf, c) in MASS.items():
        w = printed_mass(P[n], rho, inf)
        col.setdefault(c, {})[n] = w
        if n.startswith("ring_"):
            ring_g += w
            cg += w * P[n].center_mass
    for c, d in col.items():
        print(f"  {c}: " + ", ".join(f"{n.split('_', 1)[1]} {w:.0f} g" for n, w in d.items()) + f"  = {sum(d.values()):.0f} g")
    bought = sum(BOUGHT.values())
    print(f"  the ring: printed {ring_g:.0f} g, with the bought parts {ring_g + bought:.0f} g (stick v3: {STICK3_G} g)")
    for c, d in col.items():
        print(f"  two rings and two bases: {c} {2 * sum(d.values()):.0f} g")

    print("\nThe glow:")
    print(f"  the band, face on: {np.pi * (155 ** 2 - 86 ** 2) / 100:.0f} cm2 (r 86 to 155, 69 mm wide); the whole ring {np.pi * 166.6 ** 2 / 100:.0f} cm2")
    print("  stick v3 side on: blade 64 x 216 + cap 80 x 35 = 166 cm2 glowing")

    g, cgy = ring_g + bought, (cg[1] + bought * 0) / (ring_g + bought)   # the bought parts sit near the middle
    L = (EYE_TOP - cgy - CARABINER_Z) / 1000
    print(f"\nHung on the rig: centre {L * 1000:.0f} mm below the bar, swings at about {np.sqrt(9.81 / L) / (2 * np.pi):.2f} Hz")
    print("\nAll checks passed." if not bad else "\nSOME CHECKS FAILED")


if __name__ == "__main__":
    main()
