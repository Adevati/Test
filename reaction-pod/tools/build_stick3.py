#!/usr/bin/env python3
"""Export the Light Stick v3 (stick3/stick3.scad).

  stick3/stl/print/<part>.stl   print orientation (binary STL), one copy of each part
  stick3/stl/print/test_plate.3mf   the four test pieces laid out on one 220 x 220 bed
  stick3/mesh/<part>.json       assembled position, for stick3/index.html
                                (rig_* meshes are in bar coordinates)

The grass pad is the v2 part: its print file is copied from stick/stl/print/pad.stl.

Usage:  python3 tools/build_stick3.py        (needs openscad + trimesh on PATH)
"""
import os, shutil, subprocess, sys, tempfile, zipfile
from concurrent.futures import ThreadPoolExecutor
import trimesh

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from build import write_mesh_json  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SCAD = os.path.join(ROOT, "stick3", "stick3.scad")
STL = os.path.join(ROOT, "stick3", "stl", "print")
MESH = os.path.join(ROOT, "stick3", "mesh")

PRINT = ["hilt", "dish", "lid", "core", "crown", "blade", "cap", "divider", "ring", "foot",
         "channel_test", "glow_test", "socket_test", "cap_test"]
VIEW = ["hilt", "dish", "lid", "core", "crown", "blade", "cap", "divider", "ring", "v_mark", "foot",
        "bank", "plug", "board", "usb_joint", "imu", "switchbox", "socket", "strip", "leds", "magnets", "screws",
        "pad", "pad_washer", "staples", "rig_bar", "rig_carabiner", "rig_cord"]

# test plate: piece -> centre of its footprint on the 220 x 220 bed (mm), at least 8 mm apart
PLATE = [("socket_test", (110, 50)), ("glow_test", (50, 140)), ("cap_test", (140, 112)), ("channel_test", (140, 165))]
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
    write_plate()


def write_plate():
    """One plain 3MF (core spec) with the test pieces placed; OrcaSlicer opens it as one plate."""
    objs, items = [], []
    for i, (name, (x, y)) in enumerate(PLATE, 1):
        m = trimesh.load(os.path.join(STL, f"{name}.stl"), force="mesh")
        lo, hi = m.bounds
        if (hi - lo)[0] / 2 > min(x, BED - x) or (hi - lo)[1] / 2 > min(y, BED - y):
            raise SystemExit(f"test plate: {name} runs off the bed")
        t = [float(v) for v in (x - (lo[0] + hi[0]) / 2, y - (lo[1] + hi[1]) / 2, -lo[2])]
        vs = "".join(f'<vertex x="{a!r}" y="{b!r}" z="{c!r}"/>' for a, b, c in m.vertices.tolist())
        ts = "".join(f'<triangle v1="{a}" v2="{b}" v3="{c}"/>' for a, b, c in m.faces.tolist())
        objs.append(f'<object id="{i}" name="{name}" type="model"><mesh><vertices>{vs}</vertices>'
                    f'<triangles>{ts}</triangles></mesh></object>')
        items.append(f'<item objectid="{i}" transform="1 0 0 0 1 0 0 0 1 {t[0]!r} {t[1]!r} {t[2]!r}"/>')
    model = ('<?xml version="1.0" encoding="UTF-8"?>\n'
             '<model unit="millimeter" xml:lang="en-US" '
             'xmlns="http://schemas.microsoft.com/3dmanufacturing/core/2015/02">'
             '<metadata name="Title">Light Stick v3 test plate</metadata>'
             f'<resources>{"".join(objs)}</resources><build>{"".join(items)}</build></model>')
    types = ('<?xml version="1.0" encoding="UTF-8"?>\n'
             '<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types">'
             '<Default Extension="rels" ContentType="application/vnd.openxmlformats-package.relationships+xml"/>'
             '<Default Extension="model" ContentType="application/vnd.ms-package.3dmanufacturing-3dmodel+xml"/>'
             '</Types>')
    rels = ('<?xml version="1.0" encoding="UTF-8"?>\n'
            '<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">'
            '<Relationship Target="/3D/3dmodel.model" Id="rel0" '
            'Type="http://schemas.microsoft.com/3dmanufacturing/2013/01/3dmodel"/></Relationships>')
    out = os.path.join(STL, "test_plate.3mf")
    with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED) as z:
        z.writestr("[Content_Types].xml", types)
        z.writestr("_rels/.rels", rels)
        z.writestr("3D/3dmodel.model", model)
    print(f"stl/print test_plate.3mf  {', '.join(n for n, _ in PLATE)}")


if __name__ == "__main__":
    main()
