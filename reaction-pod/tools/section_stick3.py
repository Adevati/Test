#!/usr/bin/env python3
"""Cutaway drawings of the Light Stick v3, from the meshes in stick3/mesh.

  stick3/images/section.png   two cuts down the middle of the stick: front to
                              back (x = 0) and side to side (y = 0)
  stick3/images/seats.png     three slices across the hilt, seen from above,
                              with every bought part on its seat

Run tools/build_stick3.py first.  Usage:  python3 tools/section_stick3.py
"""
import os, sys
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import PathPatch
from matplotlib.path import Path
from shapely.geometry import Polygon
from shapely.geometry.polygon import orient

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from check_stick3 import load, UP  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BG, TXT, LEAD = "#0b0f14", "#c9d1da", "#ffb14a"
GLOW = "#5fe3ff"
PRINTED = [("hilt", "#2b2f36", "#9aa3ad"), ("dish", "#2b2f36", "#9aa3ad"), ("lid", "#3a4049", "#9aa3ad"),
           ("foot", "#111111", "#666"), ("core", "#d8dde2", "#ffffff"), ("crown", "#d8dde2", "#ffffff"),
           ("blade", GLOW, "#e8fbff"), ("divider", "#2b2f36", "#9aa3ad"), ("cap", "#ff7ad9", "#ffe3f6")]
BOUGHT = {"bank": "#c0c6cc", "plug": "#888", "board": "#3bd16f", "usb_joint": "#aaa", "socket": "#b08cff",
          "imu": "#e0b040", "switchbox": "#ff6a6a", "strip": "#fff4c2", "magnets": "#9aa0a8", "screws": "#d0d4da"}
MESH = {}


def mesh(n):
    if n not in MESH:
        MESH[n] = load(n)
    return MESH[n]


def cut(m, axis, at):
    """Filled regions of a plane cut, as shapely geometry (loops combined even-odd, so holes stay open)."""
    n = {"x": [1, 0, 0], "y": [0, 1, 0], "z": [0, 0, 1]}[axis]
    s = m.section(plane_origin=[at * v for v in n], plane_normal=n)
    if s is None:
        return None
    k = {"x": [1, 2], "y": [0, 2], "z": [0, 1]}[axis]
    geo = None
    for e in s.discrete:
        p = Polygon(np.array(e)[:, k]).buffer(0)
        if p.is_empty:
            continue
        geo = p if geo is None else geo.symmetric_difference(p)
    return geo


def patch(geo, **kw):
    if geo is None or geo.is_empty:
        return []
    out = []
    for p in getattr(geo, "geoms", [geo]):
        if p.geom_type != "Polygon":
            continue
        p = orient(p)
        verts, codes = [], []
        for ring in [p.exterior] + list(p.interiors):
            c = np.array(ring.coords)
            verts += c.tolist()
            codes += [Path.MOVETO] + [Path.LINETO] * (len(c) - 2) + [Path.CLOSEPOLY]
        out.append(PathPatch(Path(verts, codes), **kw))
    return out


def draw_cut(ax, axis, at, alpha_bought=0.45):
    for name, fc, ec in PRINTED:
        for pp in patch(cut(mesh(name), axis, at), fc=fc, ec=ec, lw=0.6, alpha=0.55 if name in ("blade", "cap") else 0.95):
            ax.add_patch(pp)
    for name, c in BOUGHT.items():
        for pp in patch(cut(mesh(name), axis, at), fc=c, ec=c, lw=0.6, alpha=alpha_bought, hatch="////"):
            ax.add_patch(pp)


def style(ax, title):
    ax.set_facecolor(BG)
    ax.tick_params(colors="#7f8c99", labelsize=7)
    for sp in ax.spines.values():
        sp.set_color("#2a3440")
    ax.grid(True, color="#16202b", lw=0.5)
    ax.set_title(title, color="#e8eef5", fontsize=10, loc="left")


def labels(ax, items, tx_r, tx_l):
    for lab in items:
        x, z, t = lab[:3]
        tz = lab[3] if len(lab) > 3 else z
        right = lab[4] if len(lab) > 4 else x >= 0
        ax.annotate(t, (x, z), (tx_r if right else tx_l, tz), color=TXT, fontsize=7, va="center",
                    ha="left" if right else "right",
                    arrowprops=dict(arrowstyle="-", color=LEAD, lw=0.6, shrinkA=2, shrinkB=0))


