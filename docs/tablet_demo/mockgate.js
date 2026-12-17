// A pretend finish gate for the tablet demo. It answers the tablet page's
// requests (/s, /c, /r, /a) inside the browser, following the same rules as the
// real finish gate (firmware/Gate/hub.cpp and core.cpp), and takes "track"
// commands from the demo page around it: a runner crossing a beam, someone
// standing in a beam, a gate switched off, a loose sensor wire.
(function () {
  'use strict';
  var MIN_RUN_MS = 1000, MIN_LAP_MS = 2000, SETUP_HOLD_MS = 1500;
  var MAX_RUNNERS = 32, KEEP_RUNS = 1000, SHOWN = 100, MAX_BESTS = 96;
  var RF_PB = 1, RF_FIRST = 2;

  var G = {
    st: 0, t0: 0, res: 0, sp: [0, 0, 0], sq: 0, rv: 1, cv: 1, fl: 0, dl: 0, ln: '',
    rn: 'Emma', cs: '40 yd', one: 0, mx: 120, setupAt: -1e9, finishAt: -1e9,
    names: ['Emma', 'Leo', 'Mia', 'Dad'],
    gates: [
      { i: 'A1B2C3', r: 1, rg: 200, h: 1, on: true, wired: true, stand: false, pulseTo: 0, pulseD: 0, offAt: 0 },
      { i: 'D4E5F6', r: 2, rg: 200, h: 0, on: true, wired: true, stand: false, pulseTo: 0, pulseD: 0, offAt: 0 }
    ],
    runs: [],  // newest first: [epoch s, ms, name, course, flags, split1, split2, split3]
    best: []   // [name, course, ms]
  };
  var STAND_CM = 175;  // someone standing at the far side of a 6 ft lane

  function now() { return Date.now(); }
  function gateByRole(r) { for (var i = 0; i < G.gates.length; i++) if (G.gates[i].r === r) return G.gates[i]; return null; }
  function gateById(id) { for (var i = 0; i < G.gates.length; i++) if (G.gates[i].i === id) return G.gates[i]; return null; }
  function dist(g) {
    if (!g.on || !g.wired) return 0;
    if (g.stand) return STAND_CM;
    return now() < g.pulseTo ? g.pulseD : 0;
  }
  function blocked(g) { var d = dist(g); return d > 0 && d < g.rg; }

  // Like cleanText() in core.cpp: letters, digits, - . ' _ and single spaces.
  function clean(s, size) {
    var out = '', space = false;
    s = String(s || '');
    for (var i = 0; i < s.length && out.length + 1 < size; i++) {
      var c = s.charAt(i);
      if (c === ' ' || c === '\t') { space = out.length > 0; continue; }
      if (!/[A-Za-z0-9\-.'_]/.test(c)) continue;
      if (space) { if (out.length + 2 >= size) break; out += ' '; space = false; }
      out += c;
    }
    return out;
  }

  // ---- the clock (RunTimer and Records) ----
  function addRun(epoch, ms, name, course) {
    var flags = 0, delta = 0;
    if (name) {
      var b = null;
      for (var i = 0; i < G.best.length; i++) if (G.best[i][0] === name && G.best[i][1] === course) b = G.best[i];
      if (b) {
        delta = ms - b[2];
        if (ms < b[2]) { b[2] = ms; flags = RF_PB; }
      } else {
        if (G.best.length >= MAX_BESTS) G.best.pop();
        G.best.push([name, course, ms]);
        flags = RF_FIRST;
      }
    }
    G.runs.unshift([epoch, ms, name, course, flags, 0, 0, 0]);
    if (G.runs.length > KEEP_RUNS) G.runs.length = KEEP_RUNS;
    G.rv++;
    return [flags, delta];
  }
  function start(t) { G.st = 1; G.t0 = t; G.sp = [0, 0, 0]; }
  function finish(t) {
    var ms = t - G.t0, r = addRun(Math.floor(t / 1000), ms, G.rn, G.cs);
    G.st = 2; G.res = ms; G.sq++; G.fl = r[0]; G.dl = r[1]; G.ln = G.rn; G.finishAt = t;
  }
  function onBreak(role) {
    var t = now();
    if (t - G.setupAt < SETUP_HOLD_MS && G.st !== 1) return;  // Setup open: no new runs
    if (G.one) {
      if (role !== 1) return;
      if (G.st === 1) { if (t - G.t0 >= MIN_LAP_MS) finish(t); }
      else if (!(G.st === 2 && t - G.finishAt < MIN_LAP_MS)) start(t);
      return;
    }
    if (role === 2 && G.st !== 1) start(t);
    else if (role === 1 && G.st === 1 && t - G.t0 >= MIN_RUN_MS) finish(t);
  }
  function tick() { if (G.st === 1 && now() - G.t0 > G.mx * 1000) G.st = 0; }  // left going: cancelled

  // ---- what the track does (from the demo page) ----
  function cross(g) {
    g.pulseTo = now() + 260;
    g.pulseD = 60 + Math.floor(Math.random() * 90);
    if (g.on && g.wired && g.pulseD < g.rg) onBreak(g.r);
  }
  function track(m) {
    var g = m.gate === 'start' ? gateByRole(2) || G.gates[1] : gateByRole(1) || G.gates[0];
    if (m.cmd === 'cross') cross(g);
    else if (m.cmd === 'stand') {
      var was = g.stand;
      g.stand = !!m.on;
      if (g.stand && !was && g.on && g.wired && STAND_CM < g.rg) onBreak(g.r);
    } else if (m.cmd === 'power') { g.on = !!m.on; if (!g.on) g.offAt = now(); }
    else if (m.cmd === 'wire') g.wired = !!m.on;
  }
  window.addEventListener('message', function (e) {
    if (e.source !== window.parent || !e.data || e.data.gt !== 1) return;
    track(e.data);
  });
  // Tell the demo page what the beams and the clock are doing, for its drawing.
  setInterval(function () {
    if (window.parent === window) return;
    tick();
    var s = gateByRole(2) || G.gates[1], f = gateByRole(1) || G.gates[0];
    window.parent.postMessage({ gt: 1, st: G.st, one: G.one,
      start: { b: blocked(s), on: s.on, wired: s.wired, stand: s.stand },
      finish: { b: blocked(f), on: f.on, wired: f.wired, stand: f.stand } }, '*');
  }, 100);

  // ---- the gate's web pages ----
  function gateJson(g) {
    var t = now(), linked = g.h || g.on, d = dist(g);
    return { i: g.i, r: g.r, k: linked ? 1 : 0, b: linked && d > 0 && d < g.rg ? 1 : 0, d: linked ? d : 0, rg: g.rg,
      a: d ? 900 : 0, l: g.wired ? 1 : 0, s: linked ? 0 : Math.floor((t - g.offAt) / 1000), h: g.h };
  }
  function handle(url) {
    var qi = url.indexOf('?'), path = qi < 0 ? url : url.slice(0, qi), q = {};
    if (qi >= 0) url.slice(qi + 1).split('&').forEach(function (kv) {
      var e = kv.indexOf('='), k = e < 0 ? kv : kv.slice(0, e), v = e < 0 ? '' : kv.slice(e + 1);
      try { q[decodeURIComponent(k)] = decodeURIComponent(v.replace(/\+/g, ' ')); } catch (x) {}
    });
    tick();
    var t = now();
    if (path === '/s') {
      if ('setup' in q) G.setupAt = t;
      return [200, JSON.stringify({ st: G.st, el: G.st === 1 ? t - G.t0 : (G.st === 2 ? G.res : 0), sq: G.sq, rv: G.rv,
        cv: G.cv, sp: G.sp, fl: G.fl, dl: G.dl, ln: G.ln, rn: G.rn, cs: G.cs, one: G.one, g: G.gates.map(gateJson) })];
    }
    if (path === '/c') return [200, JSON.stringify({ cv: G.cv, mx: G.mx, one: G.one, names: G.names, rn: G.rn, cs: G.cs })];
    if (path === '/r') return [200, JSON.stringify({ rv: G.rv, n: G.runs.length, runs: G.runs.slice(0, SHOWN), best: G.best })];
    if (path !== '/a') return [404, 'Open http://192.168.4.1'];

    var x = q.x, txt = clean(q.n, 16), v = parseInt(q.v, 10), g = gateById(q.g || ''), ok = true, i;
    if (x === 'run') { if (txt && G.names.indexOf(txt) < 0) ok = false; else G.rn = txt; }
    else if (x === 'add') {
      if (!txt) ok = false;
      else {
        if (G.names.indexOf(txt) < 0) { if (G.names.length >= MAX_RUNNERS) ok = false; else G.names.push(txt); }
        if (ok) G.rn = txt;
      }
    } else if (x === 'del') {
      i = G.names.indexOf(txt);
      if (i < 0) ok = false; else { G.names.splice(i, 1); if (G.rn === txt) G.rn = ''; }
    } else if (x === 'course') { var c = clean(q.n, 12); if (!c) ok = false; else G.cs = c; }
    else if (x === 'cancel') { if (G.st === 1) G.st = 0; }
    else if (x === 'one') G.one = v ? 1 : 0;
    else if (x === 'max') { if (!(v >= 10 && v <= 3600)) ok = false; else G.mx = v; }
    else if (x === 'range') { if (!g || !(v >= 30 && v <= 800)) ok = false; else g.rg = v; }
    else if (x === 'role') {
      if (!g || g.h || !(v >= 2 && v <= 5)) ok = false;
      else { G.gates.forEach(function (o) { if (o !== g && o.r === v) o.r = g.r; }); g.r = v; }
    } else if (x === 'forget') { if (!g || g.h) ok = false; else G.gates.splice(G.gates.indexOf(g), 1); }
    else if (x === 'clearruns') { G.runs = []; G.rv++; }
    else if (x === 'clearall') { G.runs = []; G.best = []; G.fl = 0; G.dl = 0; G.rv++; }
    else ok = false;
    if (ok && x !== 'cancel' && x !== 'clearruns' && x !== 'clearall') G.cv++;
    return ok ? [200, 'ok'] : [400, 'err'];
  }

  // The page talks to the gate with XMLHttpRequest: answer it here instead.
  function FakeXHR() { this.readyState = 0; this.status = 0; this.responseText = ''; this.onreadystatechange = null; this._off = false; }
  FakeXHR.prototype.open = function (m, url) { this._url = url; this.readyState = 1; };
  FakeXHR.prototype.setRequestHeader = function () {};
  FakeXHR.prototype.abort = function () { this._off = true; };
  FakeXHR.prototype.send = function () {
    var x = this;
    setTimeout(function () {  // a few ms, like the gate over Wi-Fi
      if (x._off) return;
      var r = handle(x._url);
      x.status = r[0]; x.responseText = r[1]; x.readyState = 4;
      if (x.onreadystatechange) x.onreadystatechange();
    }, 12 + Math.random() * 20);
  };
  window.XMLHttpRequest = FakeXHR;

  // ---- Download results: the frame can't save files, so show what's inside ----
  function pad2(n) { return (n < 10 ? '0' : '') + n; }
  function secs(ms) { return Math.floor(ms / 1000) + '.' + pad2(Math.floor(ms % 1000 / 10)); }
  function ymd(d) { return d.getFullYear() + '-' + pad2(d.getMonth() + 1) + '-' + pad2(d.getDate()); }
  function csvRows() {
    var rows = [['Date', 'Time of day', 'Runner', 'Course', 'Seconds', 'Split 1', 'Split 2', 'Split 3', 'Note']];
    for (var i = G.runs.length - 1; i >= 0; i--) {
      var r = G.runs[i], d = new Date(r[0] * 1000);
      rows.push([ymd(d), pad2(d.getHours()) + ':' + pad2(d.getMinutes()) + ':' + pad2(d.getSeconds()), r[2] || 'Guest', r[3],
        secs(r[1]), r[5] ? secs(r[5]) : '', r[6] ? secs(r[6]) : '', r[7] ? secs(r[7]) : '',
        r[4] & RF_PB ? 'New best' : (r[4] & RF_FIRST ? 'First time' : '')]);
    }
    var bests = G.best.slice().sort(function (a, b) { return a[1] < b[1] ? -1 : (a[1] > b[1] ? 1 : a[2] - b[2]); });
    rows.push([], ['Best times'], ['Runner', 'Course', 'Seconds']);
    bests.forEach(function (b) { rows.push([b[0], b[1], secs(b[2])]); });
    return rows;
  }
  function esc(s) { return String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;'); }
  function showCsv() {
    var rows = csvRows(), name = 'gate-results-' + ymd(new Date()) + '.csv';
    var text = rows.map(function (r) { return r.join(','); }).join('\n');
    var w = document.createElement('div');
    w.id = 'csvView';
    w.setAttribute('style', 'position:absolute;left:0;top:0;right:0;bottom:0;z-index:50;background:#0b0b0b;overflow:auto;' +
      'padding:.6em 1em 2em;-webkit-user-select:text;user-select:text;color:#ddd');
    var h = '<button id="csvClose" style="float:right">Close</button><button id="csvCopy" style="float:right">Copy</button>' +
      '<h2 style="font-size:1.4em;margin:.2em 0 .3em;color:#fff">' + esc(name) + '</h2>' +
      '<div class="note">On the tablet this file goes to Downloads, to open in Google Sheets or Excel. ' +
      'This demo can\'t save files, so here is what\'s inside.</div>' +
      '<table style="border-collapse:collapse;font-size:.85em;margin-top:.6em;background:#fff;color:#111">';
    rows.forEach(function (r, n) {
      h += '<tr>';
      for (var c = 0; c < 9; c++) {
        var head = n === 0 || r[0] === 'Runner' || r[0] === 'Best times';
        h += '<td style="border:1px solid #ccc;padding:.15em .5em;white-space:nowrap;' + (head ? 'font-weight:bold;background:#eef2ee' : '') +
          '">' + esc(r[c] === undefined ? '' : r[c]) + '</td>';
      }
      h += '</tr>';
    });
    w.innerHTML = h + '</table>';
    document.body.appendChild(w);
    document.getElementById('csvClose').onclick = function () { w.parentNode.removeChild(w); };
    document.getElementById('csvCopy').onclick = function (e) {
      var btn = e.target;
      try {
        navigator.clipboard.writeText(text).then(function () { btn.textContent = 'Copied'; },
          function () { btn.textContent = 'Copy blocked here'; });
      } catch (x) { btn.textContent = 'Copy blocked here'; }
    };
  }
  document.addEventListener('click', function (e) {
    var t = e.target;
    while (t && t !== document && t.id !== 'bDl') t = t.parentNode;
    if (!t || t === document) return;
    e.preventDefault(); e.stopPropagation();
    showCsv();
  }, true);

  // ---- sample runners and times: yesterday and earlier today ----
  (function seed() {
    var day = 864e5, t = now();
    var y0 = new Date(t - day); y0.setHours(17, 5, 0, 0);
    var t0 = new Date(t); t0.setHours(t0.getHours() - 1, 10, 0, 0);
    var plan = [
      [y0, [['Emma', '40 yd', 5623], ['Leo', '40 yd', 5318], ['Mia', '40 yd', 6052], ['Dad', '40 yd', 6487],
        ['Emma', '40 yd', 5481], ['Leo', '40 yd', 5402], ['Mia', '40 yd', 5917], ['Emma', '40 yd', 5512],
        ['Dad', '40 yd', 6309], ['Leo', '60 yd', 7624], ['Emma', '60 yd', 7958], ['', '40 yd', 5774]]],
      [t0, [['Leo', '40 yd', 5276], ['Emma', '40 yd', 5554], ['Mia', '40 yd', 5881], ['Dad', '40 yd', 6402],
        ['Emma', '40 yd', 5413], ['Leo', '40 yd', 5361]]]
    ];
    plan.forEach(function (p) {
      var at = p[0].getTime();
      p[1].forEach(function (r) { addRun(Math.floor(at / 1000), r[2], r[0], r[1]); at += 150000 + Math.floor(Math.random() * 60000); });
    });
    var last = G.runs[0];
    G.sq = G.runs.length; G.ln = last[2]; G.fl = last[4];
  })();
})();
