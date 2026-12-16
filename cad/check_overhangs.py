#!/usr/bin/env python3
# Usage: python3 check_overhangs.py part.stl
# Needs: pip install trimesh shapely scipy networkx rtree
# Report regions of each 0.2 mm layer that have nothing under them (beyond a 45-degree step).
import sys, trimesh, numpy as np
from shapely.ops import unary_union
from shapely.geometry import Polygon, MultiPolygon
m = trimesh.load(sys.argv[1])
lh = 0.2; step = float(sys.argv[2]) if len(sys.argv) > 2 else 0.25
zmax = m.bounds[1][2]
zs = np.arange(lh / 2, zmax, lh)
secs = m.section_multiplane(plane_origin=[0, 0, 0], plane_normal=[0, 0, 1], heights=list(zs))
prev = None; found = []
for z, s in zip(zs, secs):
    cur = unary_union(list(s.polygons_full)) if s is not None and len(s.polygons_full) else Polygon()
    if prev is not None and not cur.is_empty:
        un = cur.difference(prev.buffer(step))
        geoms = un.geoms if isinstance(un, MultiPolygon) else [un]
        for g in geoms:
            if g.area > 0.5:
                r = g.minimum_rotated_rectangle
                xs, ys = r.exterior.coords.xy
                e = sorted([np.hypot(xs[i+1]-xs[i], ys[i+1]-ys[i]) for i in range(2)])
                b = g.bounds
                found.append((round(z,2), round(g.area,1), round(e[1],1), round(e[0],1), [round(v,1) for v in b]))
    prev = cur
for f in found: print("z=%-6s area=%-7s long=%-6s short=%-5s bounds(x0,y0,x1,y1)=%s" % f)
print("layers:", len(zs), "unsupported regions:", len(found))
