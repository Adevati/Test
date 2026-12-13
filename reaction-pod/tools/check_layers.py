#!/usr/bin/env python3
"""Layer check: will each print need support material?

Slices a print-orientation STL into 0.2 mm layers. Every patch of a layer that
the layer below doesn't hold up (allowing a 45 degree slope, with a little
slack for the slicing) is an overhang. Each one is sorted:

  - bridge: material below it on opposite sides, as over a slot or a hole,
    and no more than 16 mm from it: fine. Over 10 mm it's listed as a long
    bridge (PETG bridges 30 mm with a little sag).
  - ledge: a flat shelf no more than 1.2 mm out from the material below,
    that isn't followed by more overhang just above it: fine.
  - NEEDS SUPPORT: anything else. A slope steeper than about 60 degrees, a
    long cantilever, or a patch that starts in mid-air.

Some overhangs are meant: EXPECTED lists them, with what holds them up.

Usage:  python3 tools/check_layers.py stick3/stl/print/*.stl
"""
import sys
import numpy as np
import trimesh
from shapely.geometry import MultiPolygon, Point, Polygon
from shapely.ops import unary_union

LAYER = 0.2
SLACK = LAYER * np.tan(np.radians(45)) + 0.08    # 45 degrees, plus slicing slack
FINE = 1.0                                       # reach, mm
BRIDGE = 16.0                                    # half span, mm
LONG = 10.0                                      # longer half spans are listed
# file -> [(z from, z to, why it needs no support)]
EXPECTED = {"pad.stl": [(4.3, 4.7, "the washer pocket's roof: printed onto the steel washer, after the pause")]}


def layer_shapes(mesh):
    z0, z1 = mesh.bounds[:, 2]
    zs = np.arange(z0 + LAYER / 2, z1, LAYER)
    secs = mesh.section_multiplane([0, 0, 0], [0, 0, 1], zs)
    out = []
    for s in secs:
        if s is None:
            out.append(Polygon())
            continue
        polys = [p.buffer(0) for p in s.polygons_full]
        out.append(unary_union(polys) if polys else Polygon())
    return zs, out


def parts(g):
    if g.is_empty:
        return []
    return list(g.geoms) if isinstance(g, MultiPolygon) else [g]


def reach(patch, below):
    """Largest distance from a point of the patch to the material below."""
    if below.is_empty:
        return float("inf")
    pts = [patch.representative_point()]
    x0, y0, x1, y1 = patch.bounds
    for x in np.linspace(x0, x1, 12):
        for y in np.linspace(y0, y1, 12):
            p = Point(x, y)
            if patch.contains(p):
                pts.append(p)
    pts += [Point(c) for c in patch.exterior.coords[::max(1, len(patch.exterior.coords) // 40)]]
    return max(below.distance(p) for p in pts)


def is_bridge(patch, below):
    """Material below on two opposite sides of the patch."""
    ring = patch.buffer(SLACK + 0.15).difference(patch.buffer(0.01))
    held = ring.intersection(below)
    if held.is_empty:
        return False
    c = np.array(patch.centroid.coords[0])
    angles = []
    for h in parts(held):
        for q in list(h.exterior.coords)[::3]:
            d = np.array(q) - c
            angles.append(np.arctan2(d[1], d[0]))
    if len(angles) < 2:
        return False
    a = np.sort(np.mod(angles, 2 * np.pi))
    gaps = np.diff(np.concatenate([a, [a[0] + 2 * np.pi]]))
    return gaps.max() < np.pi * 1.1       # held all round, or at least across


def check(path):
    m = trimesh.load(path, force="mesh")
    zs, shapes = layer_shapes(m)
    over = []                                   # (layer, patch, reach, bridge)
    for k in range(1, len(shapes)):
        below = shapes[k - 1]
        free = shapes[k].difference(below.buffer(SLACK))
        for p in parts(free):
            if p.area < 0.03:
                continue
            r = reach(p, below)
            if r <= 0.35:                       # 60 degrees or less
                continue
            over.append((k, p, r, is_bridge(p, below)))
    by_layer = {}
    for o in over:
        by_layer.setdefault(o[0], []).append(o)
    bad, bridges, longs, meant = [], [], [], set()
    name = path.split("/")[-1]
    for k, p, r, br in over:
        if br and r <= BRIDGE:
            bridges.append(r)
            if r > LONG:
                longs.append((zs[k], 2 * r, p.centroid.x, p.centroid.y))
            continue
        why = [w for z0, z1, w in EXPECTED.get(name, []) if z0 <= zs[k] <= z1]
        if why:
            meant.add(why[0])
            continue
        goes_on = any(q[1].distance(p) < 1.5 for j in (k + 1, k + 2) for q in by_layer.get(j, []) if not q[3])
        if r <= 1.2 and not goes_on:
            continue                            # a short ledge
        c = p.centroid
        bad.append((zs[k], r, p.area, c.x, c.y, "slope" if goes_on else "cantilever" if r < 50 else "in mid-air"))
    print(f"{name}: {len(bad)} layers need support, {len(bridges)} bridge layers"
          + (f" (longest half span {max(bridges):.1f} mm)" if bridges else ""))
    for w in sorted(meant):
        print(f"    expected: {w}")
    for z, span, x, y in longs[:5]:
        print(f"    long bridge: z {z:6.1f}  at ({x:6.1f}, {y:6.1f})  about {span:4.0f} mm")
    shown = set()
    for z, r, a, x, y, why in bad:
        key = (round(z / 2), round(x / 6), round(y / 6))
        if key in shown:
            continue
        shown.add(key)
        print(f"    NEEDS SUPPORT ({why}): z {z:6.1f}  at ({x:6.1f}, {y:6.1f})  reach {r:4.1f} mm")
        if len(shown) >= 10:
            print("    ...")
            break
    return len(bad)


if __name__ == "__main__":
    n = sum(check(p) for p in sys.argv[1:])
    sys.exit(1 if n else 0)
