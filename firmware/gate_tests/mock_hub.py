#!/usr/bin/env python3
"""A stand-in finish gate for testing the tablet page on a computer.

  python3 firmware/gate_tests/mock_hub.py [port]      then open http://localhost:8000

It serves firmware/web/index.html and answers /s, /c, /r and /a like the real
gate. Extra test hooks (not on the real gate):
  /sim?x=start | finish | split&k=1 | block&g=ID | clear&g=ID | drop&g=ID
"""
import json
import sys
import time
import urllib.parse
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

PAGE = Path(__file__).resolve().parent.parent / "web" / "index.html"

state = {
    "st": 0, "t0": 0.0, "res": 0, "sp": [0, 0, 0], "sq": 0, "rv": 1, "cv": 1,
    "fl": 0, "dl": 0, "ln": "", "rn": "", "cs": "40 yd", "one": 0, "mx": 120,
    "names": ["Emma", "Leo", "Dad"],
    "gates": [
        {"i": "A1B2C3", "r": 1, "k": 1, "b": 0, "d": 0, "rg": 200, "a": 0, "l": 1, "s": 0, "h": 1},
        {"i": "D4E5F6", "r": 2, "k": 1, "b": 0, "d": 0, "rg": 200, "a": 0, "l": 1, "s": 0, "h": 0},
    ],
    "runs": [], "best": [],
}


def now_ms():
    return int((time.time() - state["t0"]) * 1000)


def finish():
    if state["st"] != 1:
        return
    ms = now_ms()
    state.update(st=2, res=ms, sq=state["sq"] + 1)
    name, course = state["rn"], state["cs"]
    flags, delta = 0, 0
    if name:
        b = next((b for b in state["best"] if b[0] == name and b[1] == course), None)
        if b:
            delta = ms - b[2]
            if ms < b[2]:
                b[2] = ms
                flags = 1
        else:
            state["best"].append([name, course, ms])
            flags = 2
    state.update(fl=flags, dl=delta, ln=name)
    state["runs"].insert(0, [int(time.time()), ms, name, course, flags] + state["sp"])
    state["rv"] += 1


class H(BaseHTTPRequestHandler):
    def log_message(self, *a):
        pass

    def send(self, code, body, ctype="application/json"):
        b = body.encode() if isinstance(body, str) else body
        self.send_response(code)
        self.send_header("Content-Type", ctype)
        self.send_header("Content-Length", str(len(b)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(b)

    def do_GET(self):
        u = urllib.parse.urlparse(self.path)
        q = {k: v[0] for k, v in urllib.parse.parse_qs(u.query, keep_blank_values=True).items()}
        s = state
        if u.path in ("/", "/index.html"):
            return self.send(200, PAGE.read_bytes(), "text/html")
        if u.path == "/s":
            el = now_ms() if s["st"] == 1 else (s["res"] if s["st"] == 2 else 0)
            return self.send(200, json.dumps({
                "st": s["st"], "el": el, "sq": s["sq"], "rv": s["rv"], "cv": s["cv"], "sp": s["sp"],
                "fl": s["fl"], "dl": s["dl"], "ln": s["ln"], "rn": s["rn"], "cs": s["cs"],
                "one": s["one"], "g": s["gates"]}))
        if u.path == "/c":
            return self.send(200, json.dumps({"cv": s["cv"], "mx": s["mx"], "one": s["one"],
                                              "names": s["names"], "rn": s["rn"], "cs": s["cs"]}))
        if u.path == "/r":
            return self.send(200, json.dumps({"rv": s["rv"], "n": len(s["runs"]), "runs": s["runs"][:100],
                                              "best": s["best"]}))
        if u.path == "/results.csv":  # simpler than the real gate's: enough to test the button
            rows = ["Date,Time of day,Runner,Course,Seconds"]
            for r in reversed(s["runs"]):
                t = time.strftime("%Y-%m-%d,%H:%M:%S", time.localtime(r[0]))
                rows.append(f"{t},{r[2] or 'Guest'},{r[3]},{r[1] // 1000}.{r[1] % 1000 // 10:02d}")
            self.send_response(200)
            body = ("\r\n".join(rows) + "\r\n").encode()
            self.send_header("Content-Type", "text/csv; charset=utf-8")
            self.send_header("Content-Disposition", 'attachment; filename="gate-results.csv"')
            self.send_header("Content-Length", str(len(body)))
            self.end_headers()
            self.wfile.write(body)
            return
        if u.path == "/a":
            x, n, v, g = q.get("x"), q.get("n", ""), q.get("v", ""), q.get("g", "")
            if x == "run":
                s["rn"] = n
            elif x == "add":
                if n not in s["names"]:
                    s["names"].append(n)
                s["rn"] = n
            elif x == "del":
                s["names"] = [m for m in s["names"] if m != n]
            elif x == "course":
                s["cs"] = n[:11]
            elif x == "cancel":
                s["st"] = 0
            elif x == "one":
                s["one"] = int(v)
            elif x == "max":
                s["mx"] = int(v)
            elif x == "range":
                for gate in s["gates"]:
                    if gate["i"] == g:
                        gate["rg"] = int(v)
            elif x == "role":
                for gate in s["gates"]:
                    if gate["i"] == g:
                        gate["r"] = int(v)
            elif x == "clearruns":
                s["runs"] = []
                s["rv"] += 1
            elif x == "clearall":
                s["runs"], s["best"] = [], []
                s["rv"] += 1
            s["cv"] += 1
            return self.send(200, "ok", "text/plain")
        if u.path == "/sim":
            x = q.get("x")
            if x == "start":
                s.update(st=1, t0=time.time(), sp=[0, 0, 0])
            elif x == "finish":
                finish()
            elif x == "split":
                s["sp"][int(q.get("k", "1")) - 1] = now_ms()
            elif x in ("block", "clear", "drop"):
                for gate in s["gates"]:
                    if gate["i"] == q.get("g"):
                        gate["b"] = 1 if x == "block" else 0
                        gate["d"] = 150 if x == "block" else 0
                        if x == "drop":
                            gate["k"], gate["s"] = 0, 12
            return self.send(200, "ok", "text/plain")
        return self.send(404, "not found", "text/plain")


if __name__ == "__main__":
    port = int(sys.argv[1]) if len(sys.argv) > 1 else 8000
    print(f"Mock finish gate on http://localhost:{port}")
    ThreadingHTTPServer(("127.0.0.1", port), H).serve_forever()