# (target across, target z, label[, label z[, label on the right]])
CUTS = {
    "x": ("Front to back, through the middle (x = 0), mm", [
        (0, 416.6 + UP, "V engraved in the cap", 428 + UP),
        (-38.9, 402 + UP, "cap: natural PETG, glows in its own colour", 408 + UP),
        (13, 394 + UP, "crown: snaps into the core; the cap screws into it", 396 + UP),
        (-34, 381.5 + UP, "divider: black, keeps the two colours apart", 368 + UP),
        (-30.9, 300 + UP, "blade: natural PETG", 300 + UP),
        (14.5, 270 + UP, "LED strip, stuck into its spiral channel", 278 + UP),
        (0, 240 + UP, "core: natural PETG, wires run down the middle", 252 + UP),
        (-34, 171 + UP, "collar: the blade is glued in", 190 + UP),
        (5, 161 + UP, "lid clamps the core's cone", 164 + UP),
        (0, 110, "power bank, ports down", 118),
        (16, 160 + UP, "strip wires: under the cone, down to the board", 134),
        (29, 88, "Mini Sparkle Motion board, in 4 corner seats", 94),
        (29, 40, "USB joint (its cradle is beside this cut)", 46),
        (-26, 50, "USB-C charging socket", 66),
        (-30, 27, "on/off switch behind its window", 36),
        (-8, 44, "USB-A plug", 18),
        (0, 19.5, "motion sensor on its deck", 4),
        (0, 5.5, "cord bar", -12),
        (-27, 1.5, "foot ring (TPU)", -20)]),
    "y": ("Side to side, through the middle (y = 0), mm", [
        (38.9, 400 + UP, "cap", 404 + UP),
        (35, 381.5 + UP, "divider (or the open ring)", 380 + UP),
        (30.9, 330 + UP, "blade", 330 + UP),
        (-15.6, 300 + UP, "strip", 300 + UP),
        (-40.7, 160 + UP, "lid screw, in a corner", 172 + UP),
        (27.9, 110, "end wall + web: locates the bank", 118),
        (11, 45, "USB-C plug (charging)", 66),
        (-8, 40, "USB-A plug (power out)", 30),
        (-38, 12, "dish screw", 12),
        (19.5, 4, "magnet, pressed in", -2)]),
}


def plan_labels(ax, items):
    for x, y, t, tx, ty in items:
        ax.annotate(t, (x, y), (tx, ty), color=TXT, fontsize=7, va="center", ha="left" if tx > x else "right",
                    arrowprops=dict(arrowstyle="-", color=LEAD, lw=0.6, shrinkA=2, shrinkB=0))


# (z, title, [(x, y, label, label x, label y)])
SLICES = [
    (21, "z 21: bottom of the hilt", [
        (-12, -28, "on/off switch on its shelf,\nbutton in the window", -60, -56),
        (11.5, 24.5, "USB joint in its cradle,\n2 zip ties", 16, 62),
        (-6, 3, "motion sensor on\nthe dish's deck", -54, 40),
        (-23, 8, "pillar", -66, 6),
        (20, -34.6, "dish screw boss", 62, -50),
        (38, 0, "dish screw boss", 62, -24)]),
    (50, "z 50: socket and plugs", [
        (0, -36, "USB-C socket,\nnut inside", -26, -64),
        (-8, 0, "USB-A plug", -66, 30),
        (11, 0, "USB-C plug", 62, -30),
        (11.5, 29, "USB joint", 42, 58),
        (-23, -8, "corner pillars: the plugs\npass between them", -60, -34)]),
    (103, "z 103: bank, board and its top seats", [
        (0, 0, "power bank", -66, 40),
        (0, 29, "board: parts face in", 16, 62),
        (-11, 34.5, "corner seat", -66, 58),
        (27.9, 14.2, "end wall + return", 62, -40),
        (33, 0, "web", 62, 22)]),
]


def main():
    os.makedirs(os.path.join(ROOT, "stick3", "images"), exist_ok=True)
    fig, axs = plt.subplots(1, 2, figsize=(13, 12.4), dpi=150, facecolor=BG)
    for ax, axis in zip(axs, ["x", "y"]):
        draw_cut(ax, axis, 0)
        title, items = CUTS[axis]
        labels(ax, items, 48, -48)
        ax.set_xlim(-135, 140); ax.set_ylim(-26, 436 + UP); ax.set_aspect("equal")
        style(ax, title)
    axs[0].text(-130, 428 + UP, "back: switch, socket", color="#7f8c99", fontsize=7, va="center")
    fig.tight_layout()
    out = os.path.join(ROOT, "stick3", "images", "section.png")
    fig.savefig(out, facecolor=fig.get_facecolor())
    print("wrote", os.path.relpath(out, ROOT))

    fig, axs = plt.subplots(1, 3, figsize=(15, 5.4), dpi=170, facecolor=BG)
    for ax, (z, title, items) in zip(axs, SLICES):
        draw_cut(ax, "z", z, alpha_bought=0.55)
        plan_labels(ax, items)
        ax.set_xlim(-100, 100); ax.set_ylim(-72, 72); ax.set_aspect("equal")
        style(ax, title)
        ax.text(98, -70, "back (switch, socket) is down", color="#7f8c99", fontsize=7, ha="right", va="bottom")
    fig.suptitle("Slices across the hilt, seen from above: every part has a seat (hatched: bought parts), mm",
                 color="#e8eef5", fontsize=11, x=0.01, ha="left")
    fig.tight_layout()
    out = os.path.join(ROOT, "stick3", "images", "seats.png")
    fig.savefig(out, facecolor=fig.get_facecolor())
    print("wrote", os.path.relpath(out, ROOT))


if __name__ == "__main__":
    main()
