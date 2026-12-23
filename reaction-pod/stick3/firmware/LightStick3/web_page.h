// web_page.h - the phone page the hub serves at http://192.168.4.1
#pragma once

static const char PAGE[] = R"PAGE(<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="apple-mobile-web-app-capable" content="yes">
<title>Light Sticks</title>
<style>
:root{color-scheme:dark;--bg:#05080c;--card:#0d151e;--line:#1d2b39;--ink:#e9f1f8;--mute:#8ea0b2;--c:#2fd9ff;--ok:#28ff46;--warn:#ffb020;--bad:#ff2040;--blue:#2850ff;--orange:#ff7800}
*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--ink);font:16px/1.4 system-ui,sans-serif;font-variant-numeric:tabular-nums}
main{max-width:560px;margin:0 auto;padding:14px 14px 40px}
h1{font-size:22px;margin:4px 0 12px;color:var(--c);letter-spacing:.04em}
h2{font-size:15px;color:var(--mute);margin:18px 0 8px;font-weight:600}
.card{background:var(--card);border:1px solid var(--line);border-radius:12px;padding:12px;margin-bottom:10px}
.st{display:flex;align-items:center;gap:10px}.st b{flex:1}
.dot{width:12px;height:12px;border-radius:50%;background:var(--mute);flex:none}
.small{font-size:13px;color:var(--mute)}
.seg{display:flex;border:1px solid var(--line);border-radius:10px;overflow:hidden;margin-bottom:10px}
.seg button{flex:1;border:0;background:none;color:var(--mute);font:inherit;padding:12px 4px}
.seg button.on{background:#13283a;color:var(--ink);box-shadow:inset 0 -3px 0 var(--c)}
.btn{display:block;width:100%;border:1px solid var(--line);background:#101c27;color:var(--ink);font:inherit;border-radius:10px;padding:12px;margin:6px 0}
.go{background:var(--c);color:#001018;border-color:var(--c);font-weight:700;font-size:20px;padding:16px}
.stop{background:var(--bad);border-color:var(--bad);color:#fff}
.cols{display:flex;flex-wrap:wrap;gap:8px;margin-bottom:10px}
.cols button{width:44px;height:44px;border-radius:50%;border:2px solid var(--line);font:600 11px system-ui;color:#001018;padding:0}
.cols button.on{border-color:var(--ink);box-shadow:0 0 0 3px var(--bg),0 0 0 5px var(--ink)}
.mini{width:auto;display:inline-block;padding:6px 12px;margin:0;font-size:14px}
.big{font-size:56px;font-weight:700;text-align:center;color:var(--c);line-height:1.1}
.row{display:flex;justify-content:space-around;text-align:center;margin-top:6px}.row div b{display:block;font-size:20px}
ol{margin:6px 0 0;padding-left:28px;columns:2}li{padding:2px 0}
#msg{text-align:center;color:var(--mute);min-height:1.4em;margin:6px 0}
details summary{cursor:pointer;color:var(--mute);padding:8px 0}
.seg.four button{font-size:14px;padding:12px 2px}
.team{display:inline-block;padding:1px 8px;border-radius:8px;font-size:13px;font-weight:700;color:#fff;margin-left:6px}
.tb{background:var(--blue)}.to{background:var(--orange);color:#1a0b00}
.vs{display:flex;align-items:center;gap:8px;text-align:center}.vs div{flex:1}.vs b{display:block;font-size:40px;line-height:1.1}
.vs .b b{color:#6f8cff}.vs .o b{color:var(--orange)}
[hidden]{display:none!important}
</style></head><body><main>
<h1>LIGHT STICKS</h1>
<div id="sticks"></div>
<h2>Drill</h2>
<div class="seg four" id="md"><button data-v="0">Random</button><button data-v="1">In turn</button><button data-v="2">Beat the clock</button><button data-v="3">Versus</button></div>
<div class="small" id="mdhelp"></div>
<div class="seg" id="age"><button data-v="0">Ages 6-8</button><button data-v="1">9-14</button><button data-v="2">Adults</button></div>
<div class="seg" id="hits"><button data-v="5">5 hits</button><button data-v="10">10</button><button data-v="20">20</button></div>
<div class="seg" id="secs" hidden><button data-v="10">10 s</button><button data-v="20">20 s</button><button data-v="30">30 s</button><button data-v="60">60 s</button><button data-v="90">90 s</button></div>
<div id="colbox"><div class="small">Target colour</div>
<div class="cols" id="col"><button data-v="0" style="background:#2fd9ff"></button><button data-v="1" style="background:#2850ff"></button><button data-v="2" style="background:#a032ff"></button><button data-v="3" style="background:#ff28c8"></button><button data-v="4" style="background:#ff7800"></button><button data-v="5" style="background:conic-gradient(#2fd9ff,#2850ff,#a032ff,#ff28c8,#ff7800,#2fd9ff)">mix</button></div></div>
<div class="card" id="vsbox" hidden><div id="teams"></div>
<div class="vs" style="margin-top:8px"><div class="b"><b id="sb">0</b><span class="small">blue wins</span></div><div class="small">vs</div><div class="o"><b id="so">0</b><span class="small">orange wins</span></div></div>
<button class="btn" id="swap">Swap teams</button><button class="btn" id="scr">Reset score</button></div>
<div class="small">Start a run</div>
<div class="seg" id="pl"><button data-v="0">Phone only</button><button data-v="1">Slap a ring</button><button data-v="2">Slap + repeat</button></div>
<div class="small" id="plhelp"></div>
<button class="btn go" id="go">Start</button>
<div id="msg"></div>
<div class="card"><div class="big" id="last">-</div>
<div class="row" id="stats"><div><b id="avg">-</b><span class="small">average</span></div><div><b id="best">-</b><span class="small">best</span></div><div><b id="miss">0</b><span class="small">misses</span></div></div>
<ol id="list"></ol></div>
<button class="btn" id="rst">Reset lights</button>
<details><summary>Setup: level and rig tuning</summary>
<div class="card"><b>Calibrate level</b><p class="small">Stand every stick on a hard, level floor (check with a spirit level or a phone level app). Wait until they're still, then tap. Each stick blinks green when it's done, or red if it was moving. Do this once.</p>
<button class="btn" id="cal">Calibrate level</button></div>
<div class="card"><b>Rig tuning</b> <span class="small" id="thr"></span>
<p class="small">Hang the sticks on the rig. 1) Tap <i>Record quiet</i> and let kids use the rig for a minute without touching the sticks. 2) Tap <i>Record slaps</i> and give each stick 5 real slaps, the way your youngest would. Then use the suggestion.</p>
<button class="btn" id="tq">Record quiet (60 s)</button><button class="btn" id="ts">Record slaps</button>
<div id="tune" class="small"></div>
<button class="btn" id="tuse" hidden></button><button class="btn" id="tclr">Use the age setting again</button></div>
</details>
</main><script>
const $=id=>document.getElementById(id);let S=null,busy=0;
const post=(p)=>fetch(p,{method:'POST'}).then(()=>poll());
function seg(id,v){for(const b of $(id).children)b.classList.toggle('on',b.dataset.v==String(v))}
const sel=(id,d)=>$(id).dataset.sel??d;
$('col').addEventListener('click',e=>{const v=e.target.dataset.v;if(v!==undefined){seg('col',v);$('col').dataset.sel=v;post('/color?v='+v)}});
$('pl').addEventListener('click',e=>{const v=e.target.dataset.v;if(v!==undefined){seg('pl',v);$('pl').dataset.sel=v;post('/play?v='+v)}});
$('md').addEventListener('click',e=>{const v=e.target.dataset.v;if(v!==undefined){seg('md',v);$('md').dataset.sel=v;post('/mode?v='+v);if(S)draw()}});
for(const id of['age','hits','secs'])$(id).addEventListener('click',e=>{const v=e.target.dataset.v;if(v!==undefined){seg(id,v);$(id).dataset.sel=v}});
$('go').onclick=()=>{if(S&&S.st>=1&&S.st<=3)post('/stop');else post('/start?mode='+sel('md',S.md)+'&age='+sel('age',S.age)+'&hits='+sel('hits',S.nh)+'&secs='+sel('secs',S.secs)+'&color='+sel('col',S.col))};
$('rst').onclick=()=>post('/stop');$('swap').onclick=()=>post('/swap');$('scr').onclick=()=>post('/score?a=reset');
const PLHELP=['Only this page starts a run.','Slap any ring to start a run, no phone needed.','Slap any ring to start. After each run the next one starts by itself 15 s later, until a run nobody hits.'];
const HELP=['One ring at a time, any ring. The same ring may come up to 3 times in a row.','One ring at a time, taking turns: ring 1, ring 2, ring 1…','Every ring lights at once and runs down together. Hit them all before the time runs out.','A race, side by side: one ring blue, one orange. Both run down together; the faster hit wins and glows green.'];
$('cal').onclick=()=>post('/cal');$('tq').onclick=()=>post('/tune?a=quiet');$('ts').onclick=()=>post('/tune?a=slaps');
$('tclr').onclick=()=>post('/tune?a=clear');
const sec=ms=>ms?(ms/1000).toFixed(2)+' s':'-';
// not ready (as the rings show it): red. Settling for a moment: amber
function status(s){
 if(!s.on)return['var(--mute)','Off or out of range'];
 const lean=(s.tilt/10).toFixed(0);
 if(s.fl&64){if(s.mode==2)return s.fl&1?['var(--ok)','Hanging, ready']:['var(--warn)','Hanging, settling'];
  if(s.fl&8)return['var(--bad)','Face down: turn me over'];
  if(s.mode==1)return['var(--bad)','On its edge: lay me flat'];
  return s.fl&1?['var(--ok)','Lying, ready']:['var(--warn)','Lying, settling'];}
 if(s.mode==2)return s.fl&1?['var(--ok)','Hanging, ready']:['var(--warn)','Hanging, settling'];
 if(s.mode==1||s.fl&8)return['var(--bad)','Stand me up'];
 if(!(s.fl&2))return['var(--bad)','Leaning '+lean+'°: press the pad flat'];
 return s.fl&1?['var(--ok)','Standing, ready']:['var(--warn)','Standing, settling'];}
// a ring's name on this page, from its id: "Ring 1" is the first in the list
function nm(id){const i=S.s.findIndex(k=>k.id==id);return i<0?'?':(S.s[i].fl&64?'Ring ':'Stick ')+(i+1)}
// versus: which two race. During and after a race the hub says; before it, the first two in the list
function teams(){const s=S;if(s.dm==3&&s.tb)return[s.tb,s.to];const on=s.s.filter(k=>k.on).map(k=>k.id);if(on.length<2)return[0,0];return s.sw?[on[1],on[0]]:[on[0],on[1]]}
function draw(){
 const s=S;for(const[id,v]of[['md',s.md],['age',s.age],['hits',s.nh],['secs',s.secs],['col',s.col],['pl',s.pl]])if(!$(id).dataset.sel)seg(id,v);
 const md=+sel('md',s.md),multi=md>=2,vs=md==3,run=s.st>=1&&s.st<=3,dm=run||s.st==4?s.dm:md;
 $('mdhelp').textContent=HELP[md];$('plhelp').textContent=PLHELP[+sel('pl',s.pl)];$('hits').hidden=multi;$('secs').hidden=!multi;$('colbox').hidden=vs;$('vsbox').hidden=!vs;
 const[tb,to]=teams();
 $('sticks').innerHTML=s.s.map((k,i)=>{const[c,t]=status(k);const tm=vs&&k.id==tb?'<span class="team tb">BLUE</span>':vs&&k.id==to?'<span class="team to">ORANGE</span>':'';return`<div class="card st"><span class="dot" style="background:${c}"></span><b>${k.fl&64?'Ring':'Stick'} ${i+1}${k.hub?' (hub)':''}${tm}<br><span class="small">${t}${k.mode==2?' · jump '+k.pk+' / bg '+k.bg:(k.fl&64&&k.pk?' · jolt '+(k.pk/100).toFixed(1)+' g':'')}</span></b><button class="btn mini" onclick="post('/find?id=${k.id}')">Find</button></div>`}).join('')||'<div class="card small">Looking for rings…</div>';
 $('teams').innerHTML=tb?`<span class="team tb">BLUE</span> ${nm(tb)} &nbsp; <span class="team to">ORANGE</span> ${nm(to)}`:'<span class="small">Versus needs two rings switched on.</span>';
 $('sb').textContent=s.sc[0];$('so').textContent=s.sc[1];
 $('go').textContent=run?'Stop':'Start';$('go').classList.toggle('stop',run);$('rst').hidden=run;
 const left=Math.max(0,Math.ceil((s.tt-s.el)/1000)),t=s.t;let msg='',big='-';
 if(s.st==1)msg='Get ready…';
 else if(run&&s.wait)msg=dm==3?'Waiting: both rings ready (lying flat and still)':'Waiting: set a ring ready';
 else if(dm<2){if(run)msg='Hit '+(s.done+1)+' of '+s.want;else if(s.st==4)msg='Done!';
  big=t.length?(t[t.length-1][0]?sec(t[t.length-1][0]):'miss'):'-';}
 else if(dm==2){if(s.st==3){msg='Hit them all! '+s.hits+' of '+s.nl;big=left+' s'}
  else if(s.st==4){msg=s.ct?'Beat the clock!':'Time ran out: '+s.hits+' of '+s.nl+' hit';big=s.ct?sec(s.ct):'✗'}}
 else{if(s.st==3){msg='Go!';big=left+' s'}
  else if(s.st==4){big=s.win==0?'BLUE WINS':s.win==1?'ORANGE WINS':s.win==2?'A TIE':'No hits';msg=s.t.map(x=>(x[1]==s.tb?'Blue ':'Orange ')+(x[0]?sec(x[0]):'miss')).join(' · ')}}
 if(s.st==0&&s.pl)msg='Slap any ring to start';
 else if(s.st==4&&s.nx)msg+=(msg?' · ':'')+'Next run in '+Math.ceil(s.nx/1000)+' s';
 else if(s.st==4&&s.pl)msg+=(msg?' · ':'')+'Slap a ring to go again';
 $('msg').textContent=msg;$('last').textContent=big;
 $('last').style.color=dm==3&&s.st==4?(s.win==0?'#6f8cff':s.win==1?'var(--orange)':'var(--ok)'):'';
 $('stats').hidden=dm>=2;$('avg').textContent=sec(s.avg);$('best').textContent=sec(s.best);$('miss').textContent=s.misses;
 $('list').innerHTML=dm==3?'':t.map(x=>`<li>${x[0]?sec(x[0]):'miss'} <span class="small">${nm(x[1])}</span></li>`).join('');
 $('thr').textContent='· now '+s.thr+' deg/s'+(s.tuned?' (tuned)':' (age setting)');
 let qm=0,sm=0,n=0;for(const k of s.s){qm=Math.max(qm,k.qm);if(k.sl){sm=n?Math.min(sm,k.sm):k.sm;n+=k.sl}}
 $('tune').innerHTML=s.s.map((k,i)=>`Stick ${i+1}: quiet ${k.qm}, ${k.sl} slaps, weakest ${k.sm}`).join('<br>');
 const sug=n&&qm&&sm>qm?Math.round((qm+sm)/2):0;const u=$('tuse');u.hidden=!sug;
 if(sug){u.textContent='Use '+sug+' deg/s';u.onclick=()=>post('/tune?a=set&v='+sug)}
 if(n&&sm<=qm)$('tune').innerHTML+='<br><b style="color:var(--warn)">The slaps were no bigger than the shaking. Hang the sticks from a steadier part of the rig.</b>';}
function poll(){if(busy)return;busy=1;fetch('/s').then(r=>r.json()).then(j=>{S=j;draw()}).catch(()=>{$('msg').textContent='Not connected: join the LightSticks Wi-Fi'}).finally(()=>busy=0)}
setInterval(poll,400);poll();
</script></body></html>)PAGE";
