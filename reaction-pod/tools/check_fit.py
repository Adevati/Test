#!/usr/bin/env python3
"""Interference check for the assembled pod.

Loads stl/assembly + stl/ghosts, computes the overlap volume of every pair of
solids, and reports anything above a small threshold. Expected (designed)
interferences are listed in EXPECTED and reported separately.
Runs both cap states: at rest and fully pressed (CAP_TRAVEL down).
"""
import itertools, os, sys
import numpy as np
import trimesh

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CAP_TRAVEL = 2.5
TOL = 0.5  # mm^3

# designed press-fits / crush features
EXPECTED = {
    frozenset(["halo", "top_body"]): "halo crush ribs (press fit)",
    frozenset(["deck", "top_body"]): "deck crush bumps (take up stack tolerance)",
    frozenset(["bumper", "base"]): "bumper 0.1 mm interference (snug)",
    frozenset(["foot", "base"]): "foot dovetail (TPU squeezes in)",
    frozenset(["cap_push", "mx"]): "switch nub preload on stem (pressed state)",
}


def load(path):
    return trimesh.load(path, force="mesh")


def vol_overlap(a, b):
    lo = np.maximum(a.bounds[0], b.bounds[0])
    hi = np.minimum(a.bounds[1], b.bounds[1])
    if np.any(hi <= lo):
        return 0.0
    try:
        inter = trimesh.boolean.intersection([a, b], engine="manifold")
        return float(inter.volume) if inter is not None and len(inter.faces) else 0.0
    except Exception as e:  # pragma: no cover
        print("  boolean failed:", e)
        return -1.0


def check(mode, pressed):
    names = ["top_body", "halo", "band", f"cap_{mode}", "deck", "base", "bumper", "foot"]
    meshes = {n: load(f"{ROOT}/stl/assembly/{n}.stl") for n in names}
    if mode == "prox":
        sp = load(f"{ROOT}/stl/assembly/lock_spacer.stl")
        for i, a in enumerate([90, 210, 330]):
            m = sp.copy()
            m.apply_transform(trimesh.transformations.rotation_matrix(np.radians(a), [0, 0, 1]))
            meshes[f"lock_spacer_{a}"] = m
    ghosts = ["battery", "foam", "xiao", "slide", "imu", "antenna",
              "strip_side", "strip_top", "magnets", "screws", "mx" if mode == "push" else "prox"]
    for g in ghosts:
        meshes[g] = load(f"{ROOT}/stl/ghosts/{g}.stl")
    if pressed:
        T = trimesh.transformations.translation_matrix([0, 0, -CAP_TRAVEL])
        for n in [f"cap_{mode}"] + (["prox"] if mode == "prox" else []):
            meshes[n].apply_transform(T)

    bad, ok = [], []
    for a, b in itertools.combinations(meshes, 2):
        if a in ghosts and b in ghosts and {a, b} != {"battery", "foam"}:
            pass  # ghosts vs ghosts still matter (two parts in one spot)
        v = vol_overlap(meshes[a], meshes[b])
        if v > TOL or v < 0:
            key = frozenset([a, b])
            (ok if key in EXPECTED else bad).append((a, b, v, EXPECTED.get(key, "")))
    state = "PRESSED" if pressed else "REST"
    print(f"\n== cap_{mode} / {state} ==")
    for a, b, v, why in ok:
        print(f"  expected  {a:12s} x {b:12s} {v:8.2f} mm^3  ({why})")
    for a, b, v, _ in bad:
        print(f"  CLASH     {a:12s} x {b:12s} {v:8.2f} mm^3")
    if not bad:
        print("  no unexpected interference")
    return bad


def summary():
    print("\n== part sizes (print orientation) ==")
    for n in ["top_body", "halo", "band", "cap_push", "cap_prox", "deck", "base",
              "bumper", "foot", "lock_spacer"]:
        m = load(f"{ROOT}/stl/print/{n}.stl")
        ext = m.bounds[1] - m.bounds[0]
        print(f"  {n:12s} {ext[0]:7.1f} x {ext[1]:7.1f} x {ext[2]:5.1f} mm   "
              f"vol {m.volume/1000:6.1f} cm^3   min z {m.bounds[0][2]:.2f}")
    allm = trimesh.util.concatenate([load(f"{ROOT}/stl/assembly/{n}.stl") for n in
                                     ["top_body", "base", "bumper", "foot", "cap_push"]])
    ext = allm.bounds[1] - allm.bounds[0]
    print(f"  ASSEMBLY     {ext[0]:7.1f} x {ext[1]:7.1f} x {ext[2]:5.1f} mm")


if __name__ == "__main__":
    clashes = []
    for mode in ["push", "prox"]:
        for pressed in ([False, True] if mode == "push" else [False]):
            clashes += check(mode, pressed)
    summary()
    sys.exit(1 if clashes else 0)
