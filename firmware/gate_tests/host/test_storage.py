#!/usr/bin/env python3
"""Tests how the real finish-gate code (built as host_hub) saves and loads results:
conversion of the first version's file, trimming, power-cut recovery, clearing,
and the Download results file.

  g++ -std=gnu++17 -Istubs -I../../Gate -o host_hub host_hub.cpp ../../Gate/hub.cpp ../../Gate/core.cpp
  python3 test_storage.py ./host_hub
"""
import datetime, json, os, shutil, struct, subprocess, sys, tempfile, time, urllib.request, urllib.error
HUB = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else './host_hub')
D = tempfile.mkdtemp(prefix='gate-storage-')
ok = True
def check(c, msg):
    global ok; print(('ok   ' if c else 'FAIL ') + msg); ok = ok and c
def get(port, path):
    with urllib.request.urlopen(f'http://127.0.0.1:{port}{path}', timeout=20) as r: return r.status, dict(r.headers), r.read()
def j(port, path): return json.loads(get(port, path)[2])
def start(port):
    p = subprocess.Popen([HUB, str(port), D], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    for _ in range(50):
        try: get(port, '/s'); return p
        except Exception: time.sleep(0.1)
    raise SystemExit('no hub')
def runrec(epoch, ms, name='', course='40 yd', flags=0, tzq=0, split=(0, 0, 0)):  # RunRec in Gate/core.h
    return struct.pack('<II3I16s12sBb2x', epoch, ms, *split, name.encode(), course.encode(), flags, tzq)
def best(name, course, ms): return struct.pack('<16s12sI', name.encode(), course.encode(), ms)
assert len(runrec(1, 2)) == 52 and len(best('a', 'b', 1)) == 32
LOGHEAD = struct.pack('<IHHHH', 0x4C525447, 2, 52, 0, 0)
def fresh():
    shutil.rmtree(D, ignore_errors=True); os.makedirs(D)
T0 = 1765900000

# a) a full first-version file: 100 runs newest first, 48 best times
fresh()
runs = [runrec(T0 + i * 60, 5000 + i, 'R%d' % (i % 7), flags=(1 if i % 10 == 0 else 0)) for i in range(150)]
newest100 = runs[-100:][::-1]
bests = [best('B%d' % i, 'c%d' % (i % 3), 4000 + i) for i in range(48)]
with open(D + '/records.bin', 'wb') as f:
    f.write(struct.pack('<IHHHH', 0x52435447, 1, 100, 48, 52)); f.write(b''.join(newest100)); f.write(b''.join(bests))
p = start(8781); r = j(8781, '/r'); p.terminate(); p.wait()
check(r['n'] == 100 and len(r['runs']) == 100, 'full old file: 100 runs')
check(r['runs'][0][1] == 5149 and r['runs'][99][1] == 5050, 'full old file: newest first, nothing lost')
check(len(r['best']) == 48, 'full old file: 48 best times')
check(os.path.getsize(D + '/runs.log') == 12 + 100 * 52 and not os.path.exists(D + '/records.bin'), 'converted to the log')

# b) a log longer than 1,000 runs is trimmed to the newest 1,000 at start-up; c) a half-written run is ignored
fresh()
with open(D + '/runs.log', 'wb') as f:
    f.write(LOGHEAD); f.write(b''.join(runrec(T0 + i, 1000 + i) for i in range(1500))); f.write(b'\x01' * 20)
p = start(8782); r = j(8782, '/r')
check(r['n'] == 1000 and r['runs'][0][1] == 2499 and len(r['runs']) == 100, 'long log: newest 1000 kept, 100 listed')
check(os.path.getsize(D + '/runs.log') == 12 + 1000 * 52, 'long log trimmed on disk, half run dropped')
st, h, body = get(8782, '/results.csv?z=0'); txt = body.decode('utf-8-sig'); rows = [l for l in txt.split('\r\n') if l[:2] == '20']
check(len(rows) == 1000 and rows[0].endswith(',1.50,,,,') and rows[-1].endswith(',2.49,,,,'), '1000-run download: %d rows, oldest first (%d bytes)' % (len(rows), len(body)))
# d) clear the run list: bests stay; reset everything
get(8782, '/a?x=add&n=Zoe'); get(8782, '/s?t=%d&z=60' % int(time.time()))
get(8782, '/sim?x=start'); time.sleep(1.1); get(8782, '/sim?x=finish'); time.sleep(0.2)
check(j(8782, '/r')['n'] == 1000 and os.path.getsize(D + '/runs.log') == 12 + 1001 * 52, 'run 1001 appends; list stays at 1000')
get(8782, '/a?x=clearruns')
r = j(8782, '/r')
check(r['n'] == 0 and len(r['best']) == 1 and os.path.getsize(D + '/runs.log') == 12, 'clear run list: log emptied, best kept')
get(8782, '/a?x=clearall'); r = j(8782, '/r')
check(r['n'] == 0 and r['best'] == [], 'reset everything')
p.terminate(); p.wait()
p = start(8783); r = j(8783, '/r'); p.terminate(); p.wait()
check(r['n'] == 0 and r['best'] == [], 'reset survives a restart')

# e) power cut between writing the new log and renaming it: runs.tmp is used
fresh()
with open(D + '/runs.tmp', 'wb') as f: f.write(LOGHEAD + runrec(T0, 4321))
p = start(8784); r = j(8784, '/r'); p.terminate(); p.wait()
check(r['n'] == 1 and r['runs'][0][1] == 4321, 'finished temp file recovered')

# f) per-run time zones, no clock, splits, guest, notes, best-times order
fresh()
with open(D + '/runs.log', 'wb') as f:
    f.write(LOGHEAD)
    f.write(runrec(T0, 6123, 'Ann', '60 yd', flags=2 | 4, tzq=-20, split=(2100, 4050, 0)))   # UTC-5
    f.write(runrec(T0, 6000, 'Ann', '60 yd', flags=1 | 4, tzq=4))                           # UTC+1
    f.write(runrec(T0, 7000, 'Bo', '40 yd'))                                                # no zone: uses ?z=
    f.write(runrec(0, 65432, '', 'Shuttle'))                                                 # no clock
with open(D + '/bests.bin', 'wb') as f:
    f.write(struct.pack('<IHHHH', 0x42425447, 2, 32, 4, 0))
    f.write(best('Ann', '60 yd', 6000) + best('Bo', '40 yd', 7000) + best('Cy', '40 yd', 6500) + best('Di', '100 m', 12000))
p = start(8785); get(8785, '/s?t=%d' % T0)
st, h, body = get(8785, '/results.csv?z=-480'); p.terminate(); p.wait()
txt = body.decode('utf-8-sig'); L = txt.split('\r\n')
def loc(m): return (datetime.datetime.fromtimestamp(T0, datetime.timezone.utc) + datetime.timedelta(minutes=m)).strftime('%Y-%m-%d,%H:%M:%S')
check(L[1] == loc(-300) + ',Ann,60 yd,6.12,2.10,4.05,,First time', 'run keeps its own zone (UTC-5), splits')
check(L[2] == loc(60) + ',Ann,60 yd,6.00,,,,New best', 'run keeps its own zone (UTC+1)')
check(L[3] == loc(-480) + ',Bo,40 yd,7.00,,,,', 'older run uses the tablet zone')
check(L[4] == ',,Guest,Shuttle,65.43,,,,', 'no clock: blank date; guest; over a minute in seconds')
check(L[7:12] == ['Runner,Course,Seconds', 'Di,100 m,12.00', 'Cy,40 yd,6.50', 'Bo,40 yd,7.00', 'Ann,60 yd,6.00'], 'best times by course, fastest first')
check(h['Content-Disposition'] == 'attachment; filename="gate-results-%s.csv"' % loc(-480)[:10], 'dated file name: ' + h['Content-Disposition'])
shutil.rmtree(D, ignore_errors=True)
print('ALL OK' if ok else 'SOME FAILED')
sys.exit(0 if ok else 1)
