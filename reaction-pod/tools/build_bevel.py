#!/usr/bin/env python3
"""Bevel halo (build version): export the meshes and print files, and check them.

  disc/mesh/<part>.json   every part in disc/bevel.scad, in the ring's frame, for disc/index.html
  disc/stl/print/*.stl    the printed parts, each in its print orientation
  checks                  clashes (with either diffuser, as the PETG one drops on, and hung), the bayonet,
                          the TPU lip, the striker's keys, the seat under the bevel, the feet, the striker's
                          clearance over the electronics, print sizes against the Adventurer 5M's bed,
                          filament for two rings plus the timing gate, the glowing area, the swing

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
STL = os.path.join(ROOT, "disc", "stl", "print")
GATE = os.path.join(ROOT, "gate", "stl", "print")

SHELL = ["bv_base", "bv_diffuser", "bv_striker", "bv_feet", "bv_clamp"]
INSIDE = ["bv_strip", "bv_bank", "bv_plug", "bv_joint", "bv_board", "bv_imu", "bv_switch", "bv_socket"]
RING = SHELL + INSIDE
ALT = ["bv_diffuser_tpu", "bv_foot", "bv_v", "bv_ties"]
RIG = ["rig_loop", "rig_carabiner"]
CHECK_ONLY = ["bv_diffuser_in", "bv_striker_print", "bv_clamp_print"]
PARTS = RING + ALT + RIG + CHECK_ONLY
STICK3_G = 688

# bevel.scad
EYE_TOP, EYE_Z = 121 + 6.5, (-20 - 13) / 2
CARABINER_Z = -109.7              # bar coordinates: where the eye's top edge rests on the carabiner (found below)
GLOW = (86.5, 107.5)              # face on: from the striker's edge to the diffuser's outside
WALL = (0.0, 12.0)                # the diffuser's wall glows from the base's top to the bevel
R_RIM, LIP_R, R_BI = 105.6, 104.0, 83.0
BANK_P, BANK, PLUG_C = (-26, -6), (84, 53.2, 26), (26, 12, 7)   # as bevel.scad
FOOT_BOTTOM, Z_BK = -32.0, -20.0
NECK_D, FOOT_SLOT = 8.0, 2.0      # the foot hole's neck; the cross slot that cuts the foot's barb into 4 prongs
# overlaps that are meant to be there: pair -> the most it can be (mm3). The socket's thread passes through
# the 0.4 mm skin over its hole, which you cut out after printing (pi x 5.5^2 x 0.4 = 38 mm3).
EXPECTED = {("bv_base", "bv_socket"): 40,
            ("bv_clamp", "bv_switch"): 60}     # the clamp's bar grips the box: 0.3 mm over 10 x 19 mm

PETG, TPU = 1.27e-3, 1.21e-3
# part: (density, infill, colour, how many for two rings)
MASS = {"bv_base": (PETG, 0.10, "black", 2), "bv_striker": (PETG, 0.2, "black", 2), "bv_clamp": (PETG, 0.4, "black", 2),
        "bv_diffuser": (PETG, 1, "natural", 2), "bv_diffuser_tpu": (TPU, 1, "TPU", 2), "bv_foot": (TPU, 0.15, "TPU", 8)}
# the timing gate's prints (gate/README.md): file: (infill, colour, how many). The louvers must be black;
# the backs, box and lid can be natural.
GATE_PARTS = {"grid": (0.15, "black", 2), "grid_test": (0.15, "black", 1), "back": (0.25, "natural", 2),
              "box": (0.2, "natural", 1), "lid": (0.2, "natural", 1)}
SPOOL = {"black": 1000, "natural": 1000}
# Sliced (PrusaSlicer 2.7, set to OrcaSlicer's "0.20mm Standard @Flashforge AD5M 0.4 Nozzle" speeds and
# accelerations, Generic PETG 12 mm3/s, Generic TPU 3.5 mm3/s), with the settings in disc/README.md and
# gate/README.md: grams and hours each. The quick estimate above came out about 25 % light for the base.
SLICED = {"bv_base": (231, 7.2), "bv_striker": (108, 3.4), "bv_clamp": (3, 0.2), "bv_diffuser": (67, 1.6),
          "bv_diffuser_tpu": (70, 4.6), "bv_foot": (3.1, 0.25),    # the 4-prong foot: 0.2 g under the first (OrcaSlicer)
          "grid": (83, 3.0), "grid_test": (8, 0.3), "back": (85, 3.1), "box": (106, 3.4), "lid": (9, 0.3)}
BOUGHT = {"bv_bank": 160, "bv_strip": 30, "bv_board": 5, "bv_imu": 2, "bv_switch": 15, "bv_plug": 12, "bv_socket": 15,
          "bv_joint": 10}
# print files: part -> (file, how to print it)
PRINT = {"bv_base": ("base.stl", "black PETG, back down"),
         "bv_striker_print": ("striker.stl", "black PETG, face down"),
         "bv_diffuser": ("diffuser_petg.stl", "natural PETG, bottom edge down"),
         "bv_diffuser_tpu": ("diffuser_tpu.stl", "translucent TPU, bottom edge down"),
         "bv_foot": ("foot.stl", "TPU, pad down, x4 per ring"),
         "bv_clamp_print": ("switch_clamp.stl", "black PETG, bar down")}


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


def T_hang():
    """ring frame -> bar frame, as build_ring.py: the eye's middle on the carabiner, the face along +x"""
    R = trimesh.transformations.rotation_matrix(np.radians(90), [0, 0, 1]) @ trimesh.transformations.rotation_matrix(np.radians(90), [1, 0, 0])
    R[0, 3] = -EYE_Z
    R[2, 3] = CARABINER_Z - EYE_TOP
    return R


