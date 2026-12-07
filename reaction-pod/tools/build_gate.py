#!/usr/bin/env python3
"""Export the finish gate (gate/gate.scad) and check how the parts fit.

  gate/stl/print/<part>.stl   print orientation (binary STL), one copy of each part

Then it reports any pair of assembled parts that overlap (beyond the
self-tapping screws and the clamp bolts, which are meant to), and the
print size of each part against the Adventurer 5M (220 x 220 x 220).

Usage:  python3 tools/build_gate.py        (needs openscad, trimesh, manifold3d)
"""
import itertools, os, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
import trimesh

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SCAD = os.path.join(ROOT, "gate", "gate.scad")
STL = os.path.join(ROOT, "gate", "stl", "print")

PRINT = ["grid", "back", "box", "lid", "grid_test"]
VIEW = ["grid_l", "grid_r", "back_l", "back_r", "panels", "box", "lid", "pvc", "stake",
        "luna", "button", "xiao", "wagos", "bolts"]
# overlaps that are meant to be there: bolts pass through their ears, the stake sits in the pipe
EXPECTED = {("back_l", "bolts"), ("back_r", "bolts"), ("bolts", "box")}
BED = 220


def scad(part, orient):
    with tempfile.TemporaryDirectory() as td:
        tmp = os.path.join(td, "o.stl")
        r = subprocess.run(["openscad", "-o", tmp, "-D", f'part="{part}"',
                            "-D", f"print_orient={'true' if orient else 'false'}", SCAD],
                           capture_output=True, text=True)
        if r.returncode != 0 or not os.path.exists(tmp):
            print(r.stderr[-2000:])
            raise SystemExit(f"openscad failed for {part}")
        if "WARNING" in r.stderr:
            print(f"  {part}: " + " | ".join(l for l in r.stderr.splitlines() if "WARNING" in l)[:300])
        return trimesh.load(tmp, force="mesh")


def job(j):
    kind, p = j
    m = scad(p, kind == "print")
    if kind == "print":
        m.export(os.path.join(STL, f"{p}.stl"))
    return kind, p, m


def main():
    os.makedirs(STL, exist_ok=True)
    jobs = [("print", p) for p in PRINT] + [("view", p) for p in VIEW]
    with ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as ex:
        res = list(ex.map(job, jobs))
    view = {}
    bad = 0
    for kind, p, m in res:
        ext = (m.bounds[1] - m.bounds[0]).round(1).tolist()
        note = ""
        if kind == "print":
            if m.bounds[0][2] < -0.01 or abs(m.bounds[0][2]) > 0.01:
                note += f"  NOT ON THE BED (z min {m.bounds[0][2]:.2f})"
                bad += 1
            if max(ext) > BED:
                note += "  TOO BIG FOR THE BED"
                bad += 1
            vol = m.volume / 1000 if m.is_watertight else float("nan")
            note += f"  {vol:.0f} cm3 solid"
        else:
            view[p] = m
        print(f"{'stl/print' if kind == 'print' else 'assembled':9s} {p:10s} {len(m.faces):7d} faces  "
              f"watertight={m.is_watertight}  size={ext}{note}")
    print("\nfit check (assembled):")
    names = sorted(view)
    for a, b in itertools.combinations(names, 2):
        A, B = view[a], view[b]
        lo = [max(A.bounds[0][i], B.bounds[0][i]) for i in range(3)]
        hi = [min(A.bounds[1][i], B.bounds[1][i]) for i in range(3)]
        if any(lo[i] >= hi[i] for i in range(3)):
            continue
        try:
            v = A.intersection(B).volume
        except Exception as e:  # noqa: BLE001
            print(f"  {a} / {b}: could not check ({e})")
            continue
        if v > 1.0:
            tag = "expected" if (a, b) in EXPECTED or (b, a) in EXPECTED else "UNEXPECTED"
            if tag == "UNEXPECTED":
                bad += 1
            print(f"  {a} / {b}: {v:.1f} mm3 overlap ({tag})")
    print("none unexpected" if bad == 0 else f"{bad} problem(s)")


if __name__ == "__main__":
    main()
