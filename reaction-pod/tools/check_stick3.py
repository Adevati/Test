#!/usr/bin/env python3
"""Light Stick v3 checks:
  - interference between every pair of parts: standing, on the grass pad and hung on the rig
  - the blade's twist lock: free at the way in, along the turn and when locked; held when locked
  - the cap's thread: screws in and out, held when screwed in
  - print sizes against the Adventurer 5M's 220 mm cube
  - mass, centre of gravity, tipping, wind, magnets and swing numbers

Run tools/build_stick3.py first.  Needs trimesh + manifold3d.
Usage:  python3 tools/check_stick3.py
"""
import base64, itertools, json, os, warnings
import numpy as np
import trimesh

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MESH = os.path.join(ROOT, "stick3", "mesh")
STL = os.path.join(ROOT, "stick3", "stl", "print")

STICK = ["hilt", "dish", "lid", "core", "crown", "blade", "divider", "cap", "foot",
         "bank", "plug", "board", "usb_joint", "imu", "switchbox", "socket", "strip", "magnets", "screws"]
RIG = ["rig_bar", "rig_carabiner", "rig_cord"]
PAD = ["pad", "pad_washer", "staples"]     # grass pad: its top face is the stick's floor (z 0)
EXPECTED = {("hilt", "screws")}            # self-tapping screws cut their thread in the hilt
RIG_DROP = 135                              # z_rig = -z_stick - RIG_DROP
BAY_A, BAY_TURN = [90, 210, 330], 25           # stick3.scad: bayonet angles
UP = -13                                    # stick3.scad: everything above the lid moved down for the 84 mm INIU P50 bank
Z_TOP = 417 + UP                            # stick3.scad: top of the cap
TH_P = 3.5                                  # stick3.scad: the cap's thread pitch (right hand)
CROWN_TOP, DISC_Z0 = 401.75, 380 + UP        # stick3.scad (part="info")

PETG, TPU = 1.27e-3, 1.21e-3                # g/mm3
# printed: (density, infill); bought: grams (estimates)
MASS = {"hilt": (PETG, 0.2), "dish": (PETG, 1), "lid": (PETG, 0.4), "core": (PETG, 0.2), "crown": (PETG, 0.2),
        "blade": (PETG, 1), "cap": (PETG, 1), "divider": (PETG, 1),
        "foot": (TPU, 1),
        "bank": 160, "strip": 30, "board": 5, "imu": 2, "switchbox": 10, "plug": 12, "socket": 15,
        "usb_joint": 10, "magnets": 5, "screws": 3}
WIRES = (35, [0, 0, 45])                    # cables coiled in the hilt, and the strip's leads: grams, where
FOOT_R = 0.0285                             # tipping edge: foot ring outer radius, m
# Magnets over the pad's washer, as v2: 1.5 N each (10 x 3 mm N35 across a 3 mm gap), estimated.
MAG_A, MAG_R = [0, 120, 240], 0.0195
MAG_F = 1.5
MAG_L = 0.0017


def load(n):
    d = json.load(open(os.path.join(MESH, n + ".json")))
    v = np.frombuffer(base64.b64decode(d["v"]), "<f4").reshape(-1, 3)
    i = np.frombuffer(base64.b64decode(d["i"]), "<u2" if d["w"] == 16 else "<u4").reshape(-1, 3)
    return trimesh.Trimesh(v, i, process=True)


def overlap(a, b):
    if (a.bounds[1] < b.bounds[0]).any() or (b.bounds[1] < a.bounds[0]).any():
        return 0.0
    return trimesh.boolean.intersection([a, b], engine="manifold").volume


def printed_mass(m, rho, infill, wall=1.4):
    shell = min(m.volume, m.area * wall / 2)
    return rho * (shell + infill * (m.volume - shell))


def rotz(m, deg, dz=0):
    T = trimesh.transformations.rotation_matrix(np.radians(deg), [0, 0, 1])
    T[2, 3] = dz
    return m.copy().apply_transform(T)