def moved(m, dz=0.0, deg=0.0):
    T = trimesh.transformations.rotation_matrix(np.radians(deg), [0, 0, 1])
    T[2, 3] = dz
    return m.copy().apply_transform(T)


def clashes(M, names, label):
    bad = 0
    for a, b in itertools.combinations(names, 2):
        v = overlap(M[a], M[b])
        if v > 0.05:
            tag = "expected" if v <= EXPECTED.get((a, b), EXPECTED.get((b, a), 0)) else "CHECK"
            bad += tag == "CHECK"
            print(f"  {label}: {a:15s} x {b:15s} {v:9.2f} mm3  {tag}")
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


def floating_holes(m):
    """roofs printed over air (flat, facing down, above the bed) with a hole in them: the hole's edge would be
    printed in mid-air. Returns (height, area) for each."""
    n, c = m.face_normals, m.triangles_center
    sel = np.where((n[:, 2] < -0.99) & (c[:, 2] > m.bounds[0, 2] + 0.25))[0]
    if not len(sel):
        return []
    roofs = m.submesh([sel], append=True).split(only_watertight=False)
    return [(r.bounds[0, 2] - m.bounds[0, 2], r.area) for r in roofs if r.area > 0.5 and len(r.outline().entities) > 1]


def foot_squeeze(m):
    """the foot's barb at its widest, with each prong pushed toward the axis until the slots beside it close:
    (its width, its width squeezed). TPU hardly squashes, so the squeezed width is what must pass the neck."""
    best = None
    for z in np.arange(Z_BK + 0.55, Z_BK + 7.0, 0.1):
        s = m.section([0, 0, 1], [0, 0, z])
        if s is None:
            continue
        w = 2 * np.hypot(*s.vertices[:, :2].T).max()
        if best is None or w > best[0]:
            best = (w, s)
    w, s = best
    sq = 0.0
    for loop in s.discrete:
        c = loop[:, :2].mean(0)
        shift = np.where(np.abs(c) > 0.5, -np.sign(c) * FOOT_SLOT / 2, 0.0)
        sq = max(sq, np.hypot(*(loop[:, :2] + shift).T).max())
    return w, 2 * sq


def to_bed(m):
    """sit a print on z = 0, centred"""
    m = m.copy()
    c = m.bounds.mean(0)
    m.apply_translation([-c[0], -c[1], -m.bounds[0, 2]])
    return m


