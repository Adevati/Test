#!/usr/bin/env python3
"""Disc targets (concept mock-ups): export the meshes for disc/index.html and check them.

  disc/mesh/<part>.json   every part in disc/disc.scad, in its own frame
  checks                  clashes (hung, and on the spring base: resting and slapped flat),
                          print sizes against the Adventurer 5M's 220 mm bed, masses,
                          the spring's travel and the swing

Usage:  python3 tools/build_disc.py        (needs openscad, trimesh + manifold3d)
"""
import itertools, os, subprocess, sys, tempfile, warnings
from concurrent.futures import ThreadPoolExecutor
import numpy as np
import trimesh

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from build import write_mesh_json             # noqa: E402
from check_stick3 import printed_mass, overlap   # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SCAD = os.path.join(ROOT, "disc", "disc.scad")
OUT = os.path.join(ROOT, "disc", "mesh")

HALO = ["halo_rim", "halo_front", "halo_v", "halo_back", "halo_deck", "halo_bail", "halo_hooks", "halo_strip",
        "halo_bank", "halo_plug", "halo_board", "halo_imu", "halo_switch", "halo_joint", "halo_socket"]
BASE = ["base_plate", "base_rod", "base_bumpers", "base_spring", "base_staples"]
HOOP = ["hoop_rim", "hoop_core", "hoop_front", "hoop_v", "hoop_back", "hoop_spokes", "hoop_bail", "hoop_strip",
        "hoop_bank", "hoop_plug", "hoop_board", "hoop_imu", "hoop_switch", "hoop_joint", "hoop_socket"]
RIG = ["rig_loop", "rig_carabiner"]
PARTS = HALO + BASE + HOOP + RIG

# touching or joined on purpose: glued, screwed, or a part through its hole
EXPECTED = {("hoop_core", "hoop_spokes"), ("hoop_back", "hoop_spokes"), ("halo_front", "halo_v"), ("hoop_front", "hoop_v")}

PETG, TPU, STEEL = 1.27e-3, 1.21e-3, 7.85e-3
# printed: (density, infill); bought: grams (as Light Stick v3)
MASS = {"halo_rim": (PETG, 1), "halo_front": (PETG, 0.3), "halo_v": (PETG, 1), "halo_back": (PETG, 0.25),
        "halo_deck": (PETG, 0.3), "halo_bail": (PETG, 1), "halo_hooks": (PETG, 1),
        "hoop_rim": (PETG, 1), "hoop_core": (PETG, 1), "hoop_front": (PETG, 0.3), "hoop_v": (PETG, 1),
        "hoop_back": (PETG, 0.25), "hoop_spokes": (PETG, 1), "hoop_bail": (PETG, 1),
        "base_plate": (PETG, 0.4), "base_bumpers": (TPU, 1), "base_spring": (TPU, 1), "base_rod": (STEEL, 1)}
BOUGHT = {"bank": 160, "strip": 30, "board": 5, "imu": 2, "switch": 10, "plug": 12, "socket": 15, "joint": 10,
          "wires and screws": 45}
STICK3_G = 688                     # tools/check_stick3.py: the whole stick

# disc.scad
B_PIVOT, B_FLAT, B_TILT = (-66.0, 9.2), 44.2, 20.0
H_EYE, C_EYE = 117 + 6, 197 + 6
C_SPOKE_L = 159.7 - 75 + 3        # one spoke: hub wall to the core ring's web    # top of each bail's eye: it hangs from the carabiner there
CARABINER_Z = -111.2               # bar coordinates: where the eye's top edge rests on the carabiner. Its bottom curve
                                   # (stick.scad rig_dring, r 6 at z -108) is at -111.3 at the eye's faces, 5 mm each side


