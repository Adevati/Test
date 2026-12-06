#!/usr/bin/env python3
"""Export every part of cad/pod.scad to STL.

  stl/print/<part>.stl     laid flat in the recommended print orientation (binary STL)
  stl/assembly/<part>.stl  in assembled position, for the fit checks
  mesh/<part>.json         the same assembled meshes, compact, for index.html
                           (indexed little-endian Float32 vertices + Uint16/32
                           triangle indices, base64; hosts that won't serve .stl
                           still serve .json)

Usage:  python3 tools/build.py            (needs openscad + trimesh on PATH)
"""
import base64, json, os, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
import trimesh

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SCAD = os.path.join(ROOT, "cad", "pod.scad")

PARTS = ["top_body", "halo", "band", "cap_push", "cap_prox", "deck", "base",
         "bumper", "foot", "lock_spacer"]
GHOSTS = ["battery", "foam", "xiao", "slide", "imu", "antenna",
          "strip_side", "strip_top", "magnets", "screws", "mx", "prox"]


def run(defs, out, mesh_out=None):
    with tempfile.TemporaryDirectory() as td:
        tmp = os.path.join(td, "o.stl")
        cmd = ["openscad", "-o", tmp, SCAD]
        for k, v in defs.items():
            cmd += ["-D", f"{k}={v}"]
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode != 0 or not os.path.exists(tmp):
            print(r.stderr[-2000:])
            raise SystemExit(f"openscad failed for {out}")
        m = trimesh.load(tmp, force="mesh")
        os.makedirs(os.path.dirname(out), exist_ok=True)
        m.export(out)  # binary STL
        if mesh_out:
            write_mesh_json(m, mesh_out)
        return out, len(m.faces), m.is_watertight


def write_mesh_json(m, path):
    """Viewer mesh: vertices are already merged by trimesh on load."""
    v = m.vertices.astype("<f4")
    idx = m.faces.astype("<u2" if len(v) < 65536 else "<u4")
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w") as f:
        json.dump({"v": base64.b64encode(v.tobytes()).decode(),
                   "i": base64.b64encode(idx.tobytes()).decode(),
                   "w": 16 if idx.dtype.itemsize == 2 else 32}, f)


def main():
    jobs = []
    for p in PARTS:
        jobs.append(({"part": f'"{p}"', "print_orient": "true"}, f"{ROOT}/stl/print/{p}.stl"))
        jobs.append(({"part": f'"{p}"', "print_orient": "false"}, f"{ROOT}/stl/assembly/{p}.stl",
                     f"{ROOT}/mesh/{p}.json"))
    jobs.append(({"part": '"v_inlay"'}, f"{ROOT}/stl/assembly/v_inlay.stl", f"{ROOT}/mesh/v_inlay.json"))
    for g in GHOSTS:
        jobs.append(({"part": '"ghost"', "gname": f'"{g}"', "$fa": 4, "$fs": 1},
                     f"{ROOT}/stl/ghosts/{g}.stl", f"{ROOT}/mesh/g_{g}.json"))
    with ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as ex:
        for out, faces, wt in ex.map(lambda j: run(*j), jobs):
            print(f"{os.path.relpath(out, ROOT):34s} {faces:7d} faces  watertight={wt}")


if __name__ == "__main__":
    main()
