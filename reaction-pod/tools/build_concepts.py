#!/usr/bin/env python3
"""Export the touch-target mock-ups (full and lean) for concepts/index.html.

  concepts/mesh/<part>.json      every part in concepts/concepts.scad
  concepts/mesh/pod_<part>.json  the pod parts the Touch Bell reuses (copied from mesh/)

Usage:  python3 tools/build_concepts.py        (needs openscad + trimesh on PATH)
"""
import os, shutil, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
import trimesh

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from build import write_mesh_json  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SCAD = os.path.join(ROOT, "concepts", "concepts.scad")
OUT = os.path.join(ROOT, "concepts", "mesh")

PARTS = ["bell_plinth", "bell_ring", "bell_liner", "bell_strap", "bell_strip", "bell_magnets",
         "bell_usb", "bell_switch",
         "gate_pvc", "gate_sleeves", "gate_collars", "gate_tpu", "gate_head", "gate_band",
         "gate_halo", "gate_cap", "gate_vinlay", "gate_strips", "gate_hstrips", "gate_battery",
         "gate_xiao", "gate_prox", "gate_usb", "gate_switch", "gate_foot", "gate_clamp",
         "gate_cliner", "gate_strap", "gate_cmagnets",
         "lb_base", "lb_bumper", "lb_band", "lb_top", "lb_halo", "lb_cap", "lb_vinlay", "lb_sstrip",
         "lb_tstrip", "lb_liner", "lb_strap", "lb_magnets", "lb_battery", "lb_xiao", "lb_prox", "lb_switch",
         "ls_pvc", "ls_tube", "ls_joint", "ls_endcap", "ls_collar", "ls_crown", "ls_head", "ls_cap",
         "ls_vinlay", "ls_strips", "ls_battery", "ls_xiao", "ls_prox", "ls_switch", "ls_rebar",
         "ls_carabiner", "ls_cord"]
POD = ["top_body", "halo", "band", "cap_prox", "v_inlay", "deck", "base", "bumper", "lock_spacer",
       "g_strip_side", "g_strip_top", "g_battery", "g_xiao", "g_prox"]


def run(p):
    with tempfile.TemporaryDirectory() as td:
        tmp = os.path.join(td, "o.stl")
        r = subprocess.run(["openscad", "-o", tmp, "-D", f'part="{p}"', SCAD],
                           capture_output=True, text=True)
        if r.returncode != 0 or not os.path.exists(tmp):
            print(r.stderr[-2000:])
            raise SystemExit(f"openscad failed for {p}")
        m = trimesh.load(tmp, force="mesh")
        write_mesh_json(m, os.path.join(OUT, f"{p}.json"))
        return p, len(m.faces), m.is_watertight, m.bounds.round(1).tolist()


def main():
    os.makedirs(OUT, exist_ok=True)
    with ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as ex:
        for p, n, wt, b in ex.map(run, PARTS):
            print(f"{p:16s} {n:7d} faces  watertight={wt}  bounds={b}")
    for p in POD:
        shutil.copyfile(os.path.join(ROOT, "mesh", f"{p}.json"), os.path.join(OUT, f"pod_{p}.json"))
    print(f"copied {len(POD)} pod meshes")


if __name__ == "__main__":
    main()