def main():
    warnings.filterwarnings("ignore", category=RuntimeWarning)
    os.makedirs(OUT, exist_ok=True)
    os.makedirs(STL, exist_ok=True)
    P = {}
    with ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as ex:
        for p, m in ex.map(run, PARTS):
            P[p] = m
            print(f"{p:17s} {len(m.faces):7d} faces  watertight={m.is_watertight}  bounds={m.bounds.round(1).tolist()}")
    bad = sum(not P[p].is_watertight for p in PRINT)

    print("\nClashes (mm3 over 0.05):")
    bad += clashes(P, RING, "PETG diffuser")
    Q = dict(P)
    Q["bv_diffuser"] = P["bv_diffuser_tpu"]
    bad += clashes(Q, ["bv_base", "bv_diffuser", "bv_striker", "bv_strip"], "TPU diffuser")
    Q = {"bv_base": P["bv_base"], "bv_strip": P["bv_strip"]}
    for dz in [0.0, 10.0, 20.0, 30.0, 40.0]:                                       # the PETG diffuser on the way down
        Q["bv_diffuser"] = moved(P["bv_diffuser_in"], dz)
        bad += clashes(Q, ["bv_base", "bv_strip", "bv_diffuser"], f"PETG diffuser {dz:.0f} mm up, lugs over the gaps")
    v = overlap(P["bv_base"], moved(P["bv_diffuser"], 1.0))
    print(f"  PETG diffuser twisted shut: {'the lugs hold it down (they touch when it is pulled up 1 mm)' if v > 0 else 'LOOSE'}")
    bad += v <= 0
    v = overlap(P["bv_base"], moved(P["bv_diffuser_tpu"], 1.0))
    print(f"  TPU diffuser: {'its lip holds it down' if v > 0 else 'LOOSE'}; it stretches {R_RIM - LIP_R:.1f} mm"
          f" ({(R_RIM - LIP_R) / LIP_R * 100:.1f} %) to snap over the rim")
    bad += v <= 0
    for n in ["bv_diffuser", "bv_diffuser_tpu"]:
        v = overlap(P["bv_striker"], moved(P[n], 0, 1.5))
        print(f"  the striker's keys and the {n.split('_', 2)[-1] if n.endswith('tpu') else 'PETG'} diffuser:"
              f" {'it cannot turn (it hits the keys within 1.5 deg)' if v > 0 else 'DO NOT LOCK'}")
        bad += v <= 0
    # the seat: let the bevel's inner part sag 0.3 mm and see where it lands
    inner = P["bv_diffuser"].slice_plane([0, 0, 0], [0, 0, 1], cap=True)
    inner = inner.slice_plane([0, 0, 25], [0, 0, 1], cap=True)
    hit = trimesh.boolean.intersection([P["bv_base"], moved(inner, -0.3)], engine="manifold")
    if hit.volume > 0:
        r = np.hypot(*hit.vertices[:, :2].T)
        print(f"  the seat: the bevel's inner edge lands on it after 0.3 mm (r {r.min():.1f} to {r.max():.1f}, all round)")
    else:
        print("  the seat: DOES NOT CATCH the bevel")
        bad += 1
    # the feet: the lowest points, with room to squash
    low = min(P[n].bounds[0, 2] for n in ["bv_base", "bv_socket"])
    fb = P["bv_feet"].bounds[0, 2]
    print(f"  the feet: the ring stands on them at z {fb:.1f}; everything else is {low - fb:.1f} mm higher"
          f" (the back, the socket's flange, the eye), so they can squash 5 mm and more")
    bad += low - fb < 6
    # a foot goes in: squeezed shut, its barb must pass the neck, with room for a hole that prints small
    w, sq = foot_squeeze(P["bv_foot"])
    print(f"  a foot goes in: its barb is {w:.1f} mm, {sq:.1f} mm with its prongs squeezed together, the neck"
          f" {NECK_D:.0f} mm; then {(w - NECK_D) / 2:.1f} mm of it holds behind the neck")
    bad += sq > NECK_D - 0.3
    # the striker over the electronics
    top = max(P[n].bounds[1, 2] for n in ["bv_bank", "bv_joint", "bv_plug", "bv_board", "bv_imu", "bv_switch", "bv_socket", "bv_clamp"])
    rib = P["bv_striker"].bounds[0, 2]
    print(f"  the striker's ribs end {rib - top:.1f} mm above the tallest thing in the bay (the bank and the USB joint on it)")
    bad += rib - top < 3
    # the charging socket's 15 cm cable: from the back of its thread to the tail of its plug in the bank
    sb = P["bv_socket"].bounds
    s_top = np.array([(sb[0, 0] + sb[1, 0]) / 2, (sb[0, 1] + sb[1, 1]) / 2, sb[1, 2]])
    tail = np.array([BANK_P[0] - PLUG_C[0], BANK_P[1] + BANK[1] / 2 - 10, -17.6 + BANK[2] / 2])
    reach = np.linalg.norm(tail - s_top) + 10        # plus a bend at each end
    wire = 150 - 30 - 15                             # the cable less its plug and the socket
    print(f"  the charging socket's cable: {reach:.0f} mm from the socket to its plug's tail, {wire} mm of wire,"
          f" so about {wire - reach:.0f} mm spare to fold beside the plugs")
    bad += wire - reach < 15
    # hung: find where the eye's top edge rests on the carabiner, then check
    global CARABINER_Z
    lo = None
    for z in np.arange(-109.0, -114.01, -0.1):
        CARABINER_Z = z
        if overlap(P["bv_base"].copy().apply_transform(T_hang()), P["rig_carabiner"]) > 0.05:
            break
        lo = z
    CARABINER_Z = lo
    print(f"  hung: the eye's top edge rests at bar z {lo:.1f} (the carabiner's wire)")
    Q = {n: P[n].copy().apply_transform(T_hang()) for n in SHELL}
    Q.update({n: P[n] for n in RIG})
    bad += clashes(Q, SHELL + RIG, "hung")
    print("  no unexpected clashes" if not bad else f"  {bad} to check")

    print("\nPrint files (disc/stl/print), each turned to its smallest footprint on the Adventurer 5M's 220 x 220 bed:")
    for n, (f, how) in PRINT.items():
        m = to_bed(P[n])
        m.export(os.path.join(STL, f))
        ext = bed_fit(m)
        ok = all(e <= 220 for e in ext)
        print(f"  {f:20s} {ext[0]:6.1f} x {ext[1]:6.1f} x {ext[2]:5.1f}  {'fits' if ok else 'TOO BIG'}   {how}")
        bad += not ok
        for z, a in floating_holes(m):
            print(f"    A HOLE IN A ROOF {z:.1f} mm up ({a:.0f} mm2): its edge would print in mid-air")
            bad += 1

    print("\nFilament (sliced; quick estimate in brackets) and print time:")
    use = {}
    for n, (rho, inf, c, k) in MASS.items():
        w = printed_mass(P[n], rho, inf)
        use.setdefault(c, []).append((n.split("_", 1)[1], SLICED[n], w, k))
    for f, (inf, c, k) in GATE_PARTS.items():
        w = printed_mass(trimesh.load(os.path.join(GATE, f + ".stl"), force="mesh"), PETG, inf, wall=1.2)
        use.setdefault(c, []).append(("gate " + f, SLICED[f], w, k))
    for c, items in use.items():
        tot = sum(g * k for _, (g, h), w, k in items)
        hrs = sum(h * k for _, (g, h), w, k in items)
        print(f"  {c}: " + ", ".join(f"{n} {g:.0f} g [{w:.0f}] {h:.1f} h x {k}" for n, (g, h), w, k in items)
              + f"  = {tot:.0f} g, {hrs:.0f} h", end="")
        print(f"  (of {SPOOL[c]} g: {SPOOL[c] - tot:.0f} g left)" if c in SPOOL else "")
        if c in SPOOL:
            bad += tot > 0.9 * SPOOL[c]
    one = sum(SLICED[n][0] for n in ["bv_base", "bv_striker", "bv_clamp", "bv_diffuser"]) + 4 * SLICED["bv_foot"][0]
    print(f"  one ring weighs about {one + sum(BOUGHT.values()):.0f} g with its parts (printed {one:.0f} g); stick v3: {STICK3_G} g")

    print("\nThe glow:")
    a, b = GLOW
    print(f"  face on: {np.pi * (b ** 2 - a ** 2) / 100:.0f} cm2 (r {a:.1f} to {b:.1f}, {b - a:.0f} mm wide);"
          f" the side: {2 * np.pi * b * (WALL[1] - WALL[0]) / 100:.0f} cm2 ({WALL[1] - WALL[0]:.0f} mm tall)."
          f" The striker {2 * 86.5:.0f} mm across. (Stick v3: 166 cm2)")
    print(f"  LEDs: 69 on each level turn ({513.3 * 336 / 360:.0f} mm, r 81.7), 6 in the climb between them: all 144")

    g_all, cgw = 0.0, np.zeros(3)
    for n in ["bv_base", "bv_striker", "bv_clamp", "bv_diffuser"]:
        w = printed_mass(P[n], *MASS[n][:2]); g_all += w; cgw += w * P[n].center_mass
    for n, w in BOUGHT.items():
        g_all += w; cgw += w * P[n].bounds.mean(0)
    cg = cgw / g_all
    L = (EYE_TOP - cg[1] - CARABINER_Z) / 1000
    print(f"\nHung on the rig: centre {L * 1000:.0f} mm below the bar, swings at about {np.sqrt(9.81 / L) / (2 * np.pi):.2f} Hz;"
          f" its weight sits {cg[2] - EYE_Z:.1f} mm in front of the eye, so the face tips {np.degrees(np.arctan2(cg[2] - EYE_Z, EYE_TOP - cg[1])):.1f} deg."
          f" Lying on its feet, its centre is {np.hypot(cg[0], cg[1]):.0f} mm off the middle")
    print("\nAll checks passed." if not bad else "\nSOME CHECKS FAILED")


if __name__ == "__main__":
    main()
