#!/usr/bin/env python3
"""Light Stick checks: interference between every pair of parts (standing,
on the grass pad and hung on the rig), then mass, centre of gravity, tipping,
wind, magnet and swing numbers.

Run tools/build_stick.py first.  Needs trimesh + manifold3d.
Usage:  python3 tools/check_stick.py
"""
import base64, itertools, json, os, warnings
import numpy as np
import trimesh

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MESH = os.path.join(ROOT, "stick", "mesh")

STICK = ["base", "plate", "tube_lo", "tube_hi", "joint", "crown_skin", "crown_body", "spacer", "band",
         "foot", "pvc", "strips", "battery", "bolt", "screws", "xiao", "imu", "rocker", "magnets"]
RIG = ["rig_bar", "rig_carabiner", "rig_cord"]
PAD = ["pad", "pad_washer", "staples"]     # grass pad: its top face is the stick's floor (z 0)
EXPECTED = {("base", "screws")}            # self-tapping screws cut their thread in the bosses
RIG_DROP = 135                              # z_rig = -z_stick - RIG_DROP

PETG, TPU, PVC = 1.27e-3, 1.21e-3, 1.40e-3  # g/mm3
# printed: (density, infill); bought: grams
MASS = {"base": (PETG, 0.2), "plate": (PETG, 1), "tube_lo": (PETG, 1), "tube_hi": (PETG, 1),
        "joint": (PETG, 1), "crown_skin": (PETG, 1), "crown_body": (PETG, 1), "spacer": (PETG, 1),
        "band": (TPU, 1), "foot": (TPU, 1), "pvc": (PVC, 1),
        "strips": 26, "battery": 48, "bolt": 3, "screws": 2, "xiao": 4, "imu": 2, "rocker": 4, "magnets": 5}
WIRES = (8, [0, 0, 15])                     # grams, where they sit
FOOT_R = 0.0285                             # tipping edge: foot ring outer radius, m
# Magnets (stick plate) over the washer (grass pad). Face 2.4 mm off the floor,
# washer 0.6 mm under the pad top: a 3 mm gap. Pull per 10 x 3 mm N35 disc
# across that gap onto a 2 mm washer, estimated; N52 is about 40 % more.
MAG_A, MAG_R = [35, 180, 325], 0.018
MAG_F = 1.5                                 # N per magnet
MAG_L = 0.0017                              # m: the pull fades over about this lift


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


def main():
    warnings.filterwarnings("ignore", category=RuntimeWarning)   # empty overlaps have no centre of mass
    P = {n: load(n) for n in STICK + RIG + PAD}
    print("Interference (mm3 over 0.02):")
    bad = 0
    for a, b in itertools.combinations(STICK, 2):
        if {a, b} == {"crown_skin", "crown_body"}:
            continue
        v = overlap(P[a], P[b])
        if v > 0.02:
            tag = "expected" if (a, b) in EXPECTED else "CHECK"
            bad += tag == "CHECK"
            print(f"  {a:11s} x {b:11s} {v:8.2f}  {tag}")
    T = trimesh.transformations.rotation_matrix(np.pi, [1, 0, 0])
    T[2, 3] = -RIG_DROP
    hung = {n: P[n].copy().apply_transform(T) for n in STICK}
    for a in RIG:
        for n, m in list(hung.items()) + [(r, P[r]) for r in RIG if r > a]:
            v = overlap(P[a], m)
            if v > 0.02:
                bad += 1
                print(f"  {a:11s} x {n:11s} {v:8.2f}  CHECK (rig)")
    for a in PAD:
        for n in STICK + [r for r in PAD if r > a]:
            v = overlap(P[a], P[n])
            if v > 0.02:
                bad += 1
                print(f"  {a:11s} x {n:11s} {v:8.2f}  CHECK (pad)")
    print("  none unexpected" if not bad else f"  {bad} to check")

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
    print(f"\nMass {M:.0f} g, centre of gravity {C[2]:.0f} mm up")
    for n in ["base", "plate", "tube_lo", "joint", "crown_body", "spacer", "band", "foot"]:
        print(f"  {n:11s} {parts[n][0]:5.1f} g")
    Ie = Ixx + m * (h * h + FOOT_R ** 2)
    E = m * gr * (np.hypot(h, FOOT_R) - h)
    w = np.sqrt(2 * E / Ie)
    print(f"  {'pad':11s} {printed_mass(P['pad'], PETG, 0.2):5.1f} g  (grass pad, 20 % infill)")
    Ie = Ixx + m * (h * h + FOOT_R ** 2)
    A, hcp = 0.044 * 0.231 + 0.060 * 0.041 + 0.050 * 0.024, 0.16
    wind = lambda tau: np.sqrt(2 * tau / (1.2 * 1.1 * A * hcp)) * 3.6           # km/h
    slap = lambda e: Ie * np.sqrt(2 * e / Ie) / 0.22                          # N s at 220 mm
    E = m * gr * (np.hypot(h, FOOT_R) - h)
    tau0 = m * gr * FOOT_R
    print(f"Ground: tips past {np.degrees(np.arctan(FOOT_R / h)):.1f} deg; impulse to tip at 220 mm {slap(E):.3f} N s")
    print(f"        a steady wind of about {wind(tau0):.0f} km/h ({wind(tau0) / 1.609:.0f} mph) blows it over")
    # Grass pad: the magnets add a breakaway torque about the foot edge. Worst
    # direction: the magnets are not evenly spaced (they dodge the XIAO and rocker).
    print(f"Grass pad, {MAG_F:.1f} N per magnet (estimate):")
    for used in ([], [180], [35, 325], MAG_A):
        arms = [min(sum(FOOT_R - MAG_R * np.cos(np.radians(a - phi)) for a in used) for phi in range(0, 360, 5))] if used else [0]
        tau = tau0 + MAG_F * arms[0]
        e = E + len(used) * MAG_F * MAG_L
        lean = m * gr * (FOOT_R * np.cos(np.radians(3)) - h * np.sin(np.radians(3))) + MAG_F * arms[0]
        print(f"  {len(used)} magnets: wind {wind(tau):3.0f} km/h ({wind(tau) / 1.609:2.0f} mph), "
              f"{wind(lean):3.0f} km/h downhill on a 3 deg slope; slap to tip {slap(e):.3f} N s")
    tau = tau0 + 1.4 * MAG_F * arms[0]
    print(f"  3 N52 magnets (about 40 % stronger): wind {wind(tau):.0f} km/h ({wind(tau) / 1.609:.0f} mph)")
    d = h + RIG_DROP / 1000 - 0.020         # pivot: underside of the bar
    Ip = Ixx + m * d * d
    f = np.sqrt(m * gr * d / Ip) / (2 * np.pi)
    print(f"Rig:    swings at {f:.2f} Hz; a 0.1 N s slap 300 mm under the pivot gives "
          f"{np.degrees(0.1 * 0.3 / Ip):.0f} deg/s; a 0.1 m/s bar jolt about "
          f"{np.degrees(m * d * 0.1 / Ip):.0f} deg/s")


if __name__ == "__main__":
    main()
