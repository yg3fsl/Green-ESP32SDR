#pragma once
// ESP32SDR - halaman web (satu file statis, disimpan di flash)
// Sumber asli: ESPica32 | Diedit oleh: Haikal YG3FSL
// Semua data diisi lewat /api/info, /api/state, /api/debug dan aksi POST /api/*.

static const char PAGE_HTML[] PROGMEM = R"SDR(<!doctype html>
<html lang="id" data-theme="orange"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#000000">
<title>Green ESP32SDR</title>
<style>
:root{--rgb:70,255,95;--bg:#010301;--scr:#020902;--g:#46ff5f;--g2:#2fe04b;--dim:#1f8a31;--dim2:#0f4a1a;--line:rgba(var(--rgb),.32);
--inv:#021b07;--amber:#ffc23d;--bad:#ff5b5b;--ok:#46ff5f;--warn:#ffc23d;
--mono:"DejaVu Sans Mono","Lucida Console","Consolas","Menlo","Courier New",monospace;--glow:0 0 6px rgba(var(--rgb),.45)}
*{box-sizing:border-box}
html,body{margin:0;background:var(--bg);color:var(--g);font:600 14px/1.45 var(--mono);-webkit-tap-highlight-color:transparent}
body{background:radial-gradient(900px 500px at 50% -10%,rgba(var(--rgb),.07),transparent 70%),var(--bg);min-height:100vh;padding-bottom:46px}
body:after{content:"";position:fixed;inset:0;pointer-events:none;background:repeating-linear-gradient(0deg,rgba(0,0,0,.22) 0 1px,transparent 1px 3px);z-index:20}
.wrap{max-width:1000px;margin:0 auto;padding:12px 12px 24px}
/* bilah status atas (ala layar radio) */
header{display:flex;align-items:center;gap:10px;margin:2px 0 4px;padding:4px 2px;border-bottom:2px solid var(--g);text-shadow:var(--glow)}
header .st{font-weight:800;letter-spacing:1px;text-transform:uppercase}
.inv{background:var(--g);color:var(--inv);padding:0 8px;font-weight:800;text-shadow:none;letter-spacing:.5px}
header .tz{flex:1;min-width:0;text-align:center;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;font-weight:800;letter-spacing:.5px}
.dot{width:9px;height:9px;background:var(--dim);display:inline-block;flex:none}
.dot.ok{background:var(--g);box-shadow:var(--glow)}.dot.bad{background:var(--bad)}.dot.warn{background:var(--amber);animation:bl 1s steps(2) infinite}
@keyframes bl{50%{opacity:.2}}
.hb{display:flex;align-items:center;gap:6px;white-space:nowrap}
.zone{text-align:center;font-weight:700;margin:2px 0 12px;color:var(--g);text-shadow:var(--glow);border-bottom:1px solid var(--line);padding-bottom:4px;letter-spacing:.5px}
.grid{display:grid;gap:14px;grid-template-columns:minmax(0,1fr)}.grid>*{min-width:0}
@media(min-width:860px){.grid{grid-template-columns:minmax(0,1.2fr) minmax(0,1fr)}.span2{grid-column:1/-1}}
.card{background:var(--scr);border:2px solid var(--dim);border-radius:4px;padding:12px 14px 14px;box-shadow:inset 0 0 40px rgba(var(--rgb),.04),0 0 0 1px #000}
.card h3{margin:-12px -14px 12px;padding:3px 12px;background:var(--g);color:var(--inv);font-size:14px;font-weight:800;text-transform:uppercase;letter-spacing:1px;display:flex;justify-content:space-between;align-items:center}
.card h3 i{display:none}
.card h3:after{content:"\25AE\25AE\25AE";letter-spacing:-2px;font-size:11px;opacity:.75}
.note{border:2px solid var(--amber);color:var(--amber);padding:10px 12px;margin:10px 0 14px;background:rgba(255,194,61,.06)}
.note b{color:var(--amber)}
/* layar utama */
.lcd{position:relative;padding:4px 2px 6px;cursor:ns-resize;user-select:none;text-shadow:var(--glow)}
.ch{font-size:20px;font-weight:800;letter-spacing:.5px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;text-transform:uppercase}
.freq{font:800 clamp(40px,10vw,64px)/1.05 var(--mono);font-variant-numeric:tabular-nums;text-align:center;margin:8px 0 10px;letter-spacing:1px;color:var(--g);text-shadow:0 0 14px rgba(var(--rgb),.55)}
.freq small{font-size:.3em;margin-left:8px;color:var(--g2);letter-spacing:0}
.srow{display:flex;align-items:center;gap:10px}
.sbar{flex:1;height:12px;border:1px solid var(--g2);padding:1px;background:repeating-linear-gradient(90deg,rgba(var(--rgb),.13) 0 7px,transparent 7px 9px)}
.sbar div{height:100%;width:0;background:repeating-linear-gradient(90deg,var(--g) 0 7px,transparent 7px 9px);transition:width .3s steps(12);box-shadow:var(--glow)}
.srow b{min-width:74px;text-align:right;font-size:15px}
.sscale{position:relative;height:14px;font-size:10px;color:var(--dim);margin:3px 84px 0 0;font-variant-numeric:tabular-nums;text-shadow:none}
.sscale span{position:absolute;transform:translateX(-50%)}.sscale span:first-child{transform:none}.sscale span:last-child{transform:translateX(-100%)}
.sep{border-top:2px solid var(--g);margin:10px 0 8px;box-shadow:var(--glow)}
.det{font-size:16px;font-weight:800;display:flex;gap:12px;align-items:center;flex-wrap:wrap}
.det2{font-size:13px;color:var(--g2);margin-top:3px}
.big2{font-size:18px;font-weight:800;margin-top:8px}
.tag{padding:0 6px;background:var(--g);color:var(--inv);font-weight:800;text-shadow:none}
.tag.ovl{background:var(--bad);color:#000}
.mhz{color:var(--g2);font-size:13px}
.row{display:flex;gap:8px;align-items:center}
.tune{margin:14px 0 4px}
input,button,select{font:inherit;color:inherit}
input[type=text],input[type=number],input[type=password]{width:100%;background:#000;border:1.5px solid var(--dim);border-radius:2px;padding:10px 11px;outline:none;color:var(--g);caret-color:var(--g);font-weight:700}
input::placeholder{color:var(--dim)}
input:focus{border-color:var(--g);box-shadow:0 0 0 1px var(--g),var(--glow)}
#fi{min-width:0;flex:1;text-align:center;font-size:18px;font-weight:800}
button{cursor:pointer;border:1.5px solid var(--g2);background:transparent;color:var(--g);border-radius:2px;padding:9px 12px;font-weight:800;text-transform:uppercase;letter-spacing:.5px;white-space:nowrap;transition:background .1s}
button:hover{background:rgba(var(--rgb),.12)}button:active{background:var(--g);color:var(--inv)}
button.pri{background:var(--g);color:var(--inv);border-color:var(--g);box-shadow:var(--glow)}
button.pri:hover{filter:brightness(1.15)}
button.sq{width:48px;height:46px;padding:0;font-size:24px;flex:none}
button.dng{color:var(--bad);border-color:var(--bad)}button.dng:active{background:var(--bad);color:#000}
button:disabled{opacity:.4;cursor:default}
.lbl{display:flex;justify-content:space-between;align-items:center;font-size:12px;color:var(--g2);margin:14px 0 6px;text-transform:uppercase;letter-spacing:1px;border-bottom:1px dashed var(--line);padding-bottom:3px}
.lbl b{color:var(--g);letter-spacing:0}
.chips{display:flex;flex-wrap:wrap;gap:5px}
.chips button{flex:1 1 auto;padding:6px 8px;font-size:12.5px;border-color:var(--dim);text-transform:none}
.chips button.on,.seg button.on{background:var(--g);color:var(--inv);border-color:var(--g);box-shadow:var(--glow)}
.seg{display:flex;gap:4px}
.seg button{flex:1;padding:7px 2px;font-size:13px;border-color:var(--dim)}
input[type=range]{-webkit-appearance:none;appearance:none;width:100%;height:14px;background:linear-gradient(90deg,transparent var(--p,40%),#000 var(--p,40%)),repeating-linear-gradient(90deg,var(--g) 0 6px,transparent 6px 8px);border:1px solid var(--g2);outline:none;margin:6px 0}
input[type=range]::-webkit-slider-thumb{-webkit-appearance:none;width:12px;height:22px;background:var(--g);border:2px solid #000;box-shadow:var(--glow)}
input[type=range]::-moz-range-thumb{width:10px;height:20px;background:var(--g);border:2px solid #000;border-radius:0}
.sw{display:flex;align-items:center;justify-content:space-between;gap:12px;padding:10px 0;border-top:1px dashed var(--line)}
.sw:first-of-type{border-top:0}
.sw span small{display:block;color:var(--dim);font-size:12px;font-weight:600}
.tg{position:relative;width:58px;height:26px;flex:none;padding:0;border:1.5px solid var(--dim);font-size:0}
.tg:after{content:"OFF";position:absolute;inset:0;display:grid;place-items:center;font-size:12px;color:var(--dim)}
.tg.on{background:var(--g);border-color:var(--g);box-shadow:var(--glow)}.tg.on:after{content:"ON";color:var(--inv)}
.meter{height:12px;border:1px solid var(--g2);position:relative;overflow:hidden;margin-top:6px}
.meter div{position:absolute;left:0;top:1px;bottom:1px;background:repeating-linear-gradient(90deg,var(--ok) 0 6px,transparent 6px 8px)!important;transition:width .3s}
.meter em{position:absolute;top:0;bottom:0;width:2px;background:var(--amber)}
.stats{display:grid;grid-template-columns:repeat(3,1fr);gap:6px;margin-top:12px}
.stat{border:1.5px solid var(--dim);padding:8px;text-align:center}
.stat b{display:block;font-size:20px;font-variant-numeric:tabular-nums;text-shadow:var(--glow)}.stat small{color:var(--g2);font-size:11px;text-transform:uppercase}
.sv{display:flex;align-items:center;gap:10px;padding:8px 10px;border:1.5px solid var(--dim);margin-bottom:6px}
.sv.act{border-color:var(--g);box-shadow:inset 3px 0 0 var(--g)}
.av{width:30px;height:30px;display:grid;place-items:center;background:var(--g);color:var(--inv);font-weight:800;flex:none}
.sv .n{flex:1;min-width:0}.sv .n b{display:block;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.sv .n small{color:var(--g2);font-size:12px;display:block;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;font-weight:600}
.sv button{padding:6px 10px;font-size:12px}
.badge{font-size:11px;padding:0 6px;background:var(--g);color:var(--inv);margin-left:6px}
.empty{color:var(--dim);text-align:center;padding:12px;border:1.5px dashed var(--dim)}
form .f2{display:grid;grid-template-columns:1fr 100px;gap:8px}
form>*{margin-bottom:8px}
.hint{color:var(--dim);font-size:12px;font-weight:600}
code{color:var(--g2)}
a{color:var(--g);text-decoration:underline dotted}
details summary{cursor:pointer;color:var(--g2);list-style:none;display:flex;align-items:center;justify-content:space-between;text-transform:uppercase;font-size:13px}
details summary::-webkit-details-marker{display:none}
details summary:after{content:"[+]"}details[open] summary:after{content:"[-]"}
pre{white-space:pre-wrap;font:600 12px/1.5 var(--mono);background:#000;border:1.5px solid var(--dim);padding:10px;max-height:420px;overflow:auto;color:var(--g);text-shadow:var(--glow)}
.kv{display:grid;grid-template-columns:auto 1fr;gap:4px 14px;font-size:13px}.kv span{color:var(--g2)}
footer{text-align:center;color:var(--dim);font-size:12px;margin-top:20px;line-height:1.8}
footer b{color:var(--g)}
.okbar{position:fixed;left:0;right:0;bottom:0;z-index:10;background:var(--g);color:var(--inv);display:flex;justify-content:space-between;gap:10px;padding:6px 14px;font-weight:800;box-shadow:0 0 18px rgba(var(--rgb),.35)}
.okbar span{white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
#toast{position:fixed;left:50%;bottom:54px;transform:translate(-50%,20px);opacity:0;pointer-events:none;background:#000;color:var(--g);border:2px solid var(--g);padding:9px 14px;box-shadow:var(--glow);transition:all .2s;max-width:92vw;z-index:30;text-shadow:var(--glow)}
#toast.show{opacity:1;transform:translate(-50%,0)}#toast.err{border-color:var(--bad);color:var(--bad)}
.alert{border:2px solid var(--bad);color:var(--bad);padding:9px 11px;margin-bottom:12px;font-size:13px}
.alert b{color:#ff8a8a}.alert small{color:#ff9d9d}
.alert.ok{border-color:var(--g);color:var(--g)}
.wst{display:flex;align-items:center;gap:10px;padding:10px;border:1.5px solid var(--dim)}
.wst>div{flex:1;min-width:0}.wst b{display:block;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;text-transform:uppercase}.wst small{color:var(--g2);font-size:12px}
.wbars{display:inline-flex;align-items:flex-end;gap:2px;height:16px}.wbars i{width:4px;background:var(--dim2)}.wbars i.on{background:var(--g);box-shadow:var(--glow)}
header .wbars i{background:rgba(var(--rgb),.18)}
.lbl .mini{padding:2px 10px;font-size:11px}
.wn{display:flex;align-items:center;gap:10px;padding:8px 10px;border:1.5px solid var(--dim);margin-bottom:5px;cursor:pointer}
.wn:hover{border-color:var(--g2)}.wn.sel{border-color:var(--g);background:rgba(var(--rgb),.08);box-shadow:inset 3px 0 0 var(--g)}
.wn .n{flex:1;min-width:0}.wn .n b{display:block;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}.wn small{color:var(--g2);font-size:12px;font-weight:600}
.wn .cur{font-size:11px;padding:0 6px;background:var(--g);color:var(--inv)}
.eye{font-size:16px}
.prog{display:flex;align-items:center;gap:10px;padding:10px;border:1.5px solid var(--dim);margin-top:4px}
.prog b{display:block}.prog small{color:var(--g2);font-size:12px;font-weight:600}
.spin{width:18px;height:18px;border:3px solid var(--dim2);border-top-color:var(--g);animation:sp .8s steps(8) infinite;flex:none}
@keyframes sp{to{transform:rotate(360deg)}}
.prog.ok{border-color:var(--g)}.prog.ok .spin{animation:none;background:var(--g);border-color:var(--g)}
.prog.bad{border-color:var(--bad);color:var(--bad)}.prog.bad .spin{animation:none;border-color:var(--bad)}
html[data-theme=orange]{--rgb:255,125,15;--ok:#ff8a1a;--g:#ff8a1a;--g2:#ffae4a;--dim:#94500f;--dim2:#4a2606;--inv:#1c0b00;--bg:#030100;--scr:#0a0400;--line:rgba(255,150,40,.32);--glow:0 0 6px rgba(255,150,40,.5)}
html[data-theme=orange] body{background:radial-gradient(900px 500px at 50% -10%,rgba(255,150,40,.08),transparent 70%),var(--bg)}
.hide{display:none!important}
</style></head><body><div class="wrap">

<header>
 <span class="dot" id="dot"></span><span class="st" id="pt">IDLE</span><span class="inv" id="hm">KIWI</span>
 <span class="tz" id="fwn">Green ESP32SDR</span>
 <span class="hb"><span class="wbars" id="hbars"></span><span id="hrs"></span></span>
</header>
<div class="zone" id="zone">Zone 1 KiwiSDR</div>

<div class="note hide" id="apnote"><b>Mode setup.</b> Pindai jaringan WiFi di bawah, pilih jaringan rumah Anda, isi password lalu <b>Sambungkan</b>. Koneksi diuji dulu; hasil dan penyebab bila gagal langsung tampil. Server Kiwi juga bisa ditambahkan sekarang.</div>

<div class="grid">

<section class="card" id="cCtrl">
 <h3><i></i>Kontrol Radio</h3>
 <div class="lcd" id="lcd" title="Scroll / panah atas-bawah untuk tuning">
  <div class="ch"><span id="chn">1</span> <span id="sn">-</span></div>
  <div class="freq"><span id="fq">-.---.--</span><small>MHz</small></div>
  <div class="srow"><div class="sbar"><div id="sb"></div></div><b id="sv">S0</b></div>
  <div class="sscale"><span style="left:0">S0</span><span style="left:15.8%">3</span><span style="left:26.3%">5</span><span style="left:36.8%">7</span><span style="left:47.4%">S9</span><span style="left:64.9%">+20</span><span style="left:82.5%">+40</span><span style="left:100%">+60</span></div>
  <div class="sep"></div>
  <div class="det"><span id="mt">-</span><span class="tag hide" id="ovl">OVL</span><span id="bnd"></span></div>
  <div class="det2" id="lh">&nbsp;</div>
  <div class="big2" id="dbm">&nbsp;</div>
  <div class="det2"><span class="mhz" id="mz">&nbsp;</span></div>
 </div>
 <div class="row tune">
  <button class="sq" onclick="d(-1)" aria-label="Turun">&minus;</button>
  <input type="text" inputmode="decimal" id="fi" placeholder="kHz" onkeydown="if(event.key=='Enter')go()">
  <button class="sq" onclick="d(1)" aria-label="Naik">+</button>
  <button class="pri" onclick="go()">Tala</button>
 </div>
 <div class="lbl">Mode</div><div class="seg" id="mm"></div>
 <div class="lbl">Step tuning</div><div class="chips" id="ss"></div>
 <div class="lbl">Volume <b id="vl">-</b></div>
 <input type="range" id="vol" min="0" max="100" oninput="vch()">
 <div class="lbl">Band (amatir + 11 m)</div><div class="chips" id="pp"></div>
</section>

<section class="card" id="cAud">
 <h3><i></i>Audio &amp; Buffer</h3>
 <div class="lbl" style="margin-top:0">Isi buffer <b id="bi">-</b></div>
 <div class="meter"><div id="bmv"></div><em id="btv"></em></div>
 <div class="stats">
  <div class="stat"><b id="sU">0</b><small>Audio putus</small></div>
  <div class="stat"><b id="sW">-</b><small>WiFi (dBm)</small></div>
  <div class="stat"><b id="sB">-</b><small>Target (ms)</small></div>
 </div>
 <div class="lbl">Buffer minimum (ms)</div><div class="chips" id="bb"></div>
 <div style="margin-top:10px">
  <div class="sw"><span>Buffer otomatis<small>Naik sendiri saat audio putus, turun perlahan ke minimum</small></span><button class="tg" id="ba" onclick="send({ba:cur.ba?0:1})" aria-label="Buffer otomatis"></button></div>
  <div class="sw"><span>Audio terkompresi ADPCM<small>Data 4&times; lebih kecil, cocok untuk Kiwi yang jauh / ping tinggi</small></span><button class="tg" id="ad" onclick="send({ad:cur.ad?0:1})" aria-label="ADPCM"></button></div>
 </div>
</section>

<section class="card" id="cDisp">
 <h3><i></i>Tampilan</h3>
 <div class="lbl" style="margin-top:0">Tema warna (web + layar)</div>
 <div class="seg" id="thSeg"><button type="button" id="th0" onclick="send({th:0})">Oranye</button><button type="button" id="th1" onclick="send({th:1})">Hijau</button></div>
 <div class="tftonly">
  <div class="lbl">Tampilan layar TFT</div>
  <div class="seg"><button type="button" id="pn0" onclick="send({pn:0})">Dengan waterfall</button><button type="button" id="pn1" onclick="send({pn:1})">Full (dial besar)</button></div>
  <div class="sw" style="margin-top:8px"><span>Waterfall<small id="wsx">Status: -</small></span><button class="tg" id="wfb" onclick="send({wf:cur.wf?0:1})" aria-label="Waterfall"></button></div>
  <div class="lbl">Kecepatan waterfall</div>
  <div class="seg"><button type="button" id="wsp1" onclick="send({wsp:1})">Lambat</button><button type="button" id="wsp2" onclick="send({wsp:2})">Sedang</button><button type="button" id="wsp3" onclick="send({wsp:3})">Cepat</button><button type="button" id="wsp4" onclick="send({wsp:4})">Maks</button></div>
  <div class="hint" style="margin-top:4px">Lebih cepat = lebih lancar tetapi data lebih besar. Jika audio sering putus, turunkan.</div>
  <div class="lbl">Lebar waterfall</div>
  <div class="seg" style="flex-wrap:wrap"><button type="button" id="wzm12" style="text-transform:none;flex:1 1 30%" onclick="send({wzm:12})">&plusmn;3,6 kHz</button><button type="button" id="wzm11" style="text-transform:none;flex:1 1 30%" onclick="send({wzm:11})">&plusmn;7 kHz</button><button type="button" id="wzm10" style="text-transform:none;flex:1 1 30%" onclick="send({wzm:10})">&plusmn;15 kHz</button><button type="button" id="wzm9" style="text-transform:none;flex:1 1 30%" onclick="send({wzm:9})">&plusmn;30 kHz</button><button type="button" id="wzm8" style="text-transform:none;flex:1 1 30%" onclick="send({wzm:8})">&plusmn;60 kHz</button><button type="button" id="wzm7" style="text-transform:none;flex:1 1 30%" onclick="send({wzm:7})">&plusmn;117 kHz</button></div>
  <div class="lbl">Kecerahan layar <b id="blv">-</b></div>
  <input type="range" id="bl" min="10" max="100" oninput="blch()">
  <details id="cald" style="margin-top:12px"><summary>Kalibrasi layar (jika terbalik / warna salah / terpotong)</summary>
   <div class="sw" style="margin-top:6px"><span>Putar 180&deg;<small>Balik arah tampilan horizontal</small></span><button class="tg" id="rtb" onclick="send({rt:cur.rt?0:1})" aria-label="Putar 180"></button></div>
   <div class="sw"><span>Tukar merah / biru<small>Nyalakan bila oranye tampak biru</small></span><button class="tg" id="swb" onclick="send({sw:cur.sw?0:1})" aria-label="Tukar warna"></button></div>
   <div class="lbl">Tipe panel (bila tepi terpotong / ada garis acak)</div>
   <div class="seg"><button type="button" id="tp0" onclick="send({tp:0})">A</button><button type="button" id="tp1" onclick="send({tp:1})">B</button><button type="button" id="tp2" onclick="send({tp:2})">C</button></div>
   <div class="hint" style="margin-top:6px">A = 128&times;160 (umum), B = 132&times;162 geser 2/1, C = 132&times;162 tanpa geser. Pilih yang tepinya pas.</div>
  </details>
 </div>
 <div class="sw"><span>Mute<small>Juga lewat tombol K0 (tahan)</small></span><button class="tg" id="mub" onclick="send({mu:cur.mu?0:1})" aria-label="Mute"></button></div>
</section>

<section class="card">
 <h3><i></i>Server KiwiSDR</h3>
 <div id="svl"></div>
 <details id="addd" style="margin-top:12px"><summary>Tambah / sambung server baru</summary>
 <form id="fsv" style="margin-top:12px" onsubmit="return addSv(event)">
  <div class="f2"><input type="text" name="host" placeholder="Host atau IP (mis. kiwi.contoh.com)" required autocapitalize="off" autocorrect="off" spellcheck="false">
  <input type="number" name="port" value="8073" min="1" max="65535"></div>
  <input type="password" name="pass" placeholder="Password (jika ada)" autocomplete="off">
  <input type="text" name="name" placeholder="Nama tampilan (opsional)" maxlength="23">
  <button class="pri" style="width:100%">Sambung &amp; Simpan</button>
  <div class="hint">Maksimal 10 server; jika penuh, server terakhir diganti. Alamat lengkap seperti <code>http://host:8073/</code> juga bisa ditempel. Cari server di <a href="http://rx.linkfanel.net/" target="_blank" rel="noopener">peta KiwiSDR</a> atau <a href="https://kiwisdr.com/public/" target="_blank" rel="noopener">daftar publik</a>.</div>
 </form></details>
</section>

<section class="card" id="cWifi">
 <h3><i></i>Jaringan WiFi</h3>
 <div class="alert hide" id="wfAlert"></div>
 <div class="wst" id="wst"><span class="dot" id="wdot"></span><div><b id="wtitle">Memuat...</b><small id="wsub"></small></div><span class="wbars" id="wbars"></span></div>
 <div class="kv" id="wkv" style="margin-top:12px"></div>
 <div class="lbl">Jaringan di sekitar <button type="button" class="mini" id="scanBtn" onclick="scan()">Pindai</button></div>
 <div class="hint hide" id="scanWarn">Saat memindai, audio bisa putus 1&ndash;3 detik.</div>
 <div id="wlist"><div class="empty">Tekan <b>Pindai</b> untuk mencari jaringan WiFi.</div></div>
 <form id="fwf" style="margin-top:12px" onsubmit="return saveWifi(event)">
  <input type="text" name="ssid" id="ssid" placeholder="Nama jaringan (SSID) / jaringan tersembunyi" required maxlength="32" autocapitalize="off" autocorrect="off" spellcheck="false">
  <div class="row"><input type="password" name="wpass" id="wpass" placeholder="Password WiFi" autocomplete="off" maxlength="63">
  <button type="button" class="sq eye" onclick="var p=$('wpass');p.type=p.type=='password'?'text':'password'" aria-label="Lihat password">&#128065;</button></div>
  <button class="pri" style="width:100%" id="wbtn">Sambungkan</button>
  <div class="hint" id="whint"></div>
 </form>
 <div class="prog hide" id="wprog"><div class="spin"></div><div><b id="wpt"></b><small id="wps"></small></div></div>
 <div class="lbl">Sistem</div>
 <div class="kv" id="sysi"></div>
 <div class="row" style="margin-top:14px"><button class="dng" onclick="reboot()" style="flex:1">Restart radio</button></div>
</section>

<section class="card span2" id="cDbg">
 <h3><i></i>Diagnostik</h3>
 <details id="dd"><summary>Penyebab audio putus: jaringan, ESP32, atau buffer</summary>
  <pre id="dg">...</pre><button onclick="send({dr:1}).then(dg)">Reset penghitung</button>
 </details>
</section>

</div>

<footer>
 <div><b id="ftn">Green ESP32SDR</b> <span id="ftv"></span></div>
 <div>Sumber: <b id="fts">ESPica32</b> &middot; Edited by <b id="fte">Haikal YG3FSL</b></div>
</footer>
</div>
<div class="okbar"><span>&#9650;&#9660; Tala</span><span>Scroll = Tuning</span><span>&#9166; Set</span></div>
<div id="toast"></div>

<script>
var I={ap:0,modes:[],steps:[],bands:[],sv:[]},cur={f:0,m:0,s:1,v:0,ok:0,d:-127},busy=0,vt=0,dgt=0,fails=0;
function $(i){return document.getElementById(i)}
function esc(s){return String(s).replace(/[&<>"']/g,function(c){return{'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]})}
function toast(m,err){var t=$('toast');t.textContent=m;t.className='show'+(err?' err':'');clearTimeout(t._t);t._t=setTimeout(function(){t.className=''},3200)}
function post(url,o){return fetch(url,{method:'POST',body:new URLSearchParams(o)}).then(function(r){return r.json()})}
function act(url,o){return post(url,o).then(function(r){toast(r.msg,!r.ok);return r}).catch(function(){toast('Gagal menghubungi radio',1)})}
function fd(f){var o={};new FormData(f).forEach(function(v,k){o[k]=v});return o}
function fmtStep(v){return v>=1000?(v/1000)+' kHz':v+' Hz'}
function chips(id,arr,fn){$(id).innerHTML=arr.map(function(x,i){return '<button type="button" id="'+id+i+'" onclick="'+fn+'('+i+')">'+esc(x)+'</button>'}).join('')}

function loadInfo(){
 return fetch('/api/info').then(function(r){return r.json()}).then(function(j){
  I=j;
  setTheme(j.th);document.querySelectorAll('.tftonly').forEach(function(e){e.classList.toggle('hide',!j.tft)});$('cDisp').classList.toggle('hide',!!j.ap);
  document.title=j.fw;$('fwn').textContent=j.fw;$('ftn').textContent=j.fw;$('ftv').textContent='v'+j.ver;
  $('fts').textContent=j.src;$('fte').textContent=j.ed;
  ['cCtrl','cAud','cDbg'].forEach(function(c){$(c).classList.toggle('hide',!!j.ap)});
  $('apnote').classList.toggle('hide',!j.ap);
  if(j.ap){$('dot').className='dot warn';$('pt').textContent='SETUP';$('hm').textContent='AP';$('zone').textContent='Mode setup WiFi'}
  if(!$('ssid').value)$('ssid').value=j.ssid;
  $('sysi').innerHTML='<span>Firmware</span><b>'+esc(j.fw+' v'+j.ver)+'</b>'+(j.ip?'<span>Alamat IP</span><b>'+esc(j.ip)+'</b><span>mDNS</span><b>'+esc(j.mdns)+'.local</b>':'')+'<span>Sumber</span><b>'+esc(j.src)+'</b><span>Editor</span><b>'+esc(j.ed)+'</b>';
  if(!$('mm').children.length){
   chips('mm',j.modes,'msel');chips('ss',j.steps.map(fmtStep),'ssel');
   chips('pp',j.bands.map(function(b){return b[0]}),'band');
   chips('bb',[100,200,300,400,500,600,800,1000,1500,2000],'bsel');
   $('mm').className='seg';
  }
  if(!j.sv.length&&!$('addd').open)$('addd').open=true;
  renderSv();
 }).catch(function(){setTimeout(loadInfo,2000)});
}
function renderSv(){
 var h='';
 if(!I.sv.length)h='<div class="empty">Belum ada server. Tambahkan server KiwiSDR di bawah.</div>';
 I.sv.forEach(function(s,i){
  var a=(i==I.idx);
  h+='<div class="sv'+(a?' act':'')+'"><div class="av">'+esc((s.n||'?').charAt(0).toUpperCase())+'</div>'+
   '<div class="n"><b>'+esc(s.n)+(a?'<span class="badge">Aktif</span>':'')+'</b><small>'+(s.k?'&#128274; ':'')+esc(s.h)+':'+s.p+'</small></div>'+
   (a?'':'<button type="button" onclick="useSv('+i+')">Pakai</button>')+
   '<button type="button" class="dng" onclick="delSv('+i+')" aria-label="Hapus">&#10005;</button></div>';
 });
 $('svl').innerHTML=h;
}
function useSv(i){act('/api/use',{i:i}).then(loadInfo)}
function delSv(i){if(confirm('Hapus server "'+I.sv[i].n+'"?'))act('/api/del',{i:i}).then(loadInfo)}
function addSv(e){e.preventDefault();var f=e.target,o=fd(f);
 act('/api/connect',o).then(function(r){if(r&&r.ok){f.reset();f.port.value=8073;$('addd').open=false;loadInfo()}});return false}
// ---------- WiFi ----------
var W={},scanT=0,stT=0,selS='';
function bars(r){var n=r>-55?4:r>-65?3:r>-75?2:r>-85?1:0,h='';for(var i=0;i<4;i++)h+='<i class="'+(i<n?'on':'')+'" style="height:'+(4+i*4)+'px"></i>';return h}
function qual(r){return r>-55?'sangat baik':r>-65?'baik':r>-75?'cukup':r>-85?'lemah':'sangat lemah'}
function wifiStatus(){return fetch('/api/wifi/status').then(function(r){return r.json()}).then(function(j){W=j;renderW();return j}).catch(function(){})}
function renderW(){
 var j=W,al=$('wfAlert');
 if(j.ap){
  $('wdot').className='dot warn';$('wtitle').textContent='Mode setup (belum tersambung)';
  $('wsub').textContent='Pilih jaringan di bawah, lalu Sambungkan';$('wbars').innerHTML='';
  $('wkv').innerHTML=j.ssid?'<span>WiFi tersimpan</span><b>'+esc(j.ssid)+'</b>':'';
  if(j.bootFail){al.className='alert';al.innerHTML='Gagal tersambung ke <b>'+esc(j.ssid)+'</b>: <b>'+esc(j.bootFail)+'</b>'+hintFor(j.bootFail)}else al.className='alert hide';
  $('whint').textContent='Koneksi diuji dulu tanpa restart. Bila berhasil, disimpan otomatis lalu radio restart.';
  testUi(j);
 }else{
  $('wdot').className='dot '+(j.con?'ok':'bad');
  $('wtitle').textContent=j.con?'Terhubung ke '+j.ssid:'Terputus dari '+j.ssid;
  $('wsub').textContent=j.con?('Sinyal '+qual(j.rssi)+' ('+j.rssi+' dBm)'):(j.last?'Penyebab: '+j.last:'Mencoba menyambung ulang...');
  $('wbars').innerHTML=j.con?bars(j.rssi):'';
  $('wkv').innerHTML=j.con?'<span>Alamat IP</span><b>'+esc(j.ip)+'</b><span>Gateway</span><b>'+esc(j.gw)+'</b><span>Channel</span><b>'+j.ch+'</b><span>MAC</span><b>'+esc(j.mac)+'</b><span>Putus sejak boot</span><b>'+j.disc+(j.disc&&j.last?' (terakhir: '+esc(j.last)+')':'')+'</b>':'';
  al.className='alert hide';
  $('whint').textContent='Radio akan restart lalu mencoba jaringan baru. Bila gagal, radio membuka mode setup "ESP32SDR-Setup" dan menampilkan penyebabnya.';
  $('scanWarn').classList.remove('hide');
 }
}
function hintFor(t){
 var m={'Password salah':'Periksa huruf besar/kecil password.','SSID tidak ditemukan':'Pastikan router menyala, jaraknya dekat, dan memakai 2,4 GHz (ESP32 tidak mendukung 5 GHz).','Sinyal hilang / lemah':'Dekatkan radio ke router.','Gagal dapat IP (DHCP)':'Router tidak memberi alamat IP; coba restart router atau cek batas jumlah perangkat.','Router penuh':'Terlalu banyak perangkat tersambung ke router.'};
 return m[t]?'<br><small>'+m[t]+'</small>':''}
function testUi(j){
 var p=$('wprog');
 if(!j.test){p.className='prog hide';return}
 p.classList.remove('hide');
 if(j.test==1){p.className='prog';$('wpt').textContent='Mencoba '+j.tssid+'... '+j.tsec+' dtk';$('wps').textContent='Jika halaman terputus, sambungkan ulang HP ke ESP32SDR-Setup.';$('wbtn').disabled=true}
 else if(j.test==2){p.className='prog ok';$('wpt').textContent='Berhasil! IP radio: '+j.tip;$('wps').innerHTML='Disimpan. Radio restart'+(j.rs?' dalam '+j.rs+' dtk':'')+'. Sambungkan HP ke <b>'+esc(j.tssid)+'</b> lalu buka <b>http://'+esc(j.tip)+'</b> atau <b>http://'+esc(I.mdns)+'.local</b>';$('wbtn').disabled=true}
 else if(j.test==3){p.className='prog bad';$('wpt').textContent='Gagal: '+j.tfail;$('wps').innerHTML=hintFor(j.tfail).replace('<br>','')||'Periksa nama & password lalu coba lagi.';$('wbtn').disabled=false}
}
function pollTest(){clearInterval(stT);stT=setInterval(function(){wifiStatus().then(function(j){if(j&&j.test!=1)clearInterval(stT)})},1000)}
function scan(){
 var b=$('scanBtn');b.disabled=true;b.textContent='Memindai...';
 $('wlist').innerHTML='<div class="prog"><div class="spin"></div><div><b>Mencari jaringan...</b><small>Biasanya 2&ndash;4 detik</small></div></div>';
 fetch('/api/wifi/scan?start=1').then(function(){clearInterval(scanT);var n=0;scanT=setInterval(function(){
  fetch('/api/wifi/scan').then(function(r){return r.json()}).then(function(j){if(j.busy&&++n<20)return;clearInterval(scanT);showList(j.list||[])}).catch(function(){if(++n>=20){clearInterval(scanT);showList([])}})
 },800)}).catch(function(){showList([])});
}
function showList(l){
 var b=$('scanBtn');b.disabled=false;b.textContent='Pindai ulang';
 if(!l.length){$('wlist').innerHTML='<div class="empty">Tidak ada jaringan ditemukan. Coba pindai ulang.</div>';return}
 $('wlist').innerHTML=l.map(function(n,i){var cur=(!W.ap&&W.con&&n.s==W.ssid);
  return '<div class="wn'+(n.s==selS?' sel':'')+'" data-s="'+esc(n.s)+'" onclick="pick(this)"><span class="wbars">'+bars(n.r)+'</span><div class="n"><b>'+esc(n.s)+'</b><small>'+(n.e?'&#128274; ':'Terbuka &middot; ')+'ch '+n.c+' &middot; '+n.r+' dBm &middot; '+qual(n.r)+'</small></div>'+(cur?'<span class="cur">Terhubung</span>':'')+'</div>'}).join('');
}
function pick(el){selS=el.getAttribute('data-s');document.querySelectorAll('.wn').forEach(function(x){x.classList.toggle('sel',x===el)});$('ssid').value=selS;$('wpass').value='';$('wpass').focus()}
function saveWifi(e){e.preventDefault();var o=fd(e.target);
 if(!I.ap&&!confirm('Sambungkan ke "'+o.ssid+'"? Radio akan restart.'))return false;
 act('/api/wifi/connect',o).then(function(r){if(!r||!r.ok)return;
  if(I.ap){W.test=1;W.tssid=o.ssid;W.tsec=0;testUi(W);pollTest()}
  else setTimeout(function(){location.reload()},12000)});return false}
function reboot(){if(confirm('Restart radio sekarang?'))act('/api/restart',{}).then(function(){setTimeout(function(){location.reload()},9000)})}

function smeter(dbm){
 if(dbm<=-73){var s=Math.max(0,Math.floor((dbm+127)/6));return 'S'+s}
 return 'S9+'+Math.round(dbm+73);
}
function fmtF(hz){var m=Math.floor(hz/1e6),k=Math.floor(hz%1e6/1000),t=Math.floor(hz%1000/10);return m+'.'+('00'+k).slice(-3)+'.'+('0'+t).slice(-2)}
function show(s){
 if(!s||!I.modes.length)return;
 cur=s;fails=0;
 var f=s.f/1000;
 $('fq').textContent=fmtF(s.f);
 $('mz').textContent=f.toFixed(2)+' kHz';
 $('zone').textContent='Zone '+(s.idx+1)+' KiwiSDR';$('chn').textContent=(s.idx+1);
 $('hm').textContent=I.modes[s.m]||'KIWI';
 $('hbars').innerHTML=s.w?bars(s.rs):'';$('hrs').textContent=s.w?s.rs+'dBm':'--';
 $('lh').textContent='STEP '+fmtStep(I.steps[s.s]||0)+'  VOL '+s.v+'%  BUF '+s.bm+'ms';
 $('dbm').textContent=s.ok?(smeter(s.d)+'  '+s.d+' dBm'):'Belum terhubung';
 $('mt').textContent=I.modes[s.m]||'-';
 $('ovl').classList.toggle('hide',!s.ovl);
 $('sn').textContent=s.ok?s.n:(s.st||(I.sv.length?'Menyambung '+s.n+'...':'Belum ada server'));
 var fr=s.ok?Math.min(1,Math.max(0,(s.d+127)/114)):0;
 $('sb').style.width=(fr*100)+'%';$('sb').style.setProperty('--bw',(fr>0?100/fr:100)+'%');
 $('sv').textContent=s.ok?smeter(s.d):'S0';
 if(document.activeElement!==$('fi'))$('fi').value=f.toFixed(2);
 if(!busy)$('vol').value=s.v;
 volUi();
 I.modes.forEach(function(_,i){$('mm'+i).className=(i==s.m)?'on':''});
 I.steps.forEach(function(_,i){$('ss'+i).className=(i==s.s)?'on':''});
 var bi=-1;I.bands.forEach(function(b,i){if(s.f>=b[1]*1000)bi=i});
 $('bnd').textContent=bi>=0?'BAND '+I.bands[bi][0]:'';
 I.bands.forEach(function(_,i){$('pp'+i).className=(i==bi)?'on':''});
 [100,200,300,400,500,600,800,1000,1500,2000].forEach(function(v,i){$('bb'+i).className=(v==s.bf)?'on':''});
 $('ba').className='tg'+(s.ba?' on':'');
 if(s.th!=null){setTheme(s.th);$('th0').className=s.th==0?'on':'';$('th1').className=s.th==1?'on':'';
  for(var i=0;i<2;i++)$('pn'+i).className=s.pn==i?'on':'';
  for(var q=1;q<=4;q++)$('wsp'+q).className=s.wsp==q?'on':'';for(var z=7;z<=12;z++)$('wzm'+z).className=s.wzm==z?'on':'';
  $('rtb').className='tg'+(s.rt?' on':'');$('swb').className='tg'+(s.sw?' on':'');for(var k=0;k<3;k++)$('tp'+k).className=s.tp==k?'on':'';
  $('wfb').className='tg'+(s.wf?' on':'');$('wsx').textContent='Status: '+(s.pn!=0&&s.wf?'aktif bila tampilan Dengan waterfall dipilih':WFS[s.ws]||'-');
  if(!blBusy){$('bl').value=s.bl;$('blv').textContent=s.bl+'%';$('bl').style.setProperty('--p',((s.bl-10)/0.9)+'%')}
  $('mub').className='tg'+(s.mu?' on':'');}$('ad').className='tg'+(s.ad?' on':'');
 $('bi').textContent=s.bm+' / '+s.bt+' ms';
 $('bmv').style.width=Math.min(100,s.bm/20)+'%';$('btv').style.left=Math.min(100,s.bt/20)+'%';
 $('bmv').style.background=s.bm<s.bt*0.5?'var(--warn)':'var(--ok)';
 $('sU').textContent=s.u;$('sW').textContent=s.w?s.rs:'-';$('sB').textContent=s.bt;
 $('dot').className='dot '+(s.ok?'ok':(s.w?'warn':'bad'));
 $('pt').textContent=s.ok?'RX':(s.w?'IDLE':'NO WIFI');
 if(s.idx!=I.idx&&I.sv.length){I.idx=s.idx;renderSv()}
}
function offline(){if(++fails>=3){$('dot').className='dot bad';$('pt').textContent='OFFLINE'}}
function send(o){return post('/api/set',o).then(show).catch(offline)}
function d(k){send({df:k*(I.steps[cur.s]||1000)})}
function go(){var v=parseFloat($('fi').value.replace(',','.'));if(v>0)send({f:Math.round(v*1000)});else toast('Frekuensi tidak valid',1);$('fi').blur()}
function ssel(i){send({s:i})}
function msel(i){send({m:i})}
function bsel(i){send({bf:[100,200,300,400,500,600,800,1000,1500,2000][i]})}
function band(i){var b=I.bands[i];send({f:b[1]*1000,m:b[2]});toast('Band '+b[0])}
var blt=0,blBusy=0;
function blch(){blBusy=1;var v=$('bl').value;$('blv').textContent=v+'%';$('bl').style.setProperty('--p',((v-10)/0.9)+'%');clearTimeout(blt);blt=setTimeout(function(){send({bl:v}).then(function(){blBusy=0})},120)}
function setTheme(t){document.documentElement.setAttribute('data-theme',t==1?'green':'orange');var m=document.querySelector('meta[name=theme-color]');if(m)m.content='#000000'}
var WFS=['Mati','Menyambung...','Aktif','Tidak tersedia di Kiwi ini','Dijeda (audio sering putus)'];
function volUi(){var v=$('vol').value;$('vl').textContent=v+'%';$('vol').style.setProperty('--p',v+'%')}
function vch(){busy=1;volUi();clearTimeout(vt);vt=setTimeout(function(){send({v:$('vol').value}).then(function(){busy=0})},90)}

// tuning dengan scroll mouse dan tombol panah
var wt=0,wacc=0;
$('lcd').addEventListener('wheel',function(e){e.preventDefault();wacc+=(e.deltaY<0?1:-1);clearTimeout(wt);wt=setTimeout(function(){if(wacc)d(wacc);wacc=0},60)},{passive:false});
document.addEventListener('keydown',function(e){
 if(I.ap||/INPUT|TEXTAREA|SELECT/.test(document.activeElement.tagName))return;
 if(e.key=='ArrowUp'||e.key=='ArrowRight'){e.preventDefault();d(1)}
 else if(e.key=='ArrowDown'||e.key=='ArrowLeft'){e.preventDefault();d(-1)}
});

function dg(){return fetch('/api/debug').then(function(r){return r.text()}).then(function(t){$('dg').textContent=t}).catch(function(){})}
$('dd').addEventListener('toggle',function(){clearInterval(dgt);if(this.open){dg();dgt=setInterval(dg,2000)}});
function poll(){if(I.ap||document.hidden)return;fetch('/api/state').then(function(r){return r.json()}).then(show).catch(offline)}
loadInfo().then(function(){poll();setInterval(poll,1000);wifiStatus().then(function(j){if(j&&j.test==1)pollTest()});setInterval(function(){if(!document.hidden&&!I.ap)wifiStatus()},5000)});
</script>
</body></html>)SDR";
