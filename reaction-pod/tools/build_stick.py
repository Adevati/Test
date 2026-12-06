#!/usr/bin/env python3
"""Export the Light Stick (stick/stick.scad).

  stick/stl/print/<part>.stl   print orientation (binary STL), one copy of each part
  stick/mesh/<part>.json       assembled position, for stick/index.html
                               (rig_* meshes are in bar coordinates)

Usage:  python3 tools/build_stick.py        (needs openscad + trimesh on PATH)
"""
import os, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
import trimesh

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from build import write_mesh_json  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SCAD = os.path.join(ROOT, "stick", "stick.scad")
STL = os.path.join(ROOT, "stick", "stl", "print")
MESH = os.path.join(ROOT, "stick", "mesh")

PRINT = ["base", "plate", "tube", "joint", "crown", "spacer", "band", "foot", "pad", "pad_thin", "tube_test"]
VIEW = ["base", "plate", "tube_lo", "tube_hi", "joint", "crown_skin", "crown_body", "v_inlay", "spacer", "band",
        "foot", "pvc", "strips", "battery", "bolt", "screws", "xiao", "imu", "rocker", "magnets",
        "pad", "pad_washer", "staples", "rig_bar", "rig_carabiner", "rig_cord"]


def scad(part, out, orient):
    with tempfile.TemporaryDirectory() as td:
        tmp = os.path.join(td, "o.stl")
        r = subprocess.run(["openscad", "-o", tmp, "-D", f'part="{part}"',
                            "-D", f"print_orient={'true' if orient else 'false'}", SCAD],
                           capture_output=True, text=True)
        if r.returncode != 0 or not os.path.exists(tmp):
            print(r.stderr[-2000:])
            raise SystemExit(f"openscad failed for {part}")
        return trimesh.load(tmp, force="mesh")


def job(j):
    kind, p = j
    if kind == "print":
        m = scad(p, None, True)
        m.export(os.path.join(STL, f"{p}.stl"))
        tag = "stl/print"
    else:
        m = scad(p, None, False)
        write_mesh_json(m, os.path.join(MESH, f"{p}.json"))
        tag = "mesh"
    ext = (m.bounds[1] - m.bounds[0]).round(1).tolist()
    return f"{tag:9s} {p:14s} {len(m.faces):7d} faces  watertight={m.is_watertight}  size={ext}"


def main():
    os.makedirs(STL, exist_ok=True)
    os.makedirs(MESH, exist_ok=True)
    jobs = [("print", p) for p in PRINT] + [("view", p) for p in VIEW]
    with ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as ex:
        for line in ex.map(job, jobs):
            print(line)


if __name__ == "__main__":
    main()