def main():
    warnings.filterwarnings("ignore", category=RuntimeWarning)   # empty overlaps have no centre of mass
    P = {n: load(n) for n in STICK + RIG + PAD}
    print("Interference (mm3 over 0.02):")
    bad = 0
    for a, b in itertools.combinations(STICK, 2):
        v = overlap(P[a], P[b])
        if v > 0.02:
            tag = "expected" if (a, b) in EXPECTED else "CHECK"
            bad += tag == "CHECK"
            print(f"  {a:10s} x {b:10s} {v:8.2f}  {tag}")
    T = trimesh.transformations.rotation_matrix(np.pi, [1, 0, 0])
    T[2, 3] = -RIG_DROP
    hung = {n: P[n].copy().apply_transform(T) for n in STICK}
    for a in RIG:
        for n, m in list(hung.items()) + [(r, P[r]) for r in RIG if r > a]:
            v = overlap(P[a], m)
            if v > 0.02:
                bad += 1
                print(f"  {a:10s} x {n:10s} {v:8.2f}  CHECK (rig)")
    for a in PAD:
        for n in STICK + [r for r in PAD if r > a]:
            v = overlap(P[a], P[n])
            if v > 0.02:
                bad += 1
                print(f"  {a:10s} x {n:10s} {v:8.2f}  CHECK (pad)")
    P["ring"] = load("ring")                 # the open ring in place of the divider
    for n in STICK:
        if n == "divider":
            continue
        v = overlap(P["ring"], P[n])
        if v > 0.02:
            bad += 1
            print(f"  ring       x {n:10s} {v:8.2f}  CHECK (open ring)")
    print("  none unexpected" if not bad else f"  {bad} to check")

    # ---- twist lock: turn the blade from the way in to locked, then try to lift it out
    print("\nBlade twist lock (blade against the lid, mm3):")
    top = trimesh.boolean.intersection([P["lid"], trimesh.creation.box(bounds=[[-45, -45, 163 + UP], [45, 45, 180 + UP]])],
                                       engine="manifold")
    for deg, dz, want in [(BAY_TURN, 0, "free"), (BAY_TURN, 12, "free"), (15, 0, "free"), (0, 0, "free"),
                          (0, 1.0, "held"), (12, 1.0, "held")]:
        v = overlap(top, rotz(P["blade"], deg, dz))
        ok = (v < 0.02) if want == "free" else (v > 0.02)
        print(f"  turned {deg:4.1f} deg, lifted {dz:4.1f} mm: {v:6.2f}  {'ok' if ok else 'CHECK'} ({want})")
        bad += not ok

    # ---- the cap's thread in the crown. Unscrewing turns it anticlockwise (seen from above) and lifts it TH_P a turn
    print("\nCap thread (cap against the crown, mm3):")
    for deg, dz, want in [(0, 0, "free"), (90, TH_P / 4, "free"), (180, TH_P / 2, "free"), (450, 5 * TH_P / 4, "free"),
                          (0, 1.0, "held"), (90, 0, "held"), (0, -0.3, "held")]:
        v = overlap(P["crown"], rotz(P["cap"], deg, dz))
        ok = (v < 0.02) if want == "free" else (v > 0.02)
        print(f"  turned {deg:4d} deg, lifted {dz:5.2f} mm: {v:6.2f}  {'ok' if ok else 'CHECK'} ({want})")
        bad += not ok
    # the disc drops over the crown
    v = overlap(P["crown"], P["divider"].copy().apply_translation([0, 0, CROWN_TOP - 3 - DISC_Z0]))
    print(f"  divider lowered over the crown's top: {v:6.2f}  {'ok' if v < 0.02 else 'CHECK'} (free)")
    bad += v >= 0.02

    # ---- print sizes
    print("\nPrint sizes (Adventurer 5M: 220 x 220 x 220):")
    for f in sorted(f for f in os.listdir(STL) if f.endswith(".stl")):
        m = trimesh.load(os.path.join(STL, f))
        ext = m.bounds[1] - m.bounds[0]
        flag = "" if (ext <= 220).all() and abs(m.bounds[0][2]) < 0.01 else "  CHECK"
        print(f"  {f[:-4]:10s} {ext[0]:6.1f} x {ext[1]:6.1f} x {ext[2]:6.1f}{flag}")
        bad += bool(flag)

    # ---- mass and balance
    parts = {}
    for n, spec in MASS.items():
        m = P[n]
        g = spec if not isinstance(spec, tuple) else printed_mass(m, *spec)
        parts[n] = (g, m.center_mass, m.moment_inertia / m.volume * g)
    parts["wires"] = (WIRES[0], np.array(WIRES[1], float), np.zeros((3, 3)))
    M = sum(p[0] for p in parts.values())
    C = sum(p[0] * p[1] for p in parts.values()) / M
    I = np.zeros((3, 3))
    for g, c, Ic in parts.values():
        d = c - C
        I += Ic + g * (d @ d * np.eye(3) - np.outer(d, d))
    m, h, Ixx = M / 1000, C[2] / 1000, I[0, 0] * 1e-9
    gr = 9.81
    print(f"\nMass {M:.0f} g, centre of gravity {C[2]:.0f} mm up ({np.hypot(C[0], C[1]):.1f} mm off the axis)")
    for n in ["hilt", "dish", "lid", "core", "crown", "blade", "divider", "cap", "foot"]:
        print(f"  {n:9s} {parts[n][0]:5.1f} g")
    print(f"  {'pad':9s} {printed_mass(P['pad'], PETG, 0.2):5.1f} g  (grass pad, 20 % infill)")
    # wind area: the stick's outline seen from the side, from sections every 2 mm
    zs = np.arange(1, Z_TOP, 2.0)
    width = []
    for z in zs:
        ys = []
        for n in ["hilt", "dish", "lid", "blade", "divider", "cap", "foot"]:
            s = P[n].section(plane_origin=[0, 0, z], plane_normal=[0, 0, 1])
            if s is not None:
                ys += [s.vertices[:, 1].min(), s.vertices[:, 1].max()]
        width.append(max(ys) - min(ys) if ys else 0)
    width = np.array(width) / 1000
    A = float((width * 0.002).sum())
    hcp = float((width * zs / 1000).sum() / width.sum())
    print(f"  side area {A * 1e4:.0f} cm2, centre of pressure {hcp * 1000:.0f} mm up")
    Ie = Ixx + m * (h * h + FOOT_R ** 2)
    wind = lambda tau: np.sqrt(2 * tau / (1.2 * 1.1 * A * hcp)) * 3.6           # km/h
    slap = lambda e: Ie * np.sqrt(2 * e / Ie) / 0.30                          # N s at 300 mm (on the blade)
    E = m * gr * (np.hypot(h, FOOT_R) - h)
    tau0 = m * gr * FOOT_R
    print(f"Ground: tips past {np.degrees(np.arctan(FOOT_R / h)):.1f} deg; impulse to tip at 300 mm {slap(E):.3f} N s")
    print(f"        a steady wind of about {wind(tau0):.0f} km/h ({wind(tau0) / 1.609:.0f} mph) blows it over")
    print(f"Grass pad, {MAG_F:.1f} N per magnet (estimate):")
    arm = min(sum(FOOT_R - MAG_R * np.cos(np.radians(a - phi)) for a in MAG_A) for phi in range(0, 360, 5))
    tau = tau0 + MAG_F * arm
    e = E + len(MAG_A) * MAG_F * MAG_L
    lean = m * gr * (FOOT_R * np.cos(np.radians(3)) - h * np.sin(np.radians(3))) + MAG_F * arm
    print(f"  3 magnets: wind {wind(tau):3.0f} km/h ({wind(tau) / 1.609:2.0f} mph), "
          f"{wind(lean):3.0f} km/h downhill on a 3 deg slope; slap to tip {slap(e):.3f} N s")
    tau = tau0 + 1.4 * MAG_F * arm
    print(f"  3 N52 magnets (about 40 % stronger): wind {wind(tau):.0f} km/h ({wind(tau) / 1.609:.0f} mph)")
    d = h + RIG_DROP / 1000 - 0.020         # pivot: underside of the bar
    Ip = Ixx + m * d * d
    f = np.sqrt(m * gr * d / Ip) / (2 * np.pi)
    print(f"Rig:    swings at {f:.2f} Hz; a 0.1 N s slap 300 mm under the pivot gives "
          f"{np.degrees(0.1 * 0.3 / Ip):.0f} deg/s; a 0.1 m/s bar jolt about "
          f"{np.degrees(m * d * 0.1 / Ip):.0f} deg/s")
    print(f"        the cap hangs {(RIG_DROP + Z_TOP) / 10:.1f} cm under the bar")
    print("\nAll checks passed" if not bad else f"\n{bad} things to check")


if __name__ == "__main__":
    main()
