#!/usr/bin/env python3
"""Cutaway drawings of the Light Stick v3, from the meshes in stick3/mesh.

  stick3/images/section.png   two cuts side by side: through two of the
                              board's corner posts and the power bank's wide
                              side (plane x = 17), and through the switch,
                              the sensor and the bank's narrow side (y = 0)
  stick3/images/seats.png     the dish seen from above, with each bought part
                              drawn over the seat that holds it

Run tools/build_stick3.py first.  Usage:  python3 tools/section_stick3.py
"""
import os, sys
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Polygon as MPoly
from matplotlib.collections import PolyCollection
from scipy.spatial import ConvexHull

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from check_stick3 import load  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BG, TXT, LEAD = "#0b0f14", "#c9d1da", "#ffb14a"
PRINTED = [("body", "#2b2f36", "#9aa3ad"), ("dish", "#2b2f36", "#9aa3ad"), ("keeper", "#3a4049", "#9aa3ad"),
           ("foot", "#111111", "#666"), ("diffuser", "#5fe3ff", "#e8fbff"), ("crown", "#5fe3ff", "#e8fbff")]
BOUGHT = {"bank": "#c0c6cc", "plug": "#888", "board": "#3bd16f", "usb_plug": "#888", "usb_joint": "#888",
          "imu": "#e0b040", "switchbox": "#d05050", "strip": "#fff4c2", "magnets": "#9aa0a8", "screws": "#d0d4da"}
# (target across, target z, label[, label z]): drawn beside the stick with a leader line
LABELS = {"x": [(30, 216, "crown: twist lock"), (18, 201.5, "keeper (holds the bank down)"),
                (22.6, 150, "LED strip, clipped into its spiral channel"),
                (37.2, 125, "clear diffuser, 9.8 mm out from the LEDs"), (5, 105, "power bank"),
                (17.5, 57, "bank sits on a 3 mm ledge"), (0, 30, "Sparkle Motion board", 33),
                (28, 22, "USB-A joint (its cradle: see seats.png)", 22), (20, 1.5, "foot ring (TPU)"),
                (-28.5, 24, "corner post: the board snaps under its lip"), (-9, 4, "magnet, pressed in")],
          "y": [(30, 216, "crown"), (23, 185, "keeper leg"), (-8, 175, "USB-A plug"), (25, 120, "anti-turn rib"),
                (36, 90, "clear diffuser"), (0, 105, "power bank"), (36, 27, "on/off switch: shelf + zip tie", 30),
                (40.5, 19, "window in the body", 17),
                (-28, 21, "motion sensor: pocket + zip tie"),
                (-10, 36, "board, on its corner posts (left)", 44), (5, 6, "cord bar")]}


def cut(mesh, axis, at):
    n = [1, 0, 0] if axis == "x" else [0, 1, 0]
    o = [at, 0, 0] if axis == "x" else [0, at, 0]
    s = mesh.section(plane_origin=o, plane_normal=n)
    if s is None:
        return []
    k = 1 if axis == "x" else 0          # horizontal coordinate of the drawing
    return [np.array(e)[:, [k, 2]] for e in s.discrete]


def style(ax, title):
    ax.set_facecolor(BG)
    ax.tick_params(colors="#7f8c99", labelsize=7)
    for sp in ax.spines.values():
        sp.set_color("#2a3440")
    ax.grid(True, color="#16202b", lw=0.5)
    ax.set_title(title, color="#e8eef5", fontsize=10, loc="left")


def draw(ax, axis, at, title):
    for name, fc, ec in PRINTED:
        for poly in cut(load(name), axis, at):
            ax.add_patch(MPoly(poly, closed=True, fc=fc, ec=ec, lw=0.6, alpha=0.95 if fc != "#5fe3ff" else 0.6))
    for name, c in BOUGHT.items():
        for poly in cut(load(name), axis, at):
            ax.add_patch(MPoly(poly, closed=True, fc=c, ec=c, lw=0.5, alpha=0.4, hatch="////"))
    for lab in LABELS[axis]:
        x, z, t = lab[:3]
        tz = lab[3] if len(lab) > 3 else z
        tx = 52 if x >= 0 else -52
        ax.annotate(t, (x, z), (tx, tz), color=TXT, fontsize=7, va="center", ha="left" if x >= 0 else "right",
                    arrowprops=dict(arrowstyle="-", color=LEAD, lw=0.6, shrinkA=2, shrinkB=0))
    ax.set_xlim(-112, 132); ax.set_ylim(-4, 224); ax.set_aspect("equal")
    style(ax, title)


