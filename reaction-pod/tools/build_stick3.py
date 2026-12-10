#!/usr/bin/env python3
"""Export the Light Stick v3 (stick3/stick3.scad).

  stick3/stl/print/<part>.stl   print orientation (binary STL), one copy of each part
  stick3/mesh/<part>.json       assembled position, for stick3/index.html
                                (rig_* meshes are in bar coordinates)

The grass pad is the v2 part: its print file is copied from stick/stl/print/pad.stl.

Usage:  python3 tools/build_stick3.py        (needs openscad + trimesh on PATH)
"""
import os, shutil, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
import trimesh

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from build import write_mesh_json  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SCAD = os.path.join(ROOT, "stick3", "stick3.scad")
STL = os.path.join(ROOT, "stick3", "stl", "print")
MESH = os.path.join(ROOT, "stick3", "mesh")

PRINT = ["hilt", "dish", "lid", "core", "crown", "blade", "cap", "divider", "ring", "foot",
         "clip_test", "glow_test", "lock_test"]
VIEW = ["hilt", "dish", "lid", "core", "crown", "blade", "cap", "divider", "ring", "v_mark", "foot",
        "bank", "plug", "board", "usb_joint", "imu", "switchbox", "socket", "strip", "leds", "magnets", "screws",
        "pad", "pad_washer", "staples", "rig_bar", "rig_carabiner", "rig_cord"]


def scad(part, orient):
    with tempfile.TemporaryDirectory() as td:
        tmp = os.path.join(td, "o.stl")
        r = subprocess.run(["openscad", "-o", tmp, "-D", f'part="{part}"',
                            "-D", f"print_orient={'true' if orient else 'false'}", SCAD],
                           capture_output=True, text=True)
        if r.returncode != 0 or not os.path.exists(tmp):
            print(r.stderr[-2000:])
            raise SystemExit(f"openscad failed for {part}")
        for line in r.stderr.splitlines():
            if "WARNING" in line or "ERROR" in line:
                print(f"  {part}: {line.strip()}")
        return trimesh.load(tmp, force="mesh")


def job(j):
    kind, p = j
    if kind == "print":
        m = scad(p, True)
        m.export(os.path.join(STL, f"{p}.stl"))
        tag = "stl/print"
    else:
        m = scad(p, False)
        write_mesh_json(m, os.path.join(MESH, f"{p}.json"))
        tag = "mesh"
    ext = (m.bounds[1] - m.bounds[0]).round(1).tolist()
    return f"{tag:9s} {p:14s} {len(m.faces):7d} faces  watertight={m.is_watertight}  size={ext}"


def main():
    for d in (STL, MESH):                  # start clean: no files left from renamed parts
        shutil.rmtree(d, ignore_errors=True)
        os.makedirs(d)
    jobs = [("print", p) for p in PRINT] + [("view", p) for p in VIEW]
    with ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as ex:
        for line in ex.map(job, jobs):
            print(line)
    shutil.copyfile(os.path.join(ROOT, "stick", "stl", "print", "pad.stl"), os.path.join(STL, "pad.stl"))
    print("stl/print pad            copied from stick/stl/print/pad.stl")


if __name__ == "__main__":
    main()
