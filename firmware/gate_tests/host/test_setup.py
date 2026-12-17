#!/usr/bin/env python3
"""Beam breaks while a tablet has Setup open must not start runs (people walk
through the beams to set the range), but a run already going still finishes.

  python3 test_setup.py ./host_hub
"""
import json, os, shutil, subprocess, sys, tempfile, time, urllib.request
HUB = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else './host_hub')
D = tempfile.mkdtemp(prefix='gate-setup-')
PORT = 8795
ok = True
def check(c, msg):
    global ok; print(('ok   ' if c else 'FAIL ') + msg); ok = ok and c
def get(path):
    with urllib.request.urlopen(f'http://127.0.0.1:{PORT}{path}', timeout=10) as r: return r.read()
def st(setup=False): return json.loads(get('/s?setup=1' if setup else '/s'))['st']
p = subprocess.Popen([HUB, str(PORT), D], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
try:
    for _ in range(50):
        try: get('/s'); break
        except Exception: time.sleep(0.1)
    st(setup=True); get('/sim?x=start'); time.sleep(0.2)
    check(st(setup=True) == 0, 'Setup open: the start beam does not start a run')
    get('/sim?x=finish'); time.sleep(0.2)
    check(st(setup=True) == 0, 'Setup open: the finish beam does nothing either')
    time.sleep(1.7)  # Setup closed: no more setup polls
    get('/sim?x=start'); time.sleep(0.2)
    check(st() == 1, 'Setup closed: the start beam starts a run')
    st(setup=True); time.sleep(1.1)
    get('/sim?x=finish'); time.sleep(0.2)
    check(st(setup=True) == 2, 'a run already going finishes with Setup open')
    r = json.loads(get('/r'))
    check(r['n'] == 1, 'exactly one run recorded')
finally:
    p.terminate(); p.wait(); shutil.rmtree(D, ignore_errors=True)
print('ALL OK' if ok else 'SOME FAILED')
sys.exit(0 if ok else 1)