# --------------------------------------------------------------- plan view
# (target x, target y, label, label x, label y)
SEATS = [(-14.5, -29, "4 corner posts: the board\nsnaps in under their lips", -62, -50),
         (18.5, -29, "", -62, -50),
         (2, -6.5, "Sparkle Motion board", 62, -12),
         (-28.5, 6, "motion sensor: 1 mm pocket,\nzip tie through the shelf", -62, 22),
         (36, -12, "on/off switch: shelf behind\nthe window, zip tie", 62, -40),
         (-12, 28, "USB-A joint: cradle,\nzip tie through it", -62, 52),
         (6, 36, "USB-C plug into the board", 62, 50),
         (15.6, -9, "3 magnets in the floor", 62, 14),
         (0, -44, "3 screws up into the body", 62, -62)]


def outlines(mesh):
    """Outline from above of each separate piece of a bought part."""
    out = []
    for piece in mesh.split(only_watertight=False):
        p = piece.vertices[:, :2]
        out.append(p[ConvexHull(p).vertices])
    return out


def plan(ax):
    m = load("dish")
    tri = m.vertices[m.faces]
    keep = m.face_normals[:, 2] > 0.05                         # faces you can see from above
    tri, nz = tri[keep], m.face_normals[keep, 2]
    order = np.argsort(tri[:, :, 2].max(axis=1))              # paint low faces first
    tri, nz = tri[order], nz[order]
    zc = tri[:, :, 2].mean(axis=1)
    shade = (0.25 + 0.45 * nz) * (0.55 + 0.45 * np.clip((zc - 2) / 30, 0, 1))
    cols = np.stack([shade * 0.80, shade * 0.86, shade * 0.95, np.ones_like(shade)], axis=1)
    ax.add_collection(PolyCollection(tri[:, :, :2], facecolors=cols, edgecolors="none", antialiased=False))
    for name, c in [("magnets", "#9aa0a8"), ("usb_joint", "#aaaaaa"), ("imu", "#e0b040"),
                    ("switchbox", "#ff6a6a"), ("board", "#3bd16f"), ("usb_plug", "#aaaaaa")]:
        for poly in outlines(load(name)):
            ax.add_patch(MPoly(poly, closed=True, fc=c, ec=c, lw=1.1, alpha=0.18))
            ax.add_patch(MPoly(poly, closed=True, fc="none", ec=c, lw=1.1, ls="--"))
    for x, y, t, tx, ty in SEATS:
        ax.annotate(t, (x, y), (tx, ty), color=TXT, fontsize=7.5, va="center", ha="left" if tx > 0 else "right",
                    arrowprops=dict(arrowstyle="-", color=LEAD, lw=0.7, shrinkA=2, shrinkB=0))
    ax.annotate("window\nside", (46, -1), (52, 30), color="#7f8c99", fontsize=7, ha="left", va="center",
                arrowprops=dict(arrowstyle="->", color="#7f8c99", lw=0.7))
    ax.set_xlim(-125, 135); ax.set_ylim(-70, 66); ax.set_aspect("equal")
    style(ax, "The dish from above: every part has a seat (dashed: the bought parts), mm")


def main():
    os.makedirs(os.path.join(ROOT, "stick3", "images"), exist_ok=True)
    fig, axs = plt.subplots(1, 2, figsize=(13, 7.4), dpi=160, facecolor=BG)
    draw(axs[0], "x", 17, "Cut through two board posts (x = 17), mm")
    draw(axs[1], "y", 0, "Cut through the switch and sensor (y = 0), mm")
    fig.tight_layout()
    out = os.path.join(ROOT, "stick3", "images", "section.png")
    fig.savefig(out, facecolor=fig.get_facecolor())
    print("wrote", os.path.relpath(out, ROOT))

    fig, ax = plt.subplots(figsize=(10, 5.6), dpi=180, facecolor=BG)
    plan(ax)
    fig.tight_layout()
    out = os.path.join(ROOT, "stick3", "images", "seats.png")
    fig.savefig(out, facecolor=fig.get_facecolor())
    print("wrote", os.path.relpath(out, ROOT))


if __name__ == "__main__":
    main()