def run(p):
    with tempfile.TemporaryDirectory() as td:
        tmp = os.path.join(td, "o.stl")
        r = subprocess.run(["openscad", "-o", tmp, "-D", f'part="{p}"', SCAD], capture_output=True, text=True)
        if r.returncode != 0 or not os.path.exists(tmp):
            print(r.stderr[-2000:])
            raise SystemExit(f"openscad failed for {p}")
        m = trimesh.load(tmp, force="mesh")
        write_mesh_json(m, os.path.join(OUT, f"{p}.json"))
        return p, m


def T_base(tilt):
    """disc frame -> ground frame, on the spring base, tilted by tilt degrees about the rod"""
    A = trimesh.transformations.translation_matrix([0, -B_PIVOT[0], B_FLAT - B_PIVOT[1]])
    R = trimesh.transformations.rotation_matrix(np.radians(tilt), [1, 0, 0])
    B = trimesh.transformations.translation_matrix([0, B_PIVOT[0], B_PIVOT[1]])
    return B @ R @ A


def T_hang(eye_top):
    """disc frame -> bar frame: hung from the carabiner. The carabiner hangs in the bar's plane,
    so the eye's hole runs along the bar and the disc faces along it (+x)"""
    R = trimesh.transformations.rotation_matrix(np.radians(90), [0, 0, 1]) @ trimesh.transformations.rotation_matrix(np.radians(90), [1, 0, 0])
    R[2, 3] = CARABINER_Z - eye_top
    return R


def clashes(P, names, label, T=None, extra=()):
    bad = 0
    M = {n: (P[n].copy().apply_transform(T) if T is not None and n not in extra else P[n]) for n in names}
    for a, b in itertools.combinations(names, 2):
        v = overlap(M[a], M[b])
        if v > 0.05:
            tag = "expected" if (a, b) in EXPECTED or (b, a) in EXPECTED else "CHECK"
            bad += tag == "CHECK"
            print(f"  {label}: {a:13s} x {b:13s} {v:9.2f} mm3  {tag}")
    return bad


def mass_of(P, names):
    g, cg = 0.0, np.zeros(3)
    rows = []
    for n in names:
        if n in MASS:
            rho, inf = MASS[n]
            m = P[n]
            w = rho * m.volume if rho == STEEL else printed_mass(m, rho, inf)
            rows.append((n, w))
            g += w
            cg += w * m.center_mass
    return g, cg, rows


