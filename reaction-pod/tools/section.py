#!/usr/bin/env python3
"""Draw true cross-sections of the assembly (plane x = 0, through the 90deg
switch tower, the cap key, the battery and the 270deg screw boss).

  images/section_full.png   whole pod, push configuration
  images/section_edge.png   enlarged rim detail with key dimensions
"""
import os, sys
import numpy as np
import trimesh
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Polygon as MPoly

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
mode = sys.argv[1] if len(sys.argv) > 1 else "push"

PARTS = [  # name, face colour, edge colour
    ("base", "#2b2f36", "#9aa3ad"), ("bumper", "#111111", "#666"), ("foot", "#111111", "#666"),
    ("top_body", "#2b2f36", "#9aa3ad"), ("deck", "#3a4049", "#9aa3ad"),
    (f"cap_{mode}", "#3a4049", "#c9d1da"), ("halo", "#5fe3ff", "#e8fbff"), ("band", "#5fe3ff", "#e8fbff"),
]
GHOSTS = ["battery", "foam", "xiao", "slide", "imu", "antenna",
          "strip_side", "strip_top", "magnets", "screws", "mx" if mode == "push" else "prox"]
GHOST_COL = {"strip_side": "#fff4c2", "strip_top": "#fff4c2", "mx": "#ff5b5b", "battery": "#c0c6cc",
             "xiao": "#3bd16f", "prox": "#2dd1c4", "imu": "#e0b040", "slide": "#888",
             "magnets": "#9aa0a8", "screws": "#d0d4da"}


def section(mesh):
    s = mesh.section(plane_origin=[0, 0, 0], plane_normal=[1, 0, 0])
    if s is None:
        return []
    out = []
    for ent in s.discrete:  # 3D polylines; use (y, z)
        out.append(np.array(ent)[:, 1:3])
    return out


def draw(ax, xlim, ylim, title, dims):
    ax.set_facecolor("#0b0f14")
    for name, fc, ec in PARTS:
        m = trimesh.load(f"{ROOT}/stl/assembly/{name}.stl", force="mesh")
        for poly in section(m):
            ax.add_patch(MPoly(poly, closed=True, fc=fc, ec=ec, lw=0.6, alpha=0.95 if fc != "#5fe3ff" else 0.85))
    for g in GHOSTS:
        m = trimesh.load(f"{ROOT}/stl/ghosts/{g}.stl", force="mesh")
        c = GHOST_COL.get(g, "#7f8c99")
        for poly in section(m):
            ax.add_patch(MPoly(poly, closed=True, fc=c, ec=c, lw=0.5, alpha=0.35, hatch="////"))
    ax.set_xlim(*xlim); ax.set_ylim(*ylim); ax.set_aspect("equal")
    ax.tick_params(colors="#7f8c99", labelsize=7)
    for sp in ax.spines.values():
        sp.set_color("#2a3440")
    ax.grid(True, color="#16202b", lw=0.5)
    ax.set_title(title, color="#e8eef5", fontsize=10, loc="left")
    for d in dims:
        kind = d[0]
        if kind == "h":   # horizontal dim: y1, y2, z, text
            _, a, b, z, t = d
            ax.annotate("", (a, z), (b, z), arrowprops=dict(arrowstyle="<->", color="#ffb14a", lw=0.8))
            ax.text((a + b) / 2, z + 0.6, t, color="#ffb14a", fontsize=7, ha="center", va="bottom")
        elif kind == "v":  # vertical dim: y, z1, z2, text
            _, y, a, b, t = d
            ax.annotate("", (y, a), (y, b), arrowprops=dict(arrowstyle="<->", color="#ffb14a", lw=0.8))
            ax.text(y + 0.6, (a + b) / 2, t, color="#ffb14a", fontsize=7, ha="left", va="center")
        elif kind == "t":  # label: y, z, text
            _, y, z, t = d
            ax.text(y, z, t, color="#c9d1da", fontsize=7, ha="left", va="center")


os.makedirs(f"{ROOT}/images", exist_ok=True)

fig, ax = plt.subplots(figsize=(14, 5.2), dpi=170, facecolor="#0b0f14")
draw(ax, (-66, 66), (-4, 40), f"Section through the 90° switch tower ({mode} cap)  —  mm",
     [("h", -63.5, 63.5, 37.0, "Ø127.0 over bumper"),
      ("v", 65.0, 0, 34.0, "34.0"),
      ("h", -40.8, 40.8, 35.2, "Ø81.6 strike face")])
fig.tight_layout(); fig.savefig(f"{ROOT}/images/section_full.png", facecolor=fig.get_facecolor()); plt.close(fig)

fig, ax = plt.subplots(figsize=(9, 7.2), dpi=170, facecolor="#0b0f14")
draw(ax, (36, 66), (-1.5, 38), "Rim detail: two light boxes, cap retention, band capture  —  mm",
     [("v", 64.6, 12.0, 21.0, "9.0 visible band"),
      ("h", 44.2, 50.3, 35.6, "6.1 halo"),
      ("h", 54.5, 58.5, 25.0, "4.0 gap"),
      ("h", 46.0, 50.5, 16.4, "4.5"),
      ("v", 37.0, 30.0, 27.5, "2.5 travel"),
      ("v", 65.2, 0.0, 1.5, "1.5 foot"),
      ("t", 52.9, 7.0, "side strip land Ø105"),
      ("t", 44.3, 32.6, "halo"),
      ("t", 41.2, 13.6, "deck"),
      ("t", 55.0, 3.0, "foot (TPU)"),
      ("t", 62.0, 6.5, "bumper")])
fig.tight_layout(); fig.savefig(f"{ROOT}/images/section_edge.png", facecolor=fig.get_facecolor()); plt.close(fig)
print("wrote images/section_full.png, images/section_edge.png")