def main():
    warnings.filterwarnings("ignore", category=RuntimeWarning)
    os.makedirs(OUT, exist_ok=True)
    P = {}
    with ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as ex:
        for p, m in ex.map(run, PARTS):
            P[p] = m
            print(f"{p:14s} {len(m.faces):7d} faces  watertight={m.is_watertight}  bounds={m.bounds.round(1).tolist()}")

    print("\nClashes (mm3 over 0.05):")
    bad = clashes(P, HALO, "halo")
    bad += clashes(P, HOOP, "hoop")
    disc = ["halo_rim", "halo_front", "halo_back", "halo_bail", "halo_hooks"]
    for tilt, lab in [(B_TILT, "on the base, resting"), (0.0, "on the base, slapped flat")]:
        Q = {n: P[n].copy().apply_transform(T_base(tilt)) for n in disc}
        Q.update({n: P[n] for n in BASE})
        names = disc + [n for n in BASE if not (tilt == 0 and n == "base_spring")]   # flat: the spring is squashed
        bad += clashes(Q, names, lab)
    for d, eye in [(["halo_rim", "halo_front", "halo_back", "halo_bail"], H_EYE),
                   (["hoop_rim", "hoop_core", "hoop_back", "hoop_bail", "hoop_spokes"], C_EYE)]:
        Q = {n: P[n].copy().apply_transform(T_hang(eye)) for n in d}
        Q.update({n: P[n] for n in RIG})
        bad += clashes(Q, d + RIG, "hung", extra=())
    print("  no unexpected clashes" if not bad else f"  {bad} to check")

    # the spring: its top against the disc's back when resting, and how far a slap squashes it
    back = P["halo_back"].copy().apply_transform(T_base(B_TILT))
    sp = P["base_spring"]
    gap = trimesh.proximity.signed_distance(back, sp.vertices[sp.vertices[:, 2] > sp.bounds[1, 2] - 6])
    print(f"\nSpring: rests {sp.bounds[1, 2] - 5:.1f} mm tall; closest point to the disc's back {-gap.max():.2f} mm;"
          f" slapped flat it squashes to {B_FLAT - 27.2 - 5:.1f} mm")
    far = P["halo_rim"].copy().apply_transform(T_base(B_TILT)).bounds[1, 2]
    print(f"Resting tilt {B_TILT:.0f} deg: the far edge is {far:.0f} mm off the ground")

    print("\nPrint sizes (Adventurer 5M bed: 220 x 220 x 220):")
    SPLIT = {"halo_rim": "2 halves, each printed face down", "hoop_rim": "8 pieces: 4 x 90 deg, each in 2 halves",
             "hoop_core": "4 x 90 deg segments (+ one flange each, printed flat)", "hoop_spokes": "3 pieces",
             "halo_hooks": "2 pieces"}
    for n in [k for k in MASS if not k.endswith("_v") and k != "base_rod"]:
        b = P[n].bounds
        ext = b[1] - b[0]
        if n in ("halo_rim",):
            ext = [ext[0], ext[1], ext[2] / 2]
        if n == "hoop_spokes":
            ext = [C_SPOKE_L, 22, 26]
        if n in ("hoop_rim", "hoop_core"):
            r = max(abs(b[0][0]), b[1][0])
            ext = [r, r, ext[2] / (2 if n == "hoop_rim" else 1)]
        ok = all(e <= 220 for e in ext)
        print(f"  {n:13s} {ext[0]:6.1f} x {ext[1]:6.1f} x {ext[2]:5.1f}  {'fits' if ok else 'TOO BIG'}"
              f"{'  (' + SPLIT[n] + ')' if n in SPLIT else ''}")

    print("\nMass (printed estimate + bought parts):")
    bought = sum(BOUGHT.values())
    out = {}
    for lab, names in [("halo", HALO), ("hoop", HOOP), ("base", BASE)]:
        g, cg, rows = mass_of(P, names)
        print(f"  {lab}: " + ", ".join(f"{n.split('_', 1)[1]} {w:.0f} g" for n, w in rows))
        tot = g + (bought if lab != "base" else 0)
        out[lab] = (g, tot)
        print(f"    printed {g:.0f} g" + (f", with the bought parts {tot:.0f} g (stick v3: {STICK3_G} g)" if lab != "base" else ""))

    print("\nFront area and the glow:")
    for lab, ro, rf in [("halo", 100.2, 88.0), ("hoop", 180.7, 170.0)]:
        print(f"  {lab}: outline {np.pi * ro * ro / 100:.0f} cm2, glowing ring seen face on {np.pi * (ro * ro - rf * rf) / 100:.0f} cm2,"
              f" edge band {2 * np.pi * ro * (23.8 if lab == 'halo' else 11.8) / 100:.0f} cm2 all round")
    print("  stick v3 side on: blade 64 x 216 + cap 80 x 35 = 166 cm2 glowing, 288 cm2 with the hilt")

    print("\nHung on the rig (pendulum from the bar axis to the centre of gravity):")
    for lab, d, eye in [("halo", HALO, H_EYE), ("hoop", HOOP, C_EYE)]:
        g, cg, _ = mass_of(P, d)
        L = (eye - cg[1] / g - CARABINER_Z) / 1000      # bar axis to the printed parts' CG, m (the bought parts sit near the centre)
        f = np.sqrt(9.81 / L) / (2 * np.pi)
        print(f"  {lab}: centre {L * 1000:.0f} mm below the bar, swings at about {f:.2f} Hz")
    print("\nAll checks passed." if not bad else "\nSOME CHECKS FAILED")


if __name__ == "__main__":
    main()
