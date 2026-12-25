// AUTO-GENERATED FILE – edit web/index.html or lang/*.json instead, then run tools/embed.py
#pragma once
#include <Arduino.h>
static const char INDEX_HTML[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover, user-scalable=no">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<meta name="apple-mobile-web-app-title" content="BeamPad">
<meta name="theme-color" content="#111318">
<link rel="apple-touch-icon" href="/icon.png">
<title>BeamPad</title>
<style>
:root{--bg:#111318;--card:#1b1e26;--card2:#252935;--fg:#eef0f5;--mut:#8b91a3;--acc:#7c5cff;--ok:#2ecc71;--bad:#ff4d5e;--r:14px}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
html,body{margin:0;background:var(--bg);color:var(--fg);font:16px/1.35 -apple-system,BlinkMacSystemFont,"Segoe UI",Roboto,sans-serif;overscroll-behavior:none}
body{padding:env(safe-area-inset-top) 0 calc(72px + env(safe-area-inset-bottom))}
header{position:sticky;top:0;z-index:5;background:rgba(17,19,24,.92);backdrop-filter:blur(10px);display:flex;align-items:center;gap:8px;padding:10px 14px}
header h1{font-size:19px;margin:0;flex:1;display:flex;align-items:center;gap:8px}
.dot{width:10px;height:10px;border-radius:50%;background:var(--bad);display:inline-block}
.dot.on{background:var(--ok)}
main{padding:4px 14px 20px;max-width:640px;margin:0 auto}
section{display:none}section.act{display:block}
nav{position:fixed;bottom:0;left:0;right:0;display:flex;background:#0c0e12;border-top:1px solid #222;padding-bottom:env(safe-area-inset-bottom);z-index:6}
nav button{flex:1;background:none;border:0;color:var(--mut);padding:9px 0 8px;font-size:12px;display:flex;flex-direction:column;align-items:center;gap:2px}
nav button b{font-size:21px;font-weight:400}
nav button{min-width:0;font-size:11px;letter-spacing:-.01em}
@media(max-width:350px){nav button{font-size:10px}.pad{font-size:13px!important}}
nav button.act{color:var(--fg)}
.card{background:var(--card);border-radius:var(--r);padding:14px;margin:12px 0}
.card h2{font-size:15px;margin:0 0 10px;color:var(--mut);font-weight:600;text-transform:uppercase;letter-spacing:.04em}
button.b{background:var(--card2);color:var(--fg);border:0;border-radius:10px;padding:11px 14px;font-size:15px;font-weight:600}
button.b.p{background:var(--acc)}button.b.d{background:#3a1d22;color:#ff8a95}button.b.s{padding:7px 10px;font-size:14px}
button.b:active{filter:brightness(1.3)}
.row{display:flex;gap:8px;align-items:center;flex-wrap:wrap}
.grow{flex:1}
.banner{background:#3b2f00;color:#ffd54a;border-radius:10px;padding:10px 12px;margin:10px 0;display:none}
.banner.on{display:block}
.hlr{margin-top:8px}
.hlr .on{background:#ffd54a;color:#000}
#bo.on{background:var(--bad)}
/* XY pad */
#xy{position:relative;width:100%;aspect-ratio:1/1;max-height:60vh;background:radial-gradient(circle at center,#2a2f3d 0,#171a21 70%);border-radius:var(--r);touch-action:none;overflow:hidden}
#xy:before,#xy:after{content:"";position:absolute;background:#ffffff14}
#xy:before{left:50%;top:0;bottom:0;width:1px}#xy:after{top:50%;left:0;right:0;height:1px}
#xyz{position:absolute;border:2px dashed #ffd54a88;border-radius:6px;pointer-events:none}
#xyd{position:absolute;width:34px;height:34px;margin:-17px 0 0 -17px;border-radius:50%;background:var(--acc);box-shadow:0 0 0 6px #7c5cff44,0 0 24px #7c5cffaa;pointer-events:none}
#xyl{position:absolute;left:10px;bottom:8px;color:var(--mut);font-size:13px;pointer-events:none}
/* sliders */
.sl{display:grid;grid-template-columns:1fr 46px;gap:2px 10px;align-items:center;margin:10px 0}
.sl label{font-size:14px;color:var(--mut)}.sl label i{font-style:normal;opacity:.6;font-size:12px}
.sl output{grid-row:span 2;text-align:right;font-variant-numeric:tabular-nums;font-weight:600}
input[type=range]{-webkit-appearance:none;appearance:none;width:100%;height:34px;background:transparent;margin:0}
input[type=range]::-webkit-slider-runnable-track{height:8px;border-radius:4px;background:var(--card2)}
input[type=range]::-webkit-slider-thumb{-webkit-appearance:none;width:28px;height:28px;border-radius:50%;background:#fff;margin-top:-10px;box-shadow:0 1px 4px #0008}
input[type=range].big::-webkit-slider-runnable-track{height:14px;border-radius:7px;background:linear-gradient(90deg,#222,#fff)}
input[type=range].big::-webkit-slider-thumb{width:36px;height:36px;margin-top:-11px}
.colors{display:grid;grid-template-columns:repeat(4,1fr);gap:8px}
.colors button{height:48px;border-radius:12px;border:2px solid #ffffff22;font-size:12px;color:#000;font-weight:700}
.colors button.laser{grid-column:1/-1;background:#0d2a17;color:#5dff8f;border-color:#1f8a45;font-size:14px}
.colors button.laser.on{background:#19e35e;color:#000;border-color:#c9ffdb;box-shadow:0 0 16px #19e35e99}
/* effects */
.fxb{display:grid;grid-template-columns:repeat(4,1fr);gap:8px}
.fxb.c2{grid-template-columns:repeat(2,1fr)}
.fxb.c3{grid-template-columns:repeat(3,1fr)}
.fxb button{background:var(--card2);color:var(--fg);border:2px solid transparent;border-radius:12px;padding:8px 2px;font-size:12px;font-weight:600;min-width:0}
.fxb button svg,.fxb button i{display:block;width:44px;height:30px;margin:0 auto 5px;pointer-events:none}
.fxb svg{fill:none;stroke:currentColor;stroke-width:2.5;stroke-linecap:round;stroke-linejoin:round}
.fxb i{border-radius:8px}
.fxb button.on{border-color:var(--acc);background:#7c5cff33}
.sub{display:flex;justify-content:space-between;font-size:13px;color:var(--mut);margin:14px 0 6px}
#tap{flex:1;min-height:76px;border:0;border-radius:14px;background:var(--acc);color:#fff;font:inherit;font-weight:700;touch-action:manipulation;user-select:none;-webkit-user-select:none}
#tap b{display:block;font-size:26px;font-variant-numeric:tabular-nums;pointer-events:none}
#tap:active{filter:brightness(1.3)}
.pm{width:52px;height:76px;font-size:24px!important;padding:0!important}
.info{background:#7c5cff22;color:#c9bdff}
/* lists */
.grid{display:grid;grid-template-columns:repeat(2,1fr);gap:10px}
.tile{background:var(--card2);border-radius:12px;padding:14px 12px;min-height:66px;display:flex;align-items:center;gap:8px;position:relative}
.tile .n{flex:1;font-weight:600;word-break:break-word}
.tile .sw{width:14px;height:14px;border-radius:50%;flex:none}
.tile.on{outline:2px solid var(--acc)}
.more{background:none;border:0;color:var(--mut);font-size:22px;padding:0 4px}
.li{display:flex;align-items:center;gap:8px;padding:10px 0;border-bottom:1px solid #ffffff10}
.li:last-child{border:0}
input[type=text],input[type=number],input[type=password],select{background:var(--card2);color:var(--fg);border:1px solid #ffffff14;border-radius:9px;padding:9px 10px;font-size:16px;width:100%}
input[type=checkbox]{width:22px;height:22px;accent-color:var(--acc)}
.f{margin:10px 0}.f>span{display:block;font-size:13px;color:var(--mut);margin-bottom:4px}
.steps .st{display:grid;grid-template-columns:1fr 62px 62px;gap:6px;background:var(--card2);border-radius:10px;padding:8px;margin:8px 0}
.steps .st .ctl{grid-column:1/-1;display:flex;gap:6px;justify-content:flex-end}
.steps small{color:var(--mut);font-size:11px}
.chs .chr{display:grid;grid-template-columns:28px 1fr 96px;gap:6px;align-items:center;margin:6px 0}
.chs .chr2{display:flex;gap:8px;align-items:center;grid-column:2/-1;font-size:13px;color:var(--mut)}
.chs .chr2 input[type=number]{width:70px}
.mut{color:var(--mut);font-size:13px}
.seg{display:flex;background:var(--card2);border-radius:10px;padding:3px}
.seg button{flex:1;background:none;border:0;color:var(--mut);padding:7px 0;border-radius:8px;font-size:14px}
.seg button.act{background:var(--acc);color:#fff}
.toast{position:fixed;left:50%;bottom:90px;transform:translateX(-50%);background:#000d;color:#fff;padding:10px 16px;border-radius:20px;font-size:14px;opacity:0;transition:opacity .25s;pointer-events:none;z-index:9}
.toast.on{opacity:1}
.chips{display:flex;gap:8px;overflow-x:auto;padding:4px 0 2px;-webkit-overflow-scrolling:touch}
.chips button{flex:none;background:var(--card2);color:var(--fg);border:2px solid transparent;border-radius:20px;padding:8px 14px;font-size:14px;font-weight:600}
.chips button.on{border-color:var(--acc);background:#7c5cff33}
.chips button:disabled{opacity:.35}
.chips button i{display:inline-block;width:14px;height:14px;border-radius:50%;margin-right:7px;vertical-align:-2px;box-shadow:0 0 0 1px #ffffff44}
.chips button *{pointer-events:none}
.chips button.g{border-radius:10px}
.grads{display:grid;grid-template-columns:repeat(5,1fr);gap:8px}
.grads button{height:40px;border-radius:10px;border:2px solid #ffffff22}
input[type=color]{flex:1;height:40px;min-width:0;padding:3px;background:var(--card2);border:1px solid #ffffff14;border-radius:10px}
.fxc{border:1px solid #ffffff14;border-radius:12px;padding:10px;margin:10px 0}
.sheet{position:fixed;inset:0;z-index:8;background:#000a;display:none;align-items:flex-end;justify-content:center}
.sheet.on{display:flex}
.sheet>div{background:var(--card);border-radius:18px 18px 0 0;width:100%;max-width:640px;max-height:85vh;overflow-y:auto;overscroll-behavior:contain;padding:16px 14px calc(16px + env(safe-area-inset-bottom))}
.sheet h2{font-size:18px;margin:0}
.sheet h3{font-size:13px;margin:16px 0 0;color:var(--mut);font-weight:600;text-transform:uppercase;letter-spacing:.04em}
.ty{flex:1;min-width:0;background:none;border:0;color:var(--fg);text-align:left;font:inherit;padding:4px 0}
.ty b,.ty span{display:block;pointer-events:none}
/* pads */
.pads{display:grid;grid-template-columns:repeat(3,1fr);gap:10px;margin:12px 0}
.pad{position:relative;height:104px;min-width:0;border:2px solid var(--c);border-radius:16px;background:var(--c);color:#fff;font:inherit;font-size:15px;font-weight:700;padding:8px 6px;overflow:hidden;touch-action:manipulation;user-select:none;-webkit-user-select:none;-webkit-touch-callout:none}
.pad:before{content:"";position:absolute;inset:0;background:#111318b8}
.pad *{position:relative;pointer-events:none}
.pad span{display:-webkit-box;-webkit-box-orient:vertical;-webkit-line-clamp:3;overflow:hidden;overflow-wrap:anywhere}
.pad small{position:absolute;left:0;right:0;bottom:6px;font-size:11px;font-weight:600;opacity:.75}
.pad.hold{touch-action:none;border-style:dashed}
.pad.lit,.pad.down{color:var(--t);box-shadow:0 0 20px var(--c)}
.pad.lit:before,.pad.down:before{display:none}
.pad.gone{opacity:.4}
.lim{display:grid;grid-template-columns:1fr 72px 10px 72px;gap:6px;align-items:center;margin-top:8px}
.fd{margin:0 0 12px}.fd output{font-weight:600;font-variant-numeric:tabular-nums;min-width:44px;text-align:right}.fd b{min-width:0;overflow-wrap:anywhere}.fd input{touch-action:pan-y}
.pads.edit .pad{touch-action:manipulation;border-style:dotted}
.sws{display:grid;grid-template-columns:repeat(6,1fr);gap:8px}
.sws button{height:40px;border-radius:10px;border:3px solid transparent}
.sws button.on{border-color:var(--card);outline:2px solid #fff}
.seg button{min-width:0}
/* ESP32 status */
.sts{display:grid;grid-template-columns:repeat(3,1fr);gap:8px;margin-bottom:6px}
.sts div{background:var(--card2);border-radius:12px;padding:10px 6px;text-align:center;min-width:0}
.sts b{display:block;font-size:20px;font-variant-numeric:tabular-nums;white-space:nowrap}
.sts span{font-size:12px;color:var(--mut)}
.sts .ok b{color:var(--ok)}.sts .warm b{color:#ffd54a}.sts .hot b{color:var(--bad)}
.stl{display:flex;gap:12px;justify-content:space-between;padding:7px 0;border-bottom:1px solid #ffffff10;font-size:14px}
.stl span{color:var(--mut);flex:none}.stl b{font-weight:600;text-align:right;overflow-wrap:anywhere;min-width:0}
#stBox.old{opacity:.45}
.warn{color:#ffb84d;font-size:13px}
input:disabled{opacity:.4}
.lost{color:#ffd54a;font-size:13px;margin-top:4px}.lostb{background:#3b2f00;color:#ffd54a;border-radius:10px;padding:10px 12px;margin:10px 0;display:flex;gap:10px;align-items:center;justify-content:space-between}
.steps .st.bad{outline:2px solid #ffd54a}
button.b.go{background:#1f9d4d;color:#fff}
.sf{display:flex;justify-content:space-between;font-size:12px;color:var(--mut);margin-top:4px}
.cue{display:none;gap:8px;margin:10px 0}.cue.on{display:flex}
.cue button{border:0;border-radius:14px;min-height:76px;color:#fff;font:inherit;font-weight:700;background:var(--card2);touch-action:manipulation;user-select:none;-webkit-user-select:none}
.cue button:disabled{opacity:.4}
#cueBk{flex:none;width:92px}#cueGo{flex:1;min-width:0;padding:6px 10px}#cueGo.wait{background:#1f9d4d}
#cueGo b,#cueGo span{display:block;pointer-events:none}#cueGo b{font-size:26px}#cueGo span{font-size:13px;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.playing{background:linear-gradient(90deg,#7c5cff33,#7c5cff11)}
</style>
</head>
<body>
<header>
  <h1><span class="dot" id="dot"></span>BeamPad</h1>
  <button class="b s" id="stopB" style="display:none" data-i18n="stop">■ Stop</button>
  <button class="b s" id="bo" data-i18n="blackout" data-i18n-title="blackoutTip">Blackout</button>
</header>
<main>
  <div class="banner" id="artB"></div>
  <div class="banner" id="playB"></div>
  <div class="cue" id="cueB"><button id="cueBk" data-i18n="cueBack"></button><button id="cueGo"><b>GO</b><span id="cueNx"></span></button></div>
  <div class="banner info" id="fxB"></div>
  <div class="banner" id="hlM"><div class="row" style="flex-wrap:nowrap"><span class="grow" id="hlT"></span><button class="b s" id="hlOff" data-i18n="hlOff"></button></div></div>

  <!-- LIVE -->
  <section id="t-live" class="act">
    <div class="chips" id="fxChips"></div>
    <div class="row hlr"><button class="b s" id="hlPrev" aria-label="◀">◀</button><button class="b s grow" id="hlB" data-i18n="hlight" data-i18n-title="hlTip"></button><button class="b s grow" id="hlL" data-i18n="locate" data-i18n-title="locTip"></button><button class="b s" id="hlNext" aria-label="▶">▶</button></div>
    <div class="card" id="xyCard">
      <div id="xy"><div id="xyz"></div><div id="xyd"></div><div id="xyl"></div></div>
      <div class="row" style="margin-top:10px">
        <button class="b s" id="center" data-i18n="center"></button>
        <span class="grow"></span>
        <label class="mut row" style="gap:6px"><span data-i18n="fine"></span> <input type="checkbox" id="fine"></label>
      </div>
      <div id="fanF">
        <div class="sub"><span data-i18n="fanPan"></span><b id="fanPO"></b></div>
        <input type="range" min="-90" max="90" id="fanP">
        <div class="sub"><span data-i18n="fanTilt"></span><b id="fanTO"></b></div>
        <input type="range" min="-90" max="90" id="fanT">
      </div>
      <div class="sub" data-i18n="palPos"></div>
      <div class="chips" id="posChips"></div>
    </div>
    <div class="card" id="dimCard">
      <h2 data-i18n="dimmer"></h2>
      <input type="range" class="big" min="0" max="255" id="dimS">
    </div>
    <div class="card" id="colCard">
      <h2 data-i18n="colors"></h2>
      <div class="colors" id="colors"></div>
      <div id="gradF"><div class="sub" data-i18n="fanCol"></div>
      <div class="grads" id="grads"></div>
      <div class="row" style="margin-top:8px;flex-wrap:nowrap"><input type="color" id="grA" value="#ff0000"><span class="mut">→</span><input type="color" id="grB" value="#0000ff"><button class="b s" id="grGo" data-i18n="apply"></button></div></div>
      <div id="colPals"><div class="sub" data-i18n="palCol"></div>
      <div class="chips" id="colChips"></div></div>
    </div>
    <div class="card" id="beamCard">
      <h2 data-i18n="beam"></h2>
      <div id="beamPals"></div>
      <p class="mut" style="margin:10px 0 0" data-i18n="beamHelp"></p>
    </div>
    <div class="card">
      <div class="row"><button class="b p grow" id="saveScene" data-i18n="saveScene"></button><button class="b" id="defs" data-i18n="defaults"></button></div>
    </div>
    <div class="card">
      <h2 data-i18n="allChannels"></h2>
      <div id="sliders"></div>
    </div>
  </section>

  <!-- PADS -->
  <section id="t-pads">
    <div class="pads" id="padGrid"></div>
    <p class="mut" id="noPads" data-i18n="noPads"></p>
    <p class="mut" id="padEdHelp" data-i18n="padEdHelp"></p>
    <div class="card" id="subCard">
      <h2 data-i18n="faders"></h2>
      <div id="subList"></div>
      <p class="mut" id="noSubs" data-i18n="noSubs"></p>
      <button class="b s" id="subAdd" data-i18n="subAdd"></button>
    </div>
    <div class="row"><button class="b p grow" id="padAdd" data-i18n="padAdd"></button><button class="b" id="padEdit"></button></div>
  </section>

  <!-- EFFECTS -->
  <section id="t-fx">
    <div class="card">
      <h2 data-i18n="master"></h2>
      <div class="sub" style="margin-top:0"><span data-i18n="masterDim"></span><b id="mdO"></b></div>
      <input type="range" class="big" min="0" max="100" id="mdS">
      <div class="sub"><span data-i18n="masterSpeed"></span><b id="msO"></b></div>
      <input type="range" min="10" max="200" id="msS">
      <p class="mut" style="margin:4px 0 0" data-i18n="masterHelp"></p>
    </div>
    <div class="card">
      <h2 data-i18n="tempo"></h2>
      <div class="row" style="flex-wrap:nowrap"><button class="b pm" data-bpm="-1">−</button><button id="tap"><b id="bpmO"></b><span data-i18n="tapHere" style="pointer-events:none"></span></button><button class="b pm" data-bpm="1">＋</button></div>
      <p class="mut" style="margin:10px 0 0" data-i18n="tapHelp"></p>
    </div>
    <div class="chips" id="fxChips2"></div>
    <div class="card" id="mvCard">
      <h2 data-i18n="moves"></h2>
      <div class="fxb" id="mvBtns"></div>
      <div class="sub"><span data-i18n="size"></span><b id="mvO"></b></div>
      <input type="range" min="5" max="100" id="mvS">
      <div class="sub"><span id="mvBL"></span><b id="mvT"></b></div>
      <div class="seg" id="mvBeats"></div>
      <div class="sf"><span data-i18n="slow"></span><span data-i18n="fast"></span></div>
      <div id="mvPF"><div class="sub"><span data-i18n="phase"></span><b id="mvPO"></b></div>
      <input type="range" min="0" max="360" step="15" id="mvP">
      <div class="sf"><span data-i18n="phase0"></span><span data-i18n="phase1"></span></div></div>
      <div id="mvWF"><div class="sub"><span data-i18n="order"></span></div><select id="mvW"></select></div>
      <label class="row" id="mvRF" style="margin-top:12px"><input type="checkbox" id="mvR"> <span data-i18n="reverse"></span></label>
      <p class="mut" style="margin:10px 0 0" data-i18n="mvHelp"></p>
    </div>
    <div class="card" id="cxCard">
      <h2 data-i18n="colorFx"></h2>
      <div class="fxb c2" id="cxBtns"></div>
      <div class="row" id="cxCols" style="margin-top:10px;flex-wrap:nowrap"><input type="color" id="cxA"><span class="mut">↔</span><input type="color" id="cxB"></div>
      <div class="sub"><span id="cxL"></span><b id="cxT"></b></div>
      <div class="seg" id="cxBeats"></div>
      <div class="sf"><span data-i18n="slow"></span><span data-i18n="fast"></span></div>
      <div id="cxPF"><div class="sub"><span data-i18n="phase"></span><b id="cxPO"></b></div>
      <input type="range" min="0" max="360" step="15" id="cxP">
      <div class="sf"><span data-i18n="phase0"></span><span data-i18n="phase1"></span></div></div>
      <div id="cxWF"><div class="sub"><span data-i18n="order"></span></div><select id="cxW"></select></div>
      <label class="row" id="cxRF" style="margin-top:12px"><input type="checkbox" id="cxR"> <span data-i18n="reverse"></span></label>
    </div>
    <div class="card" id="dxCard">
      <h2 data-i18n="dimFx"></h2>
      <div class="fxb c3" id="dxBtns"></div>
      <div class="sub"><span id="dxL"></span><b id="dxT"></b></div>
      <div class="seg" id="dxBeats"></div>
      <div class="sf"><span data-i18n="slow"></span><span data-i18n="fast"></span></div>
      <div id="dxPF"><div class="sub"><span data-i18n="phase"></span><b id="dxPO"></b></div>
      <input type="range" min="0" max="360" step="15" id="dxP">
      <div class="sf"><span data-i18n="phase0"></span><span data-i18n="phase1"></span></div></div>
      <div id="dxWF"><div class="sub"><span data-i18n="order"></span></div><select id="dxW"></select></div>
      <label class="row" id="dxRF" style="margin-top:12px"><input type="checkbox" id="dxR"> <span data-i18n="reverse"></span></label>
    </div>
  </section>

  <!-- SCENES -->
  <section id="t-scenes">
    <div class="card">
      <h2 data-i18n="fadeTime"></h2>
      <div class="seg" id="fadeSeg"></div>
    </div>
    <div class="grid" id="sceneGrid"></div>
    <p class="mut" id="noScenes" data-i18n="noScenes"></p>
  </section>

  <!-- SHOWS -->
  <section id="t-shows">
    <div id="showList"></div>
    <p class="mut" id="shHelp" data-i18n="shHelp"></p>
    <button class="b p" id="newShow" style="width:100%;margin-top:6px" data-i18n="newShow"></button>
    <div class="card" id="showEd" style="display:none">
      <h2 data-i18n="editShow"></h2>
      <div class="f"><span data-i18n="name"></span><input type="text" id="seName"></div>
      <label class="row f"><input type="checkbox" id="seLoop"> <span data-i18n="loop"></span></label>
      <label class="row f"><input type="checkbox" id="seGo"> <span data-i18n="goAll"></span></label>
      <div id="seLost" class="lostb" style="display:none"><span id="seLostT"></span><button class="b s" id="seLostB" data-i18n="lostDrop"></button></div>
      <div class="steps" id="seSteps"></div>
      <div class="row"><button class="b" id="seAdd" data-i18n="addStep"></button></div>
      <p class="mut" data-i18n="stepHelp"></p>
      <div class="row"><button class="b p grow" id="seSave" data-i18n="save"></button><button class="b" id="seCancel" data-i18n="cancel"></button></div>
    </div>
  </section>

  <!-- SETTINGS -->
  <section id="t-set">
    <div class="card">
      <h2 data-i18n="language"></h2>
      <select id="langSel"></select>
      <div class="row" style="margin-top:8px"><button class="b s" id="langLoad" data-i18n="langLoad"></button><button class="b s" id="langGet" data-i18n="langGet"></button><input type="file" id="langF" accept=".json,application/json" style="display:none"></div>
      <div class="row" id="langOn" style="display:none;margin-top:8px"><span class="mut grow" id="langMsg" style="overflow-wrap:anywhere"></span><button class="b s d" id="langDel" data-i18n="langDel"></button></div>
      <p class="mut" style="margin-bottom:0" data-i18n="langHelp"></p>
    </div>
    <div class="card">
      <h2 data-i18n="fixtures"></h2>
      <div id="fxList"></div>
      <div class="row"><button class="b s" id="fxAdd" data-i18n="addFixture"></button><button class="b s" id="fxDup" data-i18n="dupFixture"></button></div>
      <p class="mut" data-i18n="fixtureHelp"></p>
      <p class="mut" data-i18n="limHelp"></p>
    </div>
    <div class="card">
      <h2 data-i18n="onStartup"></h2>
      <div class="f"><span data-i18n="autoplay"></span><select id="cAuto"></select></div>
      <p class="mut" style="margin:0" data-i18n="lastHelp"></p>
    </div>
    <div class="card">
      <h2>WiFi</h2>
      <div class="f"><span data-i18n="apSsid"></span><input type="text" id="cApS"></div>
      <div class="f"><span data-i18n="apPass"></span><input type="text" id="cApP"></div>
      <div class="f"><span data-i18n="staSsid"></span><input type="text" id="cStS" autocomplete="off"></div>
      <div class="f"><span data-i18n="staPass"></span><input type="password" id="cStP" autocomplete="off"></div>
      <div class="f"><span data-i18n="host"></span><input type="text" id="cHost"></div>
      <p class="mut" id="ipInfo"></p>
    </div>
    <div class="card">
      <h2 data-i18n="netIn"></h2>
      <label class="row f"><input type="checkbox" id="cArt"> <span data-i18n="artnetOn"></span></label>
      <div class="f"><span data-i18n="universe"></span><input type="number" id="cUni" min="0" max="32767"></div>
      <label class="row f"><input type="checkbox" id="cSacn"> <span data-i18n="sacnOn"></span></label>
      <div class="f"><span data-i18n="sacnUni"></span><input type="number" id="cSUni" min="1" max="63999"></div>
      <p class="mut" style="margin:0" data-i18n="netHelp"></p>
    </div>
    <button class="b p" id="cSave" style="width:100%" data-i18n="saveSettings"></button>
    <div class="card">
      <h2 data-i18n="backup"></h2>
      <div class="row"><button class="b s" id="exp" data-i18n="download"></button><button class="b s" id="impB" data-i18n="restore"></button><input type="file" id="imp" accept=".json,application/json" style="display:none"></div>
    </div>
    <div class="card">
      <h2 data-i18n="update"></h2>
      <p class="mut" style="margin-top:0" data-i18n="updateHelp"></p>
      <button class="b s" id="upB" data-i18n="pickFw"></button><input type="file" id="upF" style="display:none">
      <div id="upP" style="display:none"><progress id="upBar" max="1" value="0" style="width:100%"></progress><p id="upMsg" style="margin:6px 0 0"></p></div>
    </div>
    <div class="card" id="stCard" style="display:none">
      <h2 data-i18n="espStatus"></h2>
      <div id="stBox"></div>
    </div>
    <div class="card">
      <h2 data-i18n="system"></h2>
      <label class="row f"><input type="checkbox" id="cLed"> <span data-i18n="ledOn"></span></label>
      <p class="mut" id="ledHelp"></p>
      <div class="row"><button class="b s" id="rst" data-i18n="restart"></button><button class="b s d" id="fac" data-i18n="factory"></button></div>
      <p class="mut" id="fwInfo"></p>
    </div>
  </section>
</main>

<nav>
  <button data-t="live" class="act"><b>◎</b><span data-i18n="tabLive"></span></button>
  <button data-t="pads"><b>▣</b><span data-i18n="tabPads"></span></button>
  <button data-t="fx"><b>✦</b><span data-i18n="tabFx"></span></button>
  <button data-t="scenes"><b>▦</b><span data-i18n="tabScenes"></span></button>
  <button data-t="shows"><b>▶</b><span data-i18n="tabShows"></span></button>
  <button data-t="set"><b>⚙</b><span data-i18n="tabSettings"></span></button>
</nav>
<div class="sheet" id="tySheet"><div>
  <div class="row"><h2 class="grow" id="tyTitle"></h2><button class="b s" id="tyClose" data-i18n="cancel"></button></div>
  <div id="tyMain">
    <button class="b" id="qxB" style="width:100%;margin-top:12px" data-i18n="qxLoad"></button><input type="file" id="qxF" style="display:none">
    <p class="mut" style="margin:8px 0 0" data-i18n="qxHelp"></p>
    <div id="tyList"></div>
  </div>
  <div id="qxModes" style="display:none"></div>
</div></div>
<div class="sheet" id="plSheet"><div>
  <div class="row"><h2 class="grow" id="plTitle"></h2><button class="b s" id="plClose" data-i18n="padDone"></button></div>
  <p class="mut" id="plHelp"></p>
  <div id="plList"></div>
</div></div>
<div class="sheet" id="pdSheet"><div>
  <div class="row"><h2 class="grow" id="pdTitle"></h2><button class="b s" id="pdClose" data-i18n="cancel"></button></div>
  <div class="f"><span data-i18n="padDoes"></span><select id="pdWhat"></select></div>
  <div class="f"><span data-i18n="name"></span><input type="text" id="pdName" maxlength="40" autocomplete="off"></div>
  <div class="f"><span data-i18n="color"></span><div class="sws" id="pdCols"></div></div>
  <div class="f" id="pdModeF"><span data-i18n="padMode"></span><div class="seg" id="pdMode"></div><p class="mut" id="pdModeH" style="margin:6px 0 0"></p></div>
  <div class="f" id="pdFadeF"><span data-i18n="fadeTime"></span><div class="seg" id="pdFade"></div></div>
  <div class="f" id="pdSizeF"><div class="sub"><span data-i18n="size"></span><b id="pdSizeO"></b></div><input type="range" min="5" max="100" id="pdSize"></div>
  <div class="f" id="pdBeatsF"><span id="pdBeatsL"></span><div class="seg" id="pdBeats"></div><div class="sf"><span data-i18n="slow"></span><span data-i18n="fast"></span></div></div>
  <div class="f" id="pdFixF"><span data-i18n="fixtures"></span><div class="chips" id="pdFix"></div></div>
  <div class="f row" id="pdColsF" style="flex-wrap:nowrap"><input type="color" id="pdA"><span class="mut">↔</span><input type="color" id="pdB"></div>
  <div class="f" id="pdPhF"><div class="sub"><span data-i18n="phase"></span><b id="pdPhO"></b></div><input type="range" min="0" max="360" step="15" id="pdPh"><div class="sf"><span data-i18n="phase0"></span><span data-i18n="phase1"></span></div></div>
  <div class="f" id="pdWF"><span data-i18n="order"></span><select id="pdW"></select></div>
  <label class="row f" id="pdRF"><input type="checkbox" id="pdRev"> <span data-i18n="reverse"></span></label>
  <div class="row"><button class="b p grow" id="pdSave" data-i18n="save"></button><button class="b" id="pdL">←</button><button class="b" id="pdR">→</button><button class="b d" id="pdDel" data-i18n="del"></button></div>
</div></div>
<div class="sheet" id="sbSheet"><div>
  <div class="row"><h2 class="grow" id="sbTitle"></h2><button class="b s" id="sbClose" data-i18n="cancel"></button></div>
  <div class="f"><span data-i18n="subDoes"></span><select id="sbWhat"></select><p class="mut" id="sbHelp" style="margin:6px 0 0"></p></div>
  <div class="f"><span data-i18n="name"></span><input type="text" id="sbName" maxlength="40" autocomplete="off"></div>
  <div class="f" id="sbFixF"><span data-i18n="fixtures"></span><div class="chips" id="sbFix"></div></div>
  <div class="row"><button class="b p grow" id="sbSave" data-i18n="save"></button><button class="b" id="sbL">↑</button><button class="b" id="sbR">↓</button><button class="b d" id="sbDel" data-i18n="del"></button></div>
</div></div>
<div class="toast" id="toast"></div>

<script>
const $=id=>document.getElementById(id);

/* ---------- Translations ---------- */
// The texts are in lang/*.json; tools/embed.py puts them in here. One more language file can be loaded on the Settings
// tab, it is stored on the ESP32. {1}, {2}… are filled in by t(); {"one":…,"other":…} is chosen by the number in {1}.
const LANGS={"en":{"_code":"en","_language":"English","stop":"■ Stop","blackout":"Blackout","blackoutTip":"Turns the light off; the head does not move","artnetActive":"{1} control is active (e.g. QLC+). While data arrives, BeamPad passes it on to the lamps.","center":"Center","fine":"Fine","dimmer":"Dimmer","colors":"Colors","saveScene":"＋ Save as scene","defaults":"Defaults","allChannels":"All channels","fadeTime":"Fade time","noScenes":"No scenes yet. Set up the light on the Live tab, then tap “Save as scene”.","newShow":"＋ New show","editShow":"Edit show","name":"Name","loop":"Loop at the end","addStep":"＋ Step","stepHelp":"Fade = seconds to blend in from the previous step. Hold = seconds to stay like this afterwards. A step that waits for GO stays until you press the big GO button, which appears while the show runs.","save":"Save","cancel":"Cancel","del":"Delete","language":"Language","langLoad":"Load language file","langGet":"Download this language","langDel":"Remove","langHelp":"To translate BeamPad, download a language, rewrite the texts in a text editor, then load the file here. The manual describes it.","langOn":"Loaded from a file: {1}","langMiss":{"one":"{1} text is not translated yet: {2}","other":"{1} texts are not translated yet: {2}"},"langBad":"This language file is faulty: {1}","langCode":"“_code” must be a language code, such as de or pt-BR","langName":"“_language” must be the name of the language","langSaved":"Language loaded: {1}","confirmDelLang":"Remove the loaded language ({1})?","fixtures":"Fixtures","addFixture":"＋ New fixture","dupFixture":"＋ Copy of the last one","fixtureHelp":"The start address is what you set on the fixture's display (e.g. A001 = 1, A014 = 14). The type decides what appears on the Live tab (pan/tilt pad, dimmer, colors). With “fade” off the channel jumps instead of fading (modes, laser, strobe). Once a channel map is right, “Save as type” keeps it, so you can pick it for the next fixture.","onStartup":"On startup","autoplay":"What to start with (works without any other device)","lastState":"Last state","lastHelp":"The last state is saved 3 seconds after a change. The laser stays off after power-up until you touch a control.","apSsid":"Own network name (ESP32 access point)","apPass":"Own network password (min. 8 characters, empty = open)","staSsid":"Home WiFi name (optional)","staPass":"Home WiFi password","host":"Network name (→ http://NAME.local)","artnetOn":"Receive Art-Net","universe":"Universe (in QLC+: the Art-Net output universe, counted from 0)","saveSettings":"Save settings","backup":"Backup","download":"Download (.json)","restore":"Restore","system":"System","espStatus":"ESP32 status","stTemp":"Chip","stLoad":"Running for","stSig":"Home WiFi","stNo":"not connected","stMax":"Highest since start","stTempN":["normal","warm","too hot"],"stHelp":"This is the temperature inside the chip; the board itself is cooler. With the WiFi on, 40–60 °C is usual.","stHot":"Too hot: take it out of its closed box or let more air reach it.","stBrown":"The last restart was caused by low voltage. Try another charger or USB cable.","stSta":"Home WiFi","stAp":"BeamPad WiFi","stPhones":{"one":"{1} device","other":"{1} devices"},"stWs":"Open web apps","stCh":"WiFi channel","stSigN":["excellent","good","weak","very weak"],"stDmx":"DMX output","stFps":"{1} frames/s","stHeap":"Free memory","stLeast":"lowest: {1}","stFs":"Storage used","stReset":"Last start","stChip":"Processor","stResetN":{"power":"powered on","software":"restart or update","crash":"program error","watchdog":"program froze","brownout":"low voltage","button":"reset button","other":"other"},"stUpD":"{1}d {2}h","stUpH":"{1}h {2}m","stUpM":"{1} min","restart":"Restart","factory":"Factory reset","tabFx":"Effects","master":"Master","masterDim":"Master dimmer","masterSpeed":"Master speed","masterHelp":"They act on everything at once: all fixtures, and the speed of effects, fades and shows.","tempo":"Tempo","tapHere":"Tap to the beat","tapHelp":"Tap at least 4 times to the music. The effects follow this tempo.","moves":"Movement","moveNames":["Circle","Figure 8","Wave","Sweep","Random","Triangle","Square","Ellipse"],"size":"Size","mvBeats":"Speed: beats per round","mvBeatsR":"Speed: beats until the next spot","slow":"slow","fast":"fast","phase":"Delay between the lamps","phase0":"together","phase1":"spread evenly","reverse":"Reverse direction","panDeg":"Pan range (°)","tiltDeg":"Tilt range (°)","mvHelp":"The middle of the movement is the spot set on the Live tab's pad. The shapes are smoothest with the pad centered. Tap the active button again to stop.","colorFx":"Color effects","colorFxNames":["Rainbow","Color steps","Random colors","Two colors"],"cxBeats":["Speed: beats per round","Speed: beats per color","Speed: beats per color","Speed: beats per swap"],"dimFx":"Brightness effects","dimFxNames":["Chase","Pulse","Wave"],"dxBeats":["Speed: beats per step","Speed: beats per pulse","Speed: beats per wave"],"panInv":"Reverse pan","tiltInv":"Reverse tilt","panLim":"Pan limit","tiltLim":"Tilt limit","limHelp":"Reverse: for a lamp that hangs upside down or faces the other way. Limit: the head does not turn outside these values. They are the numbers shown on the pad (0–255).","ledOn":"Status light on the board","ledHelp":"Green: ready · blue: a device is connected · blinking purple: a show is running · yellow: Art-Net or sACN controls the lights · red: storage error or too hot.","fxOn":"✦ {1}","dimAt":"dimmer {1}%","speedAt":"speed {1}%","tabPads":"Pads","hlight":"☀ Highlight","locate":"⌖ Locate","hlOff":"Off","hlTip":"The selected lamps shine white, all the others go dark. The head stays where it points.","locTip":"The same as Highlight, and the head turns to the middle. From there you can aim it with the pad.","hlOn":"Shining white: {1}. The other lamps are dark.","hlAll":"All lamps are shining white.","hlMany":"{1} lamps are shining white, the others are dark.","order":"Order of the lamps","orders":["One after another","Mirrored, from the middle outwards","Odd and even","In pairs"],"beam":"Gobo, prism and others","beamHelp":"Set the sliders under All channels first, then save them here with ＋.","palMore":{"gobo":["Gobos","Gobo"],"focus":["Focus, zoom, iris","Focus"],"prism":["Prism, frost","Prism"],"extra":["Strobe, functions, other","Other"]},"faders":"Faders","noSubs":"A fader brings in a scene gradually, or dims a group of lamps.","subAdd":"＋ New fader","subNew":"New fader","subChange":"Edit fader","subDoes":"What it controls","subGroup":"Brightness of lamps","subHelp":["Adds the light of the scene to what is on now, and the brighter one wins. It does not move the heads and does not start the scene's effects.","Dims the chosen lamps, whatever they are doing. All the way up it changes nothing."],"subAt":"{1} {2}%","maxSubs":"At most {1} faders","netIn":"Network control","sacnOn":"Receive sACN (E1.31)","sacnUni":"sACN universe (1–63999)","netHelp":"Whichever arrives first controls the lamps. The other one gets its turn when the first one stops.","maxFix":"At most {1} fixtures","noPads":"No pads yet. A pad is a big button for a scene, a show, an effect or a palette. Tap “New pad” to make the first one.","padAdd":"＋ New pad","padEdit":"✎ Edit","padDone":"✓ Done","padEdHelp":"Tap a pad to change, move or delete it.","padNew":"New pad","padChange":"Edit pad","padDoes":"What it starts","color":"Color","padMode":"How it works","padModes":["Stays on","While held"],"padModeHelp":["The first tap turns it on, the second one turns it off. For a scene or a show that means the light goes out.","It works only while you hold it down, then everything carries on as before. A held scene changes the light but does not move the head."],"padPalHelp":["A tap sets it, and it stays until you choose something else. Everything else stays as it is.","It works only while you hold it down, then everything carries on as before."],"fanPan":"Fan sideways","fanTilt":"Fan up and down","fanCol":"Color fan","apply":"Apply","grpNew":"Group","grpTitle":"Groups","grpHelp":"A group selects several fixtures with one tap. “Update” changes it to the fixtures selected now.","grpName":"Group name:","grpDel":"Delete the group {1}? The fixtures stay.","grpUp":"Change {1} to the fixtures selected now?","grpTwo":"Select at least two fixtures first","maxGrp":"At most 20 groups","palPos":"Saved positions","palCol":"My colors","palNewPos":"Position","palNewCol":"Color","palName":"Name:","palSaved":"Saved: {1}","maxPals":"At most {1} palettes","palNoColor":"Set a color first","palHelp":"“Update” overwrites it with what is set on the Live tab now. Scenes saved while it was in use follow the change.","palUpdate":"Update","usedScenes":{"one":"{1} scene","other":"{1} scenes"},"usedPads":{"one":"{1} pad","other":"{1} pads"},"palConfirmUp":"Overwrite {1} with the current setting?","palConfirmDel":"Delete {1}? Scenes made with it keep their look, pads made with it stop working.","palNoSel":"The selected fixture cannot do this","sceneFollows":"Scene saved. It follows: {1}","padHold":"hold","maxPads":"At most 48 pads","padGone":"What this pad started was deleted","padSaved":"Pad saved","padLost":"(deleted)","tabLive":"Live","tabScenes":"Scenes","tabShows":"Shows","tabSettings":"Settings","all":"All","fixture":"Fixture","sameOthers":{"one":"(+{1} other fixture the same way)","other":"(+{1} other fixtures the same way)"},"error":"Error: {1}","migrated":"Channel map updated to the manufacturer's manual","sceneName":"Scene name:","scene":"Scene","sceneSaved":"Scene saved","saved":"Saved","sec":"s","sceneMenu":"“{1}”\n1 = rename\n2 = overwrite with current settings\n3 = move up\n4 = move down\n5 = delete","newName":"New name:","confirmDel":"Delete {1}?","steps":{"one":"{1} step","other":"{1} steps"},"loops":"loops","noShows":"No shows yet. Save a few scenes first, then chain them here.","needScene":"Save at least one scene first","confirmDelShow":"Delete this show?","stepScene":"Scene {1}","fade":"Fade","hold":"Hold","goStep":"Waits for GO","goAll":"Every step waits for the GO button","goSteps":"with GO button","cueBack":"◀ Back","goTip":"Step through it by hand","shHelp":"▶ plays the show by itself. With GO you step through it: every scene stays until you press the big GO button that appears at the top.","sceneUsed":"These shows use it: {1}. They will leave out this step.","lostScene":"⚠ deleted scene","lostSome":{"one":"The scene of {1} step was deleted, it is left out","other":"The scenes of {1} steps were deleted, they are left out"},"lostAll":"All of its scenes were deleted, it cannot be played. Tap ✎ to fix it.","lostEdit":{"one":"The scene of {1} step was deleted. Pick another one for it, or remove the step.","other":"The scenes of {1} steps were deleted. Pick others for them, or remove the steps."},"lostDrop":"Remove","cueNext":"Next: {1}","cueEnd":"End of the show","needStep":"Add at least one step","showSaved":"Show saved","playing":"▶ {1} – step {2}/{3}","playingScene":"▶ {1} – step {2}/{3}: {4}","start":"Start address","channels":{"one":"{1} channel","other":"{1} channels"},"chOpen":"Channels ▲","chClosed":"Channels ▼","overlap":"⚠ Address range overlaps another fixture.","def":"Default:","fades":"fade","addCh":"＋ Channel","loadType":"Change type","saveType":"Save as type","none":"– none (default values) –","staOk":"Home WiFi: connected, IP: {1} (or http://{2}.local)","staFail":"Home WiFi: not connected","confirmDelFx":"Delete {1}? (After “Save settings” its values in scenes and palettes are lost too.)","max32":"At most 32 channels","channel":"Channel","pickNew":"Which fixture type?","pickChange":"New type for {1}","ownTypes":"My types","builtin":"Built-in types","noTypes":"None yet. Set up a fixture's channels, then tap “Save as type”.","typicalNote":"Typical channel orders. Check them against your fixture's manual, as makers differ.","qxLoad":"Load a fixture profile (.qxf)","qxHelp":"QLC+ fixture files. There are more than a thousand, see the manual for where to get them.","qxPick":"Which mode is set on the fixture?","qxBad":"This is not a QLC+ fixture profile (.qxf)","qxNote":"Compare the channels with the fixture's manual, as profiles can contain mistakes.","qxMany":"More than 32 channels: BeamPad cannot use this mode","qxCells":"It has several heads or segments: the pad and the color buttons control the first one, the others have sliders under All channels.","qxBack":"◀ Back","typeName":"Type name:","typeSaved":"Type added – tap “Save settings” to keep it","confirmOverType":"There is already a type called {1}. Overwrite it?","confirmDelType":"Delete the type {1}? (Fixtures already using it stay as they are.)","maxTypes":"At most 20 own types","confirmLoadType":"Replace the channel map of {1} with {2}? Scenes saved with the old map may look wrong.","noAddr":"No free DMX address range is long enough","tooBig":"Too much data: delete a few of your own types","builtins":["Mini moving head","LED PAR, dimmer + RGB","LED PAR, dimmer + RGBW","RGB light","RGBW light","Simple dimmer"],"added":"Added – don't forget to save","changed":"Changed – don't forget to save","pass8":"The BeamPad WiFi password must be 8 to 63 characters","ssid32":"A WiFi name can be at most 32 characters (accented letters count as two)","errFull":"Not saved: the storage of the ESP32 is full","errBig":"Not saved: too much data in one list","changedElse":"Another device has changed something meanwhile. The latest data is loaded, please try again.","max512":"At most 512 channels in total","restarting":"Saved. The ESP32 restarts because of the WiFi change…","settingsSaved":"Settings saved","confirmImport":"Overwrite the current scenes, shows and settings?","restored":"Restored","badFile":"Invalid file","confirmRestart":"Restart the ESP32?","restartingNow":"Restarting…","confirmFactory":"ALL scenes, shows and settings will be deleted. Are you sure?","update":"Firmware update","updateHelp":"Pick the .bin file of the new version. Scenes, shows and settings are kept. The light may freeze during the update.","pickFw":"Choose .bin file","notFw":"This is not a BeamPad firmware file (.bin)","wrongChip":"This file is for {1}, but your board is {2}","noOta":"This partition scheme has no room for updates. Upload over USB with Minimal SPIFFS.","confirmUpdate":"Update from {1} to {2}? Do not unplug the ESP32 until it is done.","uploading":"Uploading… {1}%","upWait":"Uploaded. The ESP32 restarts… If this device left the BeamPad WiFi, connect again.","upDone":"Done, version {1} is running","upFail":"Update failed, the old version is still running. {1}","upOld":"Version {1} is running: the new one did not start, or the update did not finish.","upGone":"The ESP32 does not answer. Check that this device is on the BeamPad WiFi, then reload the page.","factoryDone":"Factory reset, restarting…","noConn":"Cannot reach the ESP32","types":{"pan":"Pan","panfine":"Pan fine","tilt":"Tilt","tiltfine":"Tilt fine","dimmer":"Dimmer","red":"Red","green":"Green","blue":"Blue","white":"White","amber":"Amber","uv":"UV","strobe":"Strobe","speed":"Speed","laser":"Laser","function":"Function","color":"Color wheel","gobo":"Gobo","goborot":"Gobo rotation","focus":"Focus","zoom":"Zoom","iris":"Iris","prism":"Prism","prismrot":"Prism rotation","frost":"Frost","generic":"Other"},"colorNames":["Red","Green","Blue","White","Yellow","Orange","Purple","Pink","Cyan","Warm","All","Off"],"defCh":["Pan (X)","Tilt (Y)","Movement speed","Dimmer","Strobe","Red","Green","Blue","White","Green laser","Light ring effect","Light ring speed","Macro / mode"]},"hu":{"_code":"hu","_language":"Magyar","stop":"■ Stop","blackout":"Sötét","blackoutTip":"Kioltja a fényt, a lámpa nem mozdul","artnetActive":"{1} vezérlés aktív (pl. QLC+). Amíg jön az adat, a BeamPad azt adja tovább a lámpáknak.","center":"Középre","fine":"Finom","dimmer":"Fényerő","colors":"Színek","saveScene":"＋ Mentés jelenetként","defaults":"Alap","allChannels":"Összes csatorna","fadeTime":"Áttűnés ideje","noScenes":"Még nincs jelenet. Az „Élő” fülön állítsd be a lámpát, majd nyomd meg a „Mentés jelenetként” gombot.","newShow":"＋ Új show","editShow":"Show szerkesztése","name":"Név","loop":"Ismétlés a végén (körbe megy)","addStep":"＋ Lépés","stepHelp":"Áttűnés = ennyi másodperc alatt úszik át az előzőből. Kitartás = utána ennyi ideig marad így. A GO gombra váró lépés addig marad, amíg meg nem nyomod a nagy GO gombot, ami a show futásakor jelenik meg.","save":"Mentés","cancel":"Mégse","del":"Törlés","language":"Nyelv","langLoad":"Nyelvi fájl betöltése","langGet":"Ennek a nyelvnek a letöltése","langDel":"Eltávolítás","langHelp":"Ha lefordítanád a BeamPadet, töltsd le valamelyik nyelvet, írd át a szövegeket egy szövegszerkesztőben, majd töltsd be itt a fájlt. A kézikönyv leírja a részleteket.","langOn":"Fájlból betöltve: {1}","langMiss":"{1} szöveg még nincs lefordítva: {2}","langBad":"Hibás a nyelvi fájl: {1}","langCode":"a „_code” helyére nyelvkód kell, például de vagy pt-BR","langName":"a „_language” helyére a nyelv neve kell","langSaved":"Nyelv betöltve: {1}","confirmDelLang":"Eltávolítod a betöltött nyelvet? ({1})","fixtures":"Lámpák","addFixture":"＋ Új lámpa","dupFixture":"＋ Másolat az utolsóról","fixtureHelp":"A kezdőcím az, amit a lámpa kijelzőjén beállítasz (pl. A001 = 1, A014 = 14). A típus határozza meg, mi jelenik meg az Élő fülön (pan/tilt pad, fényerő, színek). Az „áttűnik” kikapcsolva a csatorna ugrik, nem úszik (módok, lézer, strobo). Ha egy lámpa kiosztása jó, a „Mentés típusként” gombbal elteheted, és a következő lámpánál a listából választhatod.","onStartup":"Induláskor","autoplay":"Mivel induljon (más eszköz nélkül is megy)","lastState":"Utolsó állapot","lastHelp":"Az utolsó állapot 3 másodperccel a változás után mentődik el. A lézer bekapcsolás után addig nem világít, amíg a kezelőfelülethez nem nyúlsz.","apSsid":"Saját hálózat neve (ESP32 hozzáférési pont)","apPass":"Saját hálózat jelszava (min. 8 karakter, üres = nyitott)","staSsid":"Otthoni WiFi neve (opcionális)","staPass":"Otthoni WiFi jelszava","host":"Név a hálózaton (→ http://NÉV.local)","artnetOn":"Art-Net fogadás bekapcsolva","universe":"Univerzum (QLC+-ban: Art-Net kimenet univerzuma, 0-tól számolva)","saveSettings":"Beállítások mentése","backup":"Biztonsági mentés","download":"Letöltés (.json)","restore":"Visszatöltés","system":"Rendszer","espStatus":"ESP32 állapota","stTemp":"Chip","stLoad":"Működik","stSig":"Otthoni WiFi","stNo":"nincs kapcsolat","stMax":"Legmagasabb indulás óta","stTempN":["rendben","meleg","túl meleg"],"stHelp":"Ez a chip belsejének hőmérséklete, a panel ennél hűvösebb. Bekapcsolt WiFi mellett 40–60 °C a megszokott.","stHot":"Túl meleg: vedd ki a zárt dobozból, vagy engedj hozzá több levegőt.","stBrown":"Legutóbb alacsony tápfeszültség miatt indult újra. Próbálj másik töltőt vagy USB-kábelt.","stSta":"Otthoni WiFi","stAp":"BeamPad WiFi","stPhones":"{1} eszköz","stWs":"Megnyitott felületek","stCh":"WiFi csatorna","stSigN":["kiváló","jó","gyenge","nagyon gyenge"],"stDmx":"DMX kimenet","stFps":"{1} képkocka/mp","stHeap":"Szabad memória","stLeast":"legkevesebb: {1}","stFs":"Foglalt tárhely","stReset":"Utolsó indulás","stChip":"Processzor","stResetN":{"power":"bekapcsolás","software":"újraindítás vagy frissítés","crash":"programhiba","watchdog":"lefagyott a program","brownout":"alacsony tápfeszültség","button":"reset gomb","other":"egyéb"},"stUpD":"{1} nap {2} ó","stUpH":"{1} ó {2} p","stUpM":"{1} perc","restart":"Újraindítás","factory":"Gyári visszaállítás","tabFx":"Effektek","master":"Fő szabályzók","masterDim":"Fő fényerő","masterSpeed":"Fő sebesség","masterHelp":"Mindenre egyszerre hatnak: az összes lámpára, illetve az effektek, az áttűnések és a show-k sebességére.","tempo":"Tempó","tapHere":"Koppints a zene ütemére","tapHelp":"Koppints legalább 4-szer a zenére. Az effektek ezt a tempót követik.","moves":"Mozgás","moveNames":["Kör","Nyolcas","Hullám","Pásztázás","Véletlen","Háromszög","Négyszög","Ellipszis"],"size":"Méret","mvBeats":"Sebesség: egy kör ennyi ütés","mvBeatsR":"Sebesség: ennyi ütésenként új hely","slow":"lassú","fast":"gyors","phase":"Eltolás a lámpák között","phase0":"együtt","phase1":"egyenletesen elosztva","reverse":"Fordított irány","panDeg":"Pan tartomány (°)","tiltDeg":"Tilt tartomány (°)","mvHelp":"A mozgás közepe az a pont, amit az Élő fül padján beállítasz. Az alakzatok akkor a legsimábbak, ha a pad középen áll. Az aktív gombra újra koppintva leáll.","colorFx":"Színeffektek","colorFxNames":["Szivárvány","Színléptetés","Véletlen színek","Két szín váltva"],"cxBeats":["Sebesség: egy kör ennyi ütés","Sebesség: egy szín ennyi ütés","Sebesség: egy szín ennyi ütés","Sebesség: egy váltás ennyi ütés"],"dimFx":"Fényerőeffektek","dimFxNames":["Futófény","Pulzálás","Hullám"],"dxBeats":["Sebesség: egy lépés ennyi ütés","Sebesség: egy pulzálás ennyi ütés","Sebesség: egy hullám ennyi ütés"],"panInv":"Pan fordítva","tiltInv":"Tilt fordítva","panLim":"Pan korlát","tiltLim":"Tilt korlát","limHelp":"Fordítva: ha a lámpa fejjel lefelé lóg, vagy a másik irányba néz. Korlát: a fej ezeken az értékeken kívülre nem fordul. A számok ugyanazok, mint amik a padon látszanak (0–255).","ledOn":"Állapotjelző fény a panelen","ledHelp":"Zöld: működik · kék: egy eszköz csatlakozik · villogó lila: show fut · sárga: Art-Net vagy sACN vezérli a lámpákat · piros: tárhelyhiba vagy túl meleg.","fxOn":"✦ {1}","dimAt":"fényerő {1}%","speedAt":"sebesség {1}%","tabPads":"Gombok","hlight":"☀ Highlight","locate":"⌖ Locate","hlOff":"Kikapcsolás","hlTip":"A kijelölt lámpák fehéren világítanak, a többi elsötétül. A fej ott marad, ahová néz.","locTip":"Ugyanaz, mint a Highlight, de a fej középre is áll. Onnan a paddal irányíthatod tovább.","hlOn":"Fehéren világít: {1}. A többi lámpa sötét.","hlAll":"Minden lámpa fehéren világít.","hlMany":"{1} lámpa fehéren világít, a többi sötét.","order":"A lámpák sorrendje","orders":["Egymás után","Tükrözve, középről kifelé","Páros és páratlan","Kettesével"],"beam":"Gobo, prizma és egyebek","beamHelp":"Előbb állítsd be a csúszkákat az Összes csatorna résznél, majd itt mentsd el a ＋ gombbal.","palMore":{"gobo":["Gobók","Gobo"],"focus":["Fókusz, zoom, írisz","Fókusz"],"prism":["Prizma, frost","Prizma"],"extra":["Strobo, funkciók, egyéb","Egyéb"]},"faders":"Faderek","noSubs":"Egy fader fokozatosan behoz egy jelenetet, vagy egy lámpacsoport fényerejét szabályozza.","subAdd":"＋ Új fader","subNew":"Új fader","subChange":"Fader szerkesztése","subDoes":"Mit szabályozzon","subGroup":"Lámpák fényereje","subHelp":["A jelenet fényét hozzáadja ahhoz, ami éppen világít, és az erősebb érvényesül. A fejeket nem mozgatja, a jelenet effektjeit nem indítja el.","A kiválasztott lámpák fényerejét csökkenti, bármit csinálnak is. Teljesen feltolva nem változtat semmin."],"subAt":"{1} {2}%","maxSubs":"Legfeljebb {1} fader","netIn":"Vezérlés hálózatról","sacnOn":"sACN (E1.31) fogadás bekapcsolva","sacnUni":"sACN univerzum (1–63999)","netHelp":"Amelyik előbb érkezik, az vezérli a lámpákat. A másik akkor jut szóhoz, ha az első leállt.","maxFix":"Legfeljebb {1} lámpa","noPads":"Még nincs gyorsgomb. Egy gyorsgomb jelenetet, show-t, effektet vagy palettát indít. Az „Új gomb” gombbal készítheted el az elsőt.","padAdd":"＋ Új gomb","padEdit":"✎ Szerkesztés","padDone":"✓ Kész","padEdHelp":"Koppints egy gombra, ha módosítani, áthelyezni vagy törölni szeretnéd.","padNew":"Új gyorsgomb","padChange":"Gyorsgomb szerkesztése","padDoes":"Mit indítson","color":"Szín","padMode":"Hogyan működjön","padModes":["Bekapcsolva marad","Nyomva tartva"],"padModeHelp":["Az első koppintás bekapcsolja, a második ki. Jelenetnél és show-nál a kikapcsolás azt jelenti, hogy a fény kialszik.","Csak addig működik, amíg nyomva tartod, utána minden megy tovább, ahogy előtte. A nyomva tartott jelenet a fényt váltja, a fejet nem mozdítja."],"padPalHelp":["Koppintásra beáll, és úgy marad, amíg mást nem választasz. Minden más marad, ahogy volt.","Csak addig működik, amíg nyomva tartod, utána minden megy tovább, ahogy előtte."],"fanPan":"Legyező oldalra","fanTilt":"Legyező fel-le","fanCol":"Színlegyező","apply":"Alkalmaz","grpNew":"Csoport","grpTitle":"Csoportok","grpHelp":"A csoport egy koppintással több lámpát jelöl ki. A „Frissítés” a most kijelölt lámpákra cseréli a tartalmát.","grpName":"Csoport neve:","grpDel":"Törlöd ezt a csoportot: {1}? A lámpák megmaradnak.","grpUp":"Lecseréled a most kijelölt lámpákra? {1}","grpTwo":"Előbb jelölj ki legalább két lámpát","maxGrp":"Legfeljebb 20 csoport","palPos":"Mentett pozíciók","palCol":"Saját színek","palNewPos":"Pozíció","palNewCol":"Szín","palName":"Név:","palSaved":"Elmentve: {1}","maxPals":"Legfeljebb {1} paletta","palNoColor":"Előbb állíts be egy színt","palHelp":"A „Frissítés” felülírja azzal, ami most az Élő fülön be van állítva. A vele mentett jelenetek követik a változást.","palUpdate":"Frissítés","usedScenes":"{1} jelenet","usedPads":"{1} gyorsgomb","palConfirmUp":"Felülírod a mostani beállítással? {1}","palConfirmDel":"Törlöd: {1}? A vele mentett jelenetek megmaradnak olyannak, amilyenek, a hozzá készült gyorsgombok nem működnek tovább.","palNoSel":"A kiválasztott lámpa ezt nem tudja","sceneFollows":"Jelenet elmentve. Követi: {1}","padHold":"tartsd","maxPads":"Legfeljebb 48 gyorsgomb","padGone":"Amit ez a gomb indított, azt törölted","padSaved":"Gyorsgomb elmentve","padLost":"(törölve)","tabLive":"Élő","tabScenes":"Jelenetek","tabShows":"Show-k","tabSettings":"Beállítások","all":"Mind","fixture":"Lámpa","sameOthers":"(+{1} másik lámpa ugyanígy)","error":"Hiba: {1}","migrated":"Csatornakiosztás frissítve a gyári leírás szerint","sceneName":"Jelenet neve:","scene":"Jelenet","sceneSaved":"Jelenet elmentve","saved":"Mentve","sec":"mp","sceneMenu":"„{1}”\n1 = átnevezés\n2 = felülírás a mostani beállítással\n3 = előrébb\n4 = hátrébb\n5 = törlés","newName":"Új név:","confirmDel":"Törlöd: {1}?","steps":"{1} lépés","loops":"ismétlődik","noShows":"Még nincs show. Előbb ments el pár jelenetet, aztán itt fűzd össze őket.","needScene":"Előbb ments el legalább egy jelenetet","confirmDelShow":"Törlöd ezt a show-t?","stepScene":"{1}. jelenet","fade":"Áttűnés","hold":"Kitartás","goStep":"GO gombra vár","goAll":"Minden lépés a GO gombra várjon","goSteps":"GO gombbal","cueBack":"◀ Vissza","goTip":"Léptetés kézzel","shHelp":"A ▶ magától játssza le a show-t. A GO-val te lépteted: minden jelenet addig marad, amíg meg nem nyomod a fent megjelenő nagy GO gombot.","sceneUsed":"Ezek a show-k használják: {1}. Náluk ez a lépés kimarad majd.","lostScene":"⚠ törölt jelenet","lostSome":"{1} lépés jelenetét törölték, ez kimarad","lostAll":"Minden jelenetét törölték, nem játszható le. A ✎ gombbal javíthatod.","lostEdit":"{1} lépés jelenetét törölték. Válassz helyette másikat, vagy vedd ki a lépést.","lostDrop":"Kiveszem","cueNext":"Következik: {1}","cueEnd":"A show vége","needStep":"Adj hozzá legalább egy lépést","showSaved":"Show elmentve","playing":"▶ {1} – {2}/{3}. lépés","playingScene":"▶ {1} – {2}/{3}. lépés: {4}","start":"Kezdőcím","channels":"{1} csatorna","chOpen":"Csatornák ▲","chClosed":"Csatornák ▼","overlap":"⚠ A címtartomány átfed egy másik lámpáéval.","def":"Alap:","fades":"áttűnik","addCh":"＋ Csatorna","loadType":"Típus cseréje","saveType":"Mentés típusként","none":"– nincs (alapértékek) –","staOk":"Otthoni WiFi: csatlakozva, IP: {1} (vagy http://{2}.local)","staFail":"Otthoni WiFi: nem csatlakozott","confirmDelFx":"Törlöd: {1}? (A „Beállítások mentése” után a jelenetekben és palettákban elmentett értékei is elvesznek.)","max32":"Legfeljebb 32 csatorna","channel":"Csatorna","pickNew":"Milyen típusú a lámpa?","pickChange":"Új típus ehhez: {1}","ownTypes":"Saját típusok","builtin":"Beépített típusok","noTypes":"Még nincs. Állítsd be egy lámpa csatornáit, majd nyomd meg a „Mentés típusként” gombot.","typicalNote":"Tipikus csatornasorrendek. Vesd össze a lámpád leírásával, mert gyártónként eltérhet.","qxLoad":"Lámpaprofil betöltése (.qxf)","qxHelp":"A QLC+ program lámpafájljai. Több mint ezer van belőlük, a kézikönyv leírja, honnan töltheted le.","qxPick":"Melyik mód van a lámpán beállítva?","qxBad":"Ez nem QLC+ lámpaprofil (.qxf)","qxNote":"Vesd össze a csatornákat a lámpa leírásával, mert a profilokban lehet hiba.","qxMany":"Több mint 32 csatorna: ezt a módot a BeamPad nem tudja kezelni","qxCells":"Több feje vagy szegmense van: a pad és a színgombok az elsőt vezérlik, a többit az Összes csatorna csúszkáival állíthatod.","qxBack":"◀ Vissza","typeName":"Típus neve:","typeSaved":"Típus hozzáadva – a „Beállítások mentése” gombbal őrizd meg","confirmOverType":"Már van ilyen típus: {1}. Felülírod?","confirmDelType":"Törlöd ezt a típust: {1}? (A már felvett lámpák nem változnak.)","maxTypes":"Legfeljebb 20 saját típus","confirmLoadType":"Lecseréled a csatornakiosztást? {1} → {2}. A régi kiosztással mentett jelenetek hibásak lehetnek.","noAddr":"Nincs elég hosszú szabad DMX címtartomány","tooBig":"Túl sok adat: törölj néhány saját típust","builtins":["Mini mozgófejes lámpa","LED PAR, fényerő + RGB","LED PAR, fényerő + RGBW","RGB lámpa","RGBW lámpa","Egyszerű dimmer"],"added":"Hozzáadva – ne felejtsd el menteni","changed":"Módosítva – ne felejtsd el menteni","pass8":"A BeamPad WiFi jelszava 8–63 karakter legyen","ssid32":"A WiFi neve legfeljebb 32 karakter lehet (az ékezetes betű kettőnek számít)","errFull":"Nincs mentve: betelt az ESP32 tárhelye","errBig":"Nincs mentve: túl sok adat egy listában","changedElse":"Közben egy másik eszközön módosult valami. Betöltöttem a legfrissebb adatokat, próbáld újra.","max512":"Összesen legfeljebb 512 csatorna lehet","restarting":"Mentve. Az ESP32 újraindul a WiFi miatt…","settingsSaved":"Beállítások elmentve","confirmImport":"Felülírod a mostani jeleneteket, show-kat és beállításokat?","restored":"Visszatöltve","badFile":"Hibás fájl","confirmRestart":"Újraindítod az ESP32-t?","restartingNow":"Újraindul…","confirmFactory":"MINDEN jelenet, show és beállítás törlődik. Biztos?","update":"Program frissítése","updateHelp":"Válaszd ki az új verzió .bin fájlját. A jelenetek, a show-k és a beállítások megmaradnak. Frissítés közben a fény megállhat.","pickFw":".bin fájl kiválasztása","notFw":"Ez nem BeamPad frissítés (.bin)","wrongChip":"Ez a fájl {1} laphoz való, a tiéd viszont {2}","noOta":"Ebben a partíciós beállításban nincs hely frissítésnek. Töltsd fel USB-n, Minimal SPIFFS beállítással.","confirmUpdate":"Frissíted? {1} → {2}. Amíg nem kész, ne húzd ki az ESP32-t.","uploading":"Feltöltés… {1}%","upWait":"Feltöltve. Az ESP32 újraindul… Ha ez az eszköz lelépett a BeamPad WiFi-ről, csatlakozz újra.","upDone":"Kész, a {1} verzió fut","upFail":"A frissítés nem sikerült, a régi verzió fut tovább. {1}","upOld":"A {1} verzió fut: az új nem indult el, vagy a frissítés nem fejeződött be.","upGone":"Az ESP32 nem válaszol. Nézd meg, hogy ez az eszköz a BeamPad WiFi-n van-e, majd töltsd újra az oldalt.","factoryDone":"Gyári állapot, újraindul…","noConn":"Nem érem el az ESP32-t","types":{"pan":"Pan","panfine":"Pan finom","tilt":"Tilt","tiltfine":"Tilt finom","dimmer":"Fényerő","red":"Piros","green":"Zöld","blue":"Kék","white":"Fehér","amber":"Borostyán","uv":"UV","strobe":"Strobo","speed":"Sebesség","laser":"Lézer","function":"Funkció","color":"Színkerék","gobo":"Gobo","goborot":"Gobo forgatás","focus":"Fókusz","zoom":"Zoom","iris":"Írisz","prism":"Prizma","prismrot":"Prizma forgatás","frost":"Frost","generic":"Egyéb"},"colorNames":["Piros","Zöld","Kék","Fehér","Sárga","Narancs","Lila","Rózsaszín","Cián","Meleg","Mind","Ki"],"defCh":["Pan (X)","Tilt (Y)","Mozgás sebesség","Fényerő","Stroboszkóp","Piros","Zöld","Kék","Fehér","Zöld lézer","Fénygyűrű effekt","Fénygyűrű sebesség","Makró / mód"]}};
let langFile=null;   // the loaded file: {h: its checksum on the ESP32, f: the texts}; the phone keeps a copy, so it starts in the right language
try{langFile=JSON.parse(localStorage.langFile||"null")}catch(e){}
const isPl=v=>typeof v==="object"&&"one" in v&&"other" in v;
// Returns x if it can stand in for the English text en, otherwise fb. Texts end up in the page's HTML, so "<" is not allowed.
function fitText(en,x,fb,miss,key){
  if(typeof en==="string"||isPl(en)){
    const all=JSON.stringify(en),good=s=>typeof s==="string"&&!!s.trim()&&!s.includes("<")&&(s.match(/\{\d+\}/g)||[]).every(p=>all.includes(p));
    if(good(x)||isPl(en)&&x&&typeof x==="object"&&good(x.other)&&Object.values(x).every(good))return x;
    miss.push(key);return fb;
  }
  const sub=k=>fitText(en[k],x&&typeof x==="object"?x[k]:undefined,fb[k],miss,key?key+"."+k:k);
  return Array.isArray(en)?en.map((_,i)=>sub(i)):Object.fromEntries(Object.keys(en).map(k=>[k,sub(k)]));
}
const langNames=()=>({...Object.fromEntries(Object.entries(LANGS).map(([k,v])=>[k,v._language])),...(langFile?{[langFile.f._code]:langFile.f._language}:{})});
function pickLang(){
  const c=Object.keys(langNames()),w=navigator.language||"en",has=x=>c.find(k=>k.toLowerCase()===x.toLowerCase());
  return localStorage.lang&&has(localStorage.lang)||has(w)||has(w.split("-")[0])||c.find(k=>k.split("-")[0]===w.split("-")[0].toLowerCase())||"en";
}
let lang=pickLang(),texts=null,textsOf="",missing=[];   // missing: what the loaded file does not translate
function buildTexts(){
  texts=LANGS[lang]?fitText(LANGS.en,LANGS[lang],LANGS.en,[],""):LANGS.en;
  if(langFile&&langFile.f._code===lang)texts=fitText(LANGS.en,langFile.f,texts,[],"");
  textsOf=lang;
}
function t(k,...a){
  if(textsOf!==lang)buildTexts();
  let v=texts[k];
  if(isPl(LANGS.en[k])&&typeof v==="object"){let c="other";try{c=new Intl.PluralRules(lang).select(+a[0])}catch(e){}v=v[c]??v.other}
  return typeof v==="string"?v.replace(/\{(\d+)\}/g,(m,i)=>a[i-1]??m):v;
}
function applyI18n(){
  document.documentElement.lang=lang;
  document.querySelectorAll("[data-i18n]").forEach(e=>e.textContent=t(e.dataset.i18n));
  document.querySelectorAll("[data-i18n-title]").forEach(e=>e.title=t(e.dataset.i18nTitle));
  $("langSel").replaceChildren(...Object.entries(langNames()).map(([k,n])=>new Option(n,k,false,k===lang)));
  $("langOn").style.display=langFile?"":"none";
  if(langFile){
    missing=[];fitText(LANGS.en,langFile.f,LANGS.en,missing,"");
    $("langMsg").textContent=t("langOn",langFile.f._language)+(missing.length?". "+t("langMiss",missing.length,missing.slice(0,8).join(", ")+(missing.length>8?"…":"")):"");
  }
}

/* ---------- Fixture defaults ---------- */
// Factory channel map of the 13-channel "super mini moving head" (from its manual): [type, default, fades]
const DEF_MAP=[["pan",128,1],["tilt",128,1],["speed",128,0],["dimmer",0,1],["strobe",0,0],["red",0,1],["green",0,1],["blue",0,1],["white",0,1],["laser",0,0],["generic",0,0],["generic",128,0],["function",0,0]];
function defCh(){return DEF_MAP.map((a,i)=>({name:t("defCh")[i],type:a[0],def:a[1],fade:!!a[2]}))}
// Built-in fixture types after the moving head (names: "builtins" in the translation). Channels are [type, default, fades];
// the default 0 on strobe/function channels means "off / manual control" on these fixtures.
const DIM=["dimmer",0,1],RGB=[["red",0,1],["green",0,1],["blue",0,1]],W=["white",0,1],FX=[["strobe",0,0],["function",0,0],["speed",0,0]];
const BUILTIN=[[DIM,...RGB,...FX],[DIM,...RGB,W,...FX],RGB,[...RGB,W],[DIM]];
function builtinTypes(){
  const n=t("builtins"),T=t("types");
  return [{name:n[0],channels:defCh()},...BUILTIN.map((m,k)=>({name:n[k+1],channels:m.map(a=>({name:T[a[0]],type:a[0],def:a[1],fade:!!a[2]}))}))];
}
const MAXTYPES=20;
// Channel types of the old (pre-1.3), wrong default map – replaced automatically on load
const OLD_TYPES="pan,panfine,tilt,tiltfine,speed,dimmer,strobe,red,green,blue,white,laser,function";
// [r, g, b, w] per color button (names come from the translation)
const COLORS=[[255,0,0,0],[0,255,0,0],[0,0,255,0],[0,0,0,255],[255,180,0,0],[255,70,0,0],[160,0,255,0],[255,0,120,0],[0,255,255,0],[255,120,40,120],[255,255,255,255],[0,0,0,0]];
const OFF=11;
const FADES=[0,0.5,1,2,5];

let cfg=null,ed=null,cfgSrc="",undo=[],scenes=[],shows=[],pads=[],lit=[],pals=[],prs=[],groups=[],subs=[],subL=[],hl=null,hlHome=false,fixMap=[],fixN=0,   // cfg: the saved settings; ed: the copy edited on the Settings tab. fixMap: where each fixture was in the list at the last save (-1 = new). subs, subL: the faders and where they are (0-255). hl: the fixtures highlighted now, {f: mask, h: in the middle}
  vals=[],play=null,step=0,allGo=false,bo=false,art=false,info={};
let fx={m:{t:0,s:30,b:8,f:0,p:0,r:false,w:0},c:{t:0,b:4,f:0,p:360,r:false,w:0,c1:0xff0000,c2:255},d:{t:0,b:4,f:0,p:0,r:false,w:0}},mdim=100,mspd=100,bpm=120,fxLocal=0;   // effects, master dimmer/speed, tempo
let ws=null,pending={},lastLocal=0,fadeSel=1,editShow=null,offs=[],sel=[0],openFx=-1;

function toast(s){const e=$("toast");e.textContent=s;e.classList.add("on");clearTimeout(e._t);e._t=setTimeout(()=>e.classList.remove("on"),1800)}
// Fixture masks: bit k = fixture k. Plain numbers, as they are exact up to 53 bits; the bit operators of JavaScript stop at 32.
const MAXFIX=48,NOFIX=2**52;   // NOFIX: a mask that is not empty, but has no fixture in it
function inMask(m,k){return Math.floor((m||0)/2**k)%2===1}
function toMask(a){return [...new Set(a)].reduce((m,f)=>m+2**f,0)}
function meet(a,b){return cfg.fixtures.some((f,k)=>inMask(a,k)&&inMask(b,k))}
function uid(){return Date.now().toString(36)+Math.random().toString(36).slice(2,6)}
function esc(s){return String(s).replace(/[&<>"']/g,c=>({"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;","'":"&#39;"}[c]))}
function calcOffs(){let o=0;offs=cfg.fixtures.map(f=>{const r=o;o+=f.channels.length;return r});return o}
function total(){return cfg.fixtures.reduce((a,f)=>a+f.channels.length,0)}
function gi(f,type){const k=cfg.fixtures[f]?cfg.fixtures[f].channels.findIndex(c=>c.type===type):-1;return k<0?-1:offs[f]+k}  // global value index
function prim(){return sel.length?Math.min(...sel):0}
function defVals(){return cfg.fixtures.flatMap(f=>f.channels.map(c=>c.def))}

const later=ms=>AbortSignal.timeout?AbortSignal.timeout(ms):undefined;
// Saves run one after the other. Each one tells the firmware which data it is based on (rev), so that a phone
// with an old copy cannot overwrite what another one has saved.
let busy=0,saveQ=Promise.resolve();
function post(url,obj){return saveQ=saveQ.catch(()=>{}).then(()=>doPost(url,obj))}
async function doPost(url,obj){
  busy++;
  try{
    let r;
    try{r=await fetch(url,{method:"POST",headers:{"Content-Type":"application/json","X-BeamPad":"1",...(info.rev!==undefined&&obj!==undefined?{"X-Rev":String(info.rev)}:{})},body:obj===undefined?"":JSON.stringify(obj),signal:later(20000)})}
    catch(e){toast(t("noConn"));throw e}
    const j=await r.json().catch(()=>({ok:false}));
    if(!j.ok){
      if(r.status===409){toast(t("changedElse"));setTimeout(reload)}
      else toast(j.err==="save failed"?t("errFull"):j.err==="too big"?t("errBig"):t("error",j.err||r.status));
      throw new Error(j.err||r.status);
    }
    if(j.rev!==undefined)info.rev=j.rev;
    return j;
  }finally{busy--}
}
let loading=null;
function reload(){return loading||(loading=load().catch(()=>{}).finally(()=>loading=null))}
function edit(){ed=copyCh(cfg);fixMap=cfg.fixtures.map((f,k)=>k);fixN=fixMap.length;undo=[];if(openFx>=fixN)openFx=-1}
async function load(){
  const d=await (await fetch("/api/data",{cache:"no-store",signal:later(20000)})).json(),src=JSON.stringify(d.config);
  cfg=d.config;scenes=d.scenes;shows=d.shows;pads=d.pads||[];pals=d.pals||[];groups=d.groups||[];subs=d.subs||[];info=d;
  if((cfg.ver||1)<2){   // fix the old default channel map
    let ch=false;cfg.fixtures.forEach(f=>{if(f.channels.map(c=>c.type).join(",")===OLD_TYPES){f.channels=defCh();ch=true}});
    cfg.ver=2;
    try{await post("/api/config",cfg);if(ch)toast(t("migrated"))}catch(e){}
  }
  calcOffs();
  if(cfg.ver<3){   // before 1.18 the chase and the pulse were color effects, and "o" spread the movement over the fixtures
    const up=x=>{
      if(x.m){x.m.p=x.m.o?360:0;delete x.m.o}
      if(x.c&&x.c.t>1&&!x.d){const {t:k,b,f}=x.c;if(k===3||f&f-1){x.d={t:k-1,b,f};x.c={t:0,b:4,f:0}}}   // the chase of a single fixture is still a color effect
    };
    scenes.forEach(s=>s.fx&&up(s.fx));
    pads.forEach(p=>{if(!p.fx)return;const c=p.fx.c;if(c&&c.t===2&&!c.f&&pdLights().length>1)c.f=toMask(pdLights());up(p.fx);if(p.k==="color"&&p.fx.d){p.k="dim";delete p.fx.c}});
    cfg.ver=3;
    try{await post("/api/scenes",scenes);await post("/api/pads",pads);await post("/api/config",cfg)}catch(e){}
  }
  if(!Array.isArray(cfg.types))cfg.types=[];   // own fixture types: [{name, channels}], ignored by the firmware
  if(src!==cfgSrc||!ed){cfgSrc=src;edit()}     // unsaved edits on the Settings tab survive if only something else has changed
  await loadLang(d.lang||0);
  calcOffs();
  try{sel=JSON.parse(localStorage.dmxSel||"[0]").filter(i=>i<cfg.fixtures.length)}catch(e){sel=[0]}
  if(!sel.length)sel=[0];
  const dv=defVals();vals=dv.map((x,i)=>vals[i]??x);
  renderAll();
}

/* ---------- WebSocket ---------- */
let heard=0,retry=null,late=null;   // heard: when the last message came
function connect(){
  clearTimeout(retry);
  const old=ws,w=ws=new WebSocket(`ws://${location.host}/ws`);heard=Date.now();
  if(old)old.close();   // only the newest connection counts
  w.onopen=()=>{if(w===ws)$("dot").classList.add("on")};
  w.onclose=()=>{if(w!==ws)return;$("dot").classList.remove("on");clearTimeout(retry);retry=setTimeout(connect,1500)};
  w.onerror=()=>w.close();
  w.onmessage=e=>{if(w!==ws)return;heard=Date.now();$("dot").classList.add("on");onState(JSON.parse(e.data))};
}
function onState(m){
  if(m.t!=="state")return;
  if(m.rev!==undefined&&m.rev!==info.rev&&!busy&&!(info.rev>m.rev&&info.rev-m.rev<1000))reload();   // another phone saved something, or the ESP32 restarted
  const pChanged=m.play!==play||m.step!==step||!!m.go!==allGo,now=Date.now();
  play=m.play;step=m.step??0;allGo=!!m.go;bo=m.bo;art=m.art&&(m.src||"Art-Net");
  if(JSON.stringify(m.hl||null)!==JSON.stringify(hl)){if(m.hl&&!hl)hlHome=m.hl.h;hl=m.hl||null;renderHl();updLive()}
  subL=m.sm||[];updSubs();
  if(now-lastLocal<=500||now-fxLocal<=500){clearTimeout(late);late=setTimeout(()=>send({c:"state"}),600)}   // skipped below, so ask again
  if(now-lastLocal>500&&m.v.length===total()){vals=m.v;updLive()}
  if(m.fx&&now-fxLocal>500){const same=JSON.stringify([fx,mdim,mspd,bpm])===JSON.stringify([m.fx,m.md,m.ms,m.bpm]);fx=m.fx;mdim=m.md;mspd=m.ms;bpm=m.bpm;if(!same)renderFx()}
  lit=m.lit||[];updPads();
  if(JSON.stringify(m.pr||[])!==JSON.stringify(prs)){prs=m.pr||[];renderPals()}
  updStatus();
  if(pChanged)renderShows();
}
// A connection can die without a word (WiFi gone, phone slept): ask when it is quiet, reconnect if there is no answer
setInterval(()=>{
  if(!ws||document.hidden||ws.readyState>1||$("upB").disabled)return;
  const quiet=Date.now()-heard;
  if(quiet>7000){$("dot").classList.remove("on");connect()}else if(quiet>2500)send({c:"state"});
},1000);
function send(o){if(ws&&ws.readyState===1)ws.send(JSON.stringify(o))}
function setG(i,v){if(i<0)return;vals[i]=v;pending[i]=v;lastLocal=Date.now()}
setInterval(()=>{if(Object.keys(pending).length){send({c:"set",v:pending});pending={}}},40);
document.addEventListener("visibilitychange",()=>{if(document.hidden||!ws)return;if(ws.readyState>1)connect();else{heard=Math.max(heard,Date.now()-4000);send({c:"state"})}});

/* ---------- Status ---------- */
function updStatus(){
  $("bo").classList.toggle("on",bo);
  $("artB").classList.toggle("on",!!art);if(art)$("artB").textContent=t("artnetActive",art);
  const sh=shows.find(s=>s.id===play);
  $("stopB").style.display=sh||fx.m.t||fx.c.t||fx.d.t?"":"none";
  const act=[fx.m.t&&t("moveNames")[fx.m.t-1],fx.c.t&&t("colorFxNames")[fx.c.t-1],fx.d.t&&t("dimFxNames")[fx.d.t-1],mdim!==100&&t("dimAt",mdim),mspd!==100&&t("speedAt",mspd),...subs.map((u,k)=>(u.k==="scene"?subL[k]&&subScene(u):subL[k]<255)&&t("subAt",u.name,pct(subL[k])))].filter(Boolean);
  $("fxB").classList.toggle("on",act.length>0);$("fxB").textContent=t("fxOn",act.join(" · "));
  $("playB").classList.toggle("on",!!sh);
  if(sh){const st=sh.steps[step];const sc=st&&scenes.find(x=>x.id===st.scene);$("playB").textContent=t(sc?"playingScene":"playing",sh.name,step+1,sh.steps.length,sc&&sc.name)}
  const cue=!!sh&&(allGo||hasGo(sh));$("cueB").classList.toggle("on",cue);
  if(cue){
    const ok=x=>stepScene(x),i=sh.steps.findIndex((x,k)=>k>step&&ok(x)),n=i>=0?sh.steps[i]:sh.loop?sh.steps.find(ok):null;   // like the firmware: steps without a scene are left out
    $("cueNx").textContent=n?t("cueNext",stepScene(n).name):t("cueEnd");$("cueBk").disabled=!sh.steps.some((x,k)=>k<step&&ok(x));
    $("cueGo").classList.toggle("wait",allGo||!!(sh.steps[step]||{}).go);   // green: waits for the button; otherwise it goes on by itself, too
  }
}
function hasGo(sh){return sh.steps.some(s=>s.go)}
function stepScene(st){return scenes.find(x=>x.id===st.scene)}
function lostSteps(sh){return sh.steps.filter(s=>!stepScene(s)).length}   // their scene was deleted
$("cueGo").onclick=()=>send({c:"go"});
$("cueBk").onclick=()=>send({c:"back"});
$("bo").onclick=()=>send({c:"blackout",on:!bo});
$("stopB").onclick=()=>{send({c:"stop"});fxLocal=0};

/* ---------- Highlight and Locate (the firmware only changes the output, so switching it off brings everything back) ---------- */
function setHl(home){hlHome=home;flush();hl={f:toMask(sel),h:home};send({c:"hl",...hl});renderHl();updLive()}
function endHl(){hl=null;send({c:"hl",f:0});renderHl();updLive()}
function renderHl(){
  if(!cfg)return;
  $("hlB").classList.toggle("on",!!hl&&!hlHome);$("hlL").classList.toggle("on",!!hl&&hlHome);
  $("hlPrev").style.display=$("hlNext").style.display=hl&&cfg.fixtures.length>1?"":"none";
  $("hlM").classList.toggle("on",!!hl);if(hl){const n=cfg.fixtures.filter((f,k)=>inMask(hl.f,k)).length;$("hlT").textContent=n===cfg.fixtures.length&&n>1?t("hlAll"):t(n>4?"hlMany":"hlOn",n>4?n:fixNames(hl.f))}
}
$("hlB").onclick=()=>hl&&!hlHome?endHl():setHl(false);
$("hlL").onclick=()=>hl&&hlHome&&hl.h?endHl():setHl(true);
$("hlOff").onclick=endHl;
// The previous or the next fixture alone
function hlStep(d){const n=cfg.fixtures.length;sel=[((d>0?Math.max(...sel):prim())+d+n)%n];selChanged()}
$("hlPrev").onclick=()=>hlStep(-1);$("hlNext").onclick=()=>hlStep(1);
// The heads stand in the middle because of Locate: from now on they are aimed from there
function aimFromHome(){if(hl&&hl.h){hl.h=false;applyFan(.5,.5,0,0)}}

/* ---------- Live ---------- */
function anySel(type){return sel.some(f=>gi(f,type)>=0)}
function renderLive(){
  const multi=cfg.fixtures.length>1;
  $("fxChips").style.display=multi?"":"none";
  if(multi)$("fxChips").innerHTML=`<button data-all="1" class="${sel.length===cfg.fixtures.length?"on":""}">${t("all")}</button>`+groups.map((g,k)=>`<button data-g="${k}" class="g ${g.f===toMask(sel)?"on":""}">${esc(g.name)}</button>`).join("")+cfg.fixtures.map((f,k)=>`<button data-f="${k}" class="${sel.includes(k)?"on":""}">${esc(f.name||t("fixture")+" "+(k+1))}</button>`).join("")+`<button data-gnew="1" class="g">＋ ${t("grpNew")}</button>`+(groups.length?`<button data-gman="1" class="g">⋯</button>`:"");
  const p=prim();
  $("xyCard").style.display=mvSel().length?"":"none";$("fanF").style.display=mvSel().length>1?"":"none";
  $("gradF").style.display=rgbSel().length>1?"":"none";
  $("dimCard").style.display=anySel("dimmer")?"":"none";
  $("colCard").style.display=["red","green","blue","white","laser"].some(anySel)?"":"none";
  $("colors").innerHTML=(["red","green","blue","white"].some(anySel)?COLORS:[]).map((c,k)=>`<button data-k="${k}" style="background:${k==OFF?"#333":`rgb(${Math.min(255,c[0]+c[3])},${Math.min(255,c[1]+c[3])},${Math.min(255,c[2]+c[3])})`};${k==OFF?"color:#fff":""}">${t("colorNames")[k]}</button>`).join("")+
    (anySel("laser")?`<button class="laser" id="laserB">${t("types").laser}</button>`:"");
  renderPals();
  const f=cfg.fixtures[p];
  $("sliders").innerHTML=`<p class="mut" style="margin:0">${esc(f.name)}${sel.length>1?" "+t("sameOthers",sel.length-1):""}</p>`+
    f.channels.map((c,i)=>`<div class="sl"><label>${i+1}. ${esc(c.name)} <i>DMX ${f.start+i}</i></label><output id="o${i}"></output><input type="range" min="0" max="255" data-i="${i}" id="s${i}"></div>`).join("");
  updLive();
}
// global indexes in all selected fixtures that correspond to channel i of the primary fixture
function mapTargets(i){
  const p=prim(),c=cfg.fixtures[p].channels[i];
  return sel.map(f=>{
    const ch=cfg.fixtures[f].channels;
    if(ch[i]&&ch[i].type===c.type)return offs[f]+i;
    return c.type!=="generic"?gi(f,c.type):-1;
  }).filter(x=>x>=0);
}
function ptOf(f){
  const ip=gi(f,"pan"),it=gi(f,"tilt"),pf=gi(f,"panfine"),tf=gi(f,"tiltfine");
  return [(vals[ip]*256+(pf>=0?vals[pf]:0))/65535,(vals[it]*256+(tf>=0?vals[tf]:0))/65535];
}
function limits(f){return [f.panMin??0,f.panMax??255,f.tiltMin??0,f.tiltMax??255]}   // as shown on the pad
function lasers(){return sel.map(f=>gi(f,"laser")).filter(i=>i>=0)}
function laserOn(){return lasers().some(i=>vals[i]>0)}
function updLive(){
  if(!cfg)return;
  const p=prim(),o=offs[p];
  cfg.fixtures[p].channels.forEach((c,i)=>{const s=$("s"+i);if(!s)return;if(document.activeElement!==s)s.value=vals[o+i]??0;$("o"+i).textContent=vals[o+i]??0});
  const d=sel.map(f=>gi(f,"dimmer")).find(x=>x>=0);if(d!==undefined&&!dragDim)$("dimS").value=vals[d]??0;
  const lb=$("laserB");if(lb){const on=laserOn();lb.classList.toggle("on",on);lb.setAttribute("aria-pressed",on)}
  if(mvSel().length&&!dragXY){const f=hl&&hl.h?{x:.5,y:.5,p:0,t:0}:getFan();placeDot(f.x,f.y);showFan(f)}
  const h=heads()[0],q=h!==undefined&&limits(cfg.fixtures[h]),z=$("xyz").style;   // the area the first selected head can reach
  z.display=q&&q.some((v,i)=>v!==(i&1)*255)?"":"none";
  if(q){z.left=q[0]/2.55+"%";z.width=(q[1]-q[0])/2.55+"%";z.top=q[2]/2.55+"%";z.height=(q[3]-q[2])/2.55+"%"}
}
function pickChip(e){
  const d=e.target.dataset;
  if(d.all)sel=sel.length===cfg.fixtures.length?[0]:cfg.fixtures.map((f,k)=>k);
  else if(d.f!==undefined){const k=+d.f;sel=sel.includes(k)?sel.filter(x=>x!==k):[...sel,k];if(!sel.length)sel=[k]}
  else if(d.g!==undefined)sel=cfg.fixtures.map((f,k)=>k).filter(k=>inMask(groups[d.g].f,k));
  else if(d.gnew)return newGroup();
  else if(d.gman)return openPals("group");
  else return;
  if(!sel.length)sel=[0];
  selChanged();
}
function selChanged(){localStorage.dmxSel=JSON.stringify(sel);renderLive();renderFx();if(hl)setHl(hlHome)}
$("fxChips").addEventListener("click",pickChip);$("fxChips2").addEventListener("click",pickChip);
$("sliders").addEventListener("input",e=>{const i=+e.target.dataset.i;if(isNaN(i))return;mapTargets(i).forEach(g=>setG(g,+e.target.value));$("o"+i).textContent=e.target.value;updLive()});
let dragDim=false;
$("dimS").addEventListener("input",e=>{dragDim=true;const v=+e.target.value;sel.forEach(f=>{
  setG(gi(f,"dimmer"),v);
  // if no color is set yet, start with white (or RGB) so the dimmer gives light right away
  const cs=["red","green","blue","white"].map(x=>gi(f,x)).filter(i=>i>=0);
  if(v>0&&cs.length&&cs.every(i=>!vals[i])){const w=gi(f,"white");if(w>=0)setG(w,255);else cs.forEach(i=>setG(i,255))}
});updLive()});
$("dimS").addEventListener("change",()=>dragDim=false);
$("colors").addEventListener("click",e=>{
  if(e.target.id==="laserB"){const v=laserOn()?0:255;lasers().forEach(i=>setG(i,v));updLive();return}
  const k=e.target.dataset.k;if(k===undefined)return;const c=COLORS[k];
  sel.forEach(f=>{
    ["red","green","blue","white"].forEach((x,j)=>setG(gi(f,x),c[j]));
    if(k==OFF)setG(gi(f,"laser"),0);   // "Off" also turns the laser off; the other colors leave it alone
    const d=gi(f,"dimmer");if(d>=0&&vals[d]===0&&k!=OFF)setG(d,255);
  });
  updLive();
});

/* XY pad */
let dragXY=false,xyStart=null;
function placeDot(p,q){$("xyd").style.left=(p*100)+"%";$("xyd").style.top=(q*100)+"%";$("xyl").textContent=`Pan ${Math.round(p*255)}  ·  Tilt ${Math.round(q*255)}`}
/* Fan: the selected heads spread evenly around the point on the pad, in the order of the fixture list.
   p/t = how far the two outermost ones turn away (degrees). Only the resulting pan/tilt values are stored, so scenes and
   position palettes keep it; getFan() works it out again from the values. */
let fan={key:""};
const clamp1=x=>Math.max(0,Math.min(1,x)),fanK=(i,n)=>n>1?2*i/(n-1)-1:0;
function heads(){return mvSel().sort((a,b)=>a-b)}
function fanDeg(f,j){return j?cfg.fixtures[f].tiltDeg||180:cfg.fixtures[f].panDeg||450}
function getFan(){
  const h=heads(),pts=h.map(ptOf),key=JSON.stringify([h,pts]),n=h.length;
  if(fan.key===key)return fan;
  const solve=j=>{
    const a=pts[0][j],z=pts[n-1][j],da=fanDeg(h[0],j),dz=fanDeg(h[n-1],j);
    const d=n>1?(z-a)/(1/da+1/dz):0,c=a+d/da;
    return Math.abs(d)<=91&&pts.every((p,i)=>Math.abs(p[j]-c-fanK(i,n)*d/fanDeg(h[i],j))<.007)?[c,Math.round(d)]:[a,0];   // not evenly spread: no fan
  };
  const [x,p]=solve(0),[y,t]=solve(1);
  return fan={key,x,y,p,t};
}
function showFan(f){
  for(const [s,o,v] of [["fanP","fanPO",f.p],["fanT","fanTO",f.t]]){if(document.activeElement!==$(s)||+$(s).value!==v)$(s).value=v;$(o).textContent=v?`±${Math.abs(v)}°`:"0°"}
}
function applyFan(x,y,p,t){
  const h=heads();if(!h.length)return;x=clamp1(x);y=clamp1(y);
  h.forEach((f,i)=>{
    const k=fanK(i,h.length),P=Math.round(clamp1(x+k*p/fanDeg(f,0))*65535),T=Math.round(clamp1(y+k*t/fanDeg(f,1))*65535);
    setG(gi(f,"pan"),P>>8);setG(gi(f,"panfine"),P&255);setG(gi(f,"tilt"),T>>8);setG(gi(f,"tiltfine"),T&255);
  });
  fan={key:JSON.stringify([h,h.map(ptOf)]),x,y,p,t};
}
[["fanP",0],["fanT",1]].forEach(([id,j])=>$(id).addEventListener("input",e=>{
  let v=+e.target.value;if(Math.abs(v)<4)v=0;   // snaps to "no fan"
  aimFromHome();const f=getFan();applyFan(f.x,f.y,j?f.p:v,j?v:f.t);updLive();
}));
function setPT(p,q){
  p=clamp1(p);q=clamp1(q);
  const f=getFan();applyFan(p,q,f.p,f.t);
  placeDot(p,q);
  const o=offs[prim()];
  cfg.fixtures[prim()].channels.forEach((c,i)=>{if(/^(pan|tilt)/.test(c.type)){const s=$("s"+i);if(s){s.value=vals[o+i];$("o"+i).textContent=vals[o+i]}}});
}
const xy=$("xy");
xy.addEventListener("pointerdown",e=>{
  dragXY=true;xy.setPointerCapture(e.pointerId);aimFromHome();
  const r=xy.getBoundingClientRect(),{x:p,y:q}=getFan();
  xyStart={x:e.clientX,y:e.clientY,p,t:q,w:r.width,h:r.height,l:r.left,tp:r.top};
  if(!$("fine").checked)setPT((e.clientX-r.left)/r.width,(e.clientY-r.top)/r.height);
});
xy.addEventListener("pointermove",e=>{
  if(!dragXY)return;const s=xyStart;
  if($("fine").checked)setPT(s.p+(e.clientX-s.x)/s.w/8,s.t+(e.clientY-s.y)/s.h/8);   // fine mode: relative, 8x slower
  else setPT((e.clientX-s.l)/s.w,(e.clientY-s.tp)/s.h);
});
["pointerup","pointercancel"].forEach(ev=>xy.addEventListener(ev,()=>{dragXY=false;lastLocal=Date.now()}));
$("center").onclick=()=>{aimFromHome();setPT(.5,.5)};
$("defs").onclick=()=>{send({c:"defaults"});lastLocal=0;fxLocal=0};
$("saveScene").onclick=async()=>{
  const n=prompt(t("sceneName"),`${t("scene")} ${scenes.length+1}`);if(!n)return;
  const s={id:uid(),name:n};capture(s);const a=[...scenes,s];
  await post("/api/scenes",a);scenes=a;renderScenes();
  const f=pals.filter(p=>(s.pr||[]).flat().includes(p.id)).map(p=>p.name);
  toast(f.length?t("sceneFollows",f.join(", ")):t("sceneSaved"));
};
// The current state into scene s; "pr" = the palettes in use, per fixture: [position, color, gobo, focus, prism, extra]
function capture(s){s.v=snapshot();s.fx=copyCh(fx);if(prs.flat().some(Boolean))s.pr=copyCh(prs);else delete s.pr}
function snapshot(){return cfg.fixtures.map((f,fi)=>f.channels.map((c,i)=>vals[offs[fi]+i]??0))}

/* ---------- Color fan: an even run of hues over the selected fixtures ---------- */
const GRADS=[["#ff0000","#0000ff"],["#ffc800","#ff0050"],["#00ff40","#0060ff"],["#00ffff","#ff00c0"],["#ff0000",null]];   // null: all the way around the color circle
function rgbSel(){return sel.filter(hasRgb).sort((a,b)=>a-b)}
function toHsv(h){const n=parseInt(h.slice(1),16),[r,g,b]=[n>>16,n>>8&255,n&255].map(x=>x/255),M=Math.max(r,g,b),d=M-Math.min(r,g,b);return [d?((M===r?(g-b)/d:M===g?(b-r)/d+2:(r-g)/d+4)+6)%6:-1,M?d/M:0,M]}
function fromHsv(h,s,v){return [5,3,1].map(n=>{const k=(n+h)%6;return Math.round(255*(v-v*s*Math.max(0,Math.min(k,4-k,1))))})}
function gradAt(a,b,i,n){   // color i of n
  const A=toHsv(a);if(b===null)return fromHsv(6*i/n,1,1);
  const B=toHsv(b),k=n>1?i/(n-1):0;if(A[0]<0)A[0]=Math.max(B[0],0);if(B[0]<0)B[0]=A[0];
  const d=((B[0]-A[0]+9)%6)-3;   // the shorter way around
  return fromHsv((A[0]+d*k+6)%6,A[1]+(B[1]-A[1])*k,A[2]+(B[2]-A[2])*k);
}
$("grads").innerHTML=GRADS.map((g,k)=>`<button data-k="${k}" style="background:linear-gradient(90deg,${[0,1,2,3,4,5,6].map(i=>`rgb(${gradAt(...g,i,7)})`).join()})"></button>`).join("");
function colorFan(a,b){
  const s=rgbSel();
  s.forEach((f,i)=>{
    const c=gradAt(a,b,i,s.length);["red","green","blue"].forEach((x,j)=>setG(gi(f,x),c[j]));["white","amber","uv"].forEach(x=>setG(gi(f,x),0));
    const d=gi(f,"dimmer");if(d>=0&&!vals[d])setG(d,255);
  });
  endHiding();updLive();
}
$("grads").addEventListener("click",e=>{const k=e.target.dataset.k;if(k!==undefined)colorFan(...GRADS[k])});
$("grGo").onclick=()=>colorFan($("grA").value,$("grB").value);

/* ---------- Fixture groups: {id, name, f: fixture mask}, stored by the firmware but only used here ---------- */
async function saveGroups(a){await post("/api/groups",a);groups=a;renderLive();renderFx()}
async function newGroup(){
  if(groups.length>=20)return toast(t("maxGrp"));
  if(sel.length<2)return toast(t("grpTwo"));
  const n=(prompt(t("grpName"),`${t("grpNew")} ${groups.length+1}`)||"").trim();if(!n)return;
  await saveGroups([...groups,{id:uid(),name:n,f:toMask(sel)}]);
}
function fixNames(m){return cfg.fixtures.filter((f,k)=>inMask(m,k)).map(f=>f.name).join(", ")}
async function groupAction(a,id){
  const g=groups.find(x=>x.id===id),put=o=>saveGroups(groups.map(x=>x.id===id?{...x,...o}:x));
  if(a==="ren"){const n=(prompt(t("newName"),g.name)||"").trim();if(!n)return;await put({name:n})}
  else if(a==="up"){if(sel.length<2)return toast(t("grpTwo"));if(!confirm(t("grpUp",g.name)))return;await put({f:toMask(sel)})}
  else if(a==="del"){if(!confirm(t("grpDel",g.name)))return;await saveGroups(groups.filter(x=>x.id!==id));if(!groups.length)closePals()}
  renderPalList();
}
/* Scenes, palettes, pads and groups refer to fixtures by their place in the list. After fixtures were deleted, map[old place] = new place or -1. */
async function remapFixtures(map){
  const list=a=>{const r=[];(a||[]).forEach((x,k)=>{if(map[k]>=0)r[map[k]]=x});for(let i=0;i<r.length;i++)r[i]??=null;return r};
  const mask=m=>map.reduce((r,n,k)=>n>=0&&inMask(m,k)?r+2**n:r,0),only=m=>m?mask(m)||NOFIX:0;   // 0 means "all" in pads, so an emptied one points at no fixture
  const stopEmpty=x=>{for(const l of Object.values(x))if(!l.f)l.t=0};
  const sc=copyCh(scenes),pl=copyCh(pals),pd=copyCh(pads);
  sc.forEach(s=>{s.v=list(s.v).map(x=>x||[]);if(s.pr)s.pr=list(s.pr).map(x=>x||["",""]);if(s.fx){s.fx.m.f=mask(s.fx.m.f);for(const x of ["c","d"])if(s.fx[x])s.fx[x].f=mask(s.fx[x].f);stopEmpty(s.fx)}});
  pl.forEach(p=>{
    if(p.k==="color")return;
    // a deleted fixture leaves its gobo (focus...) values to one with the same channel types that has none of its own
    if(p.k!=="pos")map.forEach((n,k)=>{if(n>=0||!p.v[k])return;const h=map.findIndex((m,i)=>m>=0&&!(p.v[i]||[]).length&&model(i)===model(k));if(h>=0)p.v[h]=p.v[k]});
    p.v=list(p.v);
  });
  pd.forEach(p=>{if(p.f)p.f=only(p.f);if(p.fx)for(const x of Object.values(p.fx))x.f=only(x.f)});
  const sb=subs.map(u=>u.f?{...u,f:only(u.f)}:u);
  const gr=groups.map(g=>({...g,f:mask(g.f)})).filter(g=>g.f);
  const put=async(url,now,old,set)=>{await post(url,now);set(now);undo.push(async()=>{await post(url,old);set(old)})};
  await put("/api/scenes",sc,scenes,x=>scenes=x);await put("/api/palettes",pl,pals,x=>pals=x);await put("/api/pads",pd,pads,x=>pads=x);await put("/api/groups",gr,groups,x=>groups=x);await put("/api/subs",sb,subs,x=>subs=x);
  const f=copyCh(fx);f.m.f=mask(f.m.f);f.c.f=mask(f.c.f);f.d.f=mask(f.d.f);stopEmpty(f);return f;   // the running effects, to be set once the new settings are in
}
// Puts back the lists if the settings could not be saved after them; what fails now is tried again before the next save
async function rollback(){while(undo.length){await undo[undo.length-1]();undo.pop()}}

/* ---------- Palettes: saved parts of the light, "k" is one of PARTS; format in the firmware's parsePals ---------- */
const PAL_TYPES=["red","green","blue","white","amber","uv","color"];
const PARTS=["pos","color","gobo","focus","prism","extra"],MAXPALS=128;   // a scene's "pr" has one place for each, per fixture
const PART_TYPES={gobo:["gobo","goborot"],focus:["focus","zoom","iris"],prism:["prism","prismrot","frost"],extra:["strobe","function","generic"]},BEAM=Object.keys(PART_TYPES);
const palTitle=k=>k==="pos"?t("palPos"):k==="color"?t("palCol"):t("palMore")[k][0],palNewT=k=>k==="pos"?t("palNewPos"):k==="color"?t("palNewCol"):t("palMore")[k][1];
function partCh(f,k){const r=[];cfg.fixtures[f].channels.forEach((c,i)=>{if(PART_TYPES[k].includes(c.type))r.push(offs[f]+i)});return r}   // the channels of fixture f that such a palette sets
const model=f=>cfg.fixtures[f].channels.map(c=>c.type).join();
// The palette's values for fixture f: its own, or those of a fixture with the same channel types (as palVals in the firmware)
function palVals(p,f){
  const n=partCh(f,p.k).length,fits=x=>x&&x.length===n;if(!n)return null;
  if(fits(p.v[f]))return p.v[f];
  const m=model(f);return p.v.find((x,j)=>j<cfg.fixtures.length&&fits(x)&&model(j)===m)||null;
}
function palFix(p){return cfg.fixtures.map((f,k)=>k).filter(f=>p.k==="color"?PAL_TYPES.some(x=>gi(f,x)>=0):p.k==="pos"?p.v[f]&&gi(f,"pan")>=0&&gi(f,"tilt")>=0:palVals(p,f))}
function palRgb(p){const v=p.v,w=v.white||0;return `rgb(${["red","green","blue"].map((x,i)=>Math.min(255,(v[x]||0)+w+Math.round((v.amber||0)*[1,.6,0][i])+Math.round((v.uv||0)*[.4,0,1][i]))).join()})`}
function renderPals(){
  if(!cfg)return;
  const row=(id,k,j)=>{
    const own=pals.filter(p=>p.k===k);
    $(id).innerHTML=own.map(p=>{const f=palFix(p).filter(x=>sel.includes(x)),on=f.length&&f.every(x=>prs[x]&&prs[x][j]===p.id);
      return `<button data-p="${esc(p.id)}" class="${on?"on":""}" ${f.length?"":"disabled"}>${k==="color"?`<i style="background:${palRgb(p)}"></i>`:""}${esc(p.name)}</button>`}).join("")+
      `<button data-new="${k}">＋ ${palNewT(k)}</button>`+(own.length?`<button data-man="${k}">⋯</button>`:"");
  };
  row("posChips","pos",0);row("colChips","color",1);
  $("colPals").style.display=PAL_TYPES.some(anySel)?"":"none";
  const b=BEAM.filter(k=>sel.some(f=>partCh(f,k).length));$("beamCard").style.display=b.length?"":"none";
  $("beamPals").innerHTML=b.map(k=>`<div class="sub">${palTitle(k)}</div><div class="chips" id="${k}Chips"></div>`).join("");
  b.forEach(k=>row(k+"Chips",k,PARTS.indexOf(k)));
}
// What is set now on the selected fixtures; null if there is nothing to save
function palNow(k,old){
  if(k==="pos"){
    const a=cfg.fixtures.map((f,i)=>sel.includes(i)&&gi(i,"pan")>=0&&gi(i,"tilt")>=0?["pan","tilt"].map(x=>{const h=gi(i,x),l=gi(i,x+"fine");return vals[h]*256+(l>=0?vals[l]:0)}):old&&old[i]||null);
    return a.some(Boolean)?a:null;
  }
  if(k!=="color"){
    const a=cfg.fixtures.map((f,i)=>{const c=partCh(i,k);return sel.includes(i)&&c.length?c.map(x=>vals[x]):old&&old[i]||null});
    return sel.some(f=>a[f])?a:null;
  }
  const f=sel.find(i=>PAL_TYPES.some(x=>gi(i,x)>=0));if(f===undefined)return null;
  const v={};PAL_TYPES.forEach(x=>{const i=gi(f,x);if(i>=0)v[x]=vals[i]});
  return Object.values(v).some(Boolean)?v:null;
}
function flush(){if(Object.keys(pending).length){send({c:"set",v:pending});pending={}}}
function usePal(id,mask){flush();lastLocal=fxLocal=0;send({c:"pal",id,f:mask})}
async function savePals(a){await post("/api/palettes",a);pals=a;renderPals();renderScenes();renderPads()}
async function newPal(k){
  if(pals.length>=MAXPALS)return toast(t("maxPals",MAXPALS));
  if(k==="pos"?!mvSel().length:k==="color"&&!PAL_TYPES.some(anySel))return toast(t("palNoSel"));
  const v=palNow(k);if(!v)return toast(t(k==="color"?"palNoColor":"palNoSel"));
  const n=(prompt(t("palName"),`${palNewT(k)} ${pals.filter(p=>p.k===k).length+1}`)||"").trim();if(!n)return;
  const p={id:uid(),name:n,k,v};await savePals([...pals,p]);usePal(p.id,toMask(sel));toast(t("palSaved",n));
}
function palClick(e){
  const d=e.target.dataset;
  if(d.p)usePal(d.p,toMask(sel));else if(d.new)newPal(d.new);
  else if(d.man)openPals(d.man);
}
["posChips","colChips","beamPals"].forEach(id=>$(id).addEventListener("click",palClick));
let plKind="pos";   // the list open in the sheet: one of PARTS, or group
function openPals(k){plKind=k;renderPalList();$("plSheet").classList.add("on");$("plSheet").firstElementChild.scrollTop=0}
const palScenes=id=>scenes.filter(s=>(s.pr||[]).flat().includes(id));
function renderPalList(){
  const gr=plKind==="group";
  $("plTitle").textContent=gr?t("grpTitle"):palTitle(plKind);$("plHelp").textContent=t(gr?"grpHelp":"palHelp");
  $("plList").innerHTML=(gr?groups:pals.filter(p=>p.k===plKind)).map(p=>`<div class="li" data-id="${esc(p.id)}"><div class="grow" style="min-width:0;overflow-wrap:anywhere"><b>${esc(p.name)}</b><div class="mut">${gr?esc(fixNames(p.f)):t("usedScenes",palScenes(p.id).length)+", "+t("usedPads",pads.filter(x=>x.ref===p.id).length)}</div></div>
    <button class="b s" data-a="up">${t("palUpdate")}</button><button class="b s" data-a="ren">✎</button><button class="b s d" data-a="del">✕</button></div>`).join("");
}
function closePals(){$("plSheet").classList.remove("on")}
$("plClose").onclick=closePals;$("plSheet").addEventListener("click",e=>{if(e.target===$("plSheet"))closePals()});
$("plList").addEventListener("click",async e=>{
  const a=e.target.dataset.a;if(!a)return;const id=e.target.closest(".li").dataset.id;
  if(plKind==="group")return groupAction(a,id);
  const p=pals.find(x=>x.id===id),put=o=>savePals(pals.map(x=>x.id===id?{...x,...o}:x));
  if(a==="ren"){const n=(prompt(t("newName"),p.name)||"").trim();if(!n)return;await put({name:n})}
  else if(a==="up"){
    if(p.k==="pos"&&!mvSel().length)return toast(t("palNoSel"));
    const v=palNow(p.k,p.v);if(!v)return toast(t(p.k==="color"?"palNoColor":"palNoSel"));
    if(!confirm(t("palConfirmUp",p.name)))return;
    const j=PARTS.indexOf(p.k),on=prs.map((r,f)=>r[j]===id?f:-1).filter(f=>f>=0);   // fixtures using it now follow at once
    await put({v});usePal(id,toMask([...new Set([...sel,...on])]));toast(t("palSaved",p.name));
  }else if(a==="del"){
    if(!confirm(t("palConfirmDel",p.name)))return;
    if(palScenes(id).length){const s=copyCh(scenes);s.forEach(x=>unlinkPal(x,p));await post("/api/scenes",s);scenes=s}
    await savePals(pals.filter(x=>x.id!==id));if(!pals.some(x=>x.k===plKind))closePals();
  }
  renderPalList();
});
// Writes the palette's values into the scene, so it looks the same without the palette (same rules as palValues in the firmware)
function unlinkPal(s,p){
  const j=PARTS.indexOf(p.k),ok=palFix(p);
  (s.pr||[]).forEach((r,f)=>{
    if(r[j]!==p.id)return;r[j]="";if(!ok.includes(f))return;
    const ch=cfg.fixtures[f].channels,v=s.v[f]||(s.v[f]=ch.map(c=>c.def)),set=(x,y)=>{const i=gi(f,x);if(i>=0)v[i-offs[f]]=y};
    if(j>1){const w=palVals(p,f);partCh(f,p.k).forEach((c,i)=>v[c-offs[f]]=w[i]);return}
    if(j===0){set("pan",p.v[f][0]>>8);set("panfine",p.v[f][0]&255);set("tilt",p.v[f][1]>>8);set("tiltfine",p.v[f][1]&255);return}
    const add=gi(f,"white")>=0?0:p.v.white||0;
    PAL_TYPES.forEach((x,i)=>{if(x!=="color")set(x,Math.min(255,(p.v[x]||0)+(i<3?add:0)));else if(p.v[x]!==undefined)set(x,p.v[x])});
  });
  if(s.pr&&!s.pr.flat().some(Boolean))delete s.pr;
}

/* ---------- Effects, master, tempo (state lives in the firmware; keys as in its readFx) ---------- */
const MV_PATH=["M22 4a11 11 0 1 0 .1 0","M22 15C12 0 4 6 4 15s8 15 18 0 18-9 18 0-8 15-18 0","M3 15q4.8-20 9.5 0t9.5 0 9.5 0 9.5 0","M5 15h34M11 9l-6 6 6 6M33 9l6 6-6 6","M5 23L15 6L22 24L31 11L39 20M5 23h.1M15 6h.1M22 24h.1M31 11h.1M39 20h.1","M22 4L36 26H8Z","M11 4H33V26H11Z","M4 15a18 9 0 1 0 36 0a18 9 0 1 0-36 0"];
const CX_BG=["linear-gradient(90deg,#f33,#fd0,#3d5,#0cf,#55f,#e3e)","linear-gradient(90deg,#f00 16.6%,#fb0 0 33.3%,#0f0 0 50%,#0ff 0 66.6%,#00f 0 83.3%,#a0f 0)","linear-gradient(90deg,#0cf 25%,#f3a 0 50%,#fd0 0 75%,#62f 0)",""];
const DX_BG=["linear-gradient(90deg,#fff 25%,#444 25% 50%,#fff 50% 75%,#444 75%)","radial-gradient(circle,#fff,#444 75%)","linear-gradient(90deg,#444,#fff,#444,#fff,#444)"];
const MV_BEATS=[32,16,8,4,2],CX_BEATS=[16,8,4,2,1];
function hasRgb(f){return ["red","green","blue"].every(x=>gi(f,x)>=0)}
function mvSel(){return sel.filter(f=>gi(f,"pan")>=0&&gi(f,"tilt")>=0)}
function lightSel(){return sel.filter(f=>["dimmer","red","green","blue","white","amber","uv"].some(x=>gi(f,x)>=0))}
// Which settings an effect of type k has in layer l (m = movement, c = color, d = brightness) on n fixtures. The wave always runs along them.
function hasPhase(l,k,n){return n>1&&(l==="m"?k!==3:l==="c"?k<3:k===2)}
function hasRev(l,k,n){return l==="m"?k!==5&&(k!==4||n>1):l==="c"?k<3:n>1}
function hasOrder(l,n){return n>(l==="m"?1:2)}   // movement: with two, the second one can move in mirror image
const orderOpts=()=>t("orders").map((x,i)=>`<option value="${i}">${x}</option>`).join("");
function cxSel(){return lightSel().filter(hasRgb)}
const LAYERS=[["c","cx",CX_BG,"colorFxNames","cxBeats",cxSel],["d","dx",DX_BG,"dimFxNames","dxBeats",lightSel]];
const hex=n=>"#"+n.toString(16).padStart(6,"0"),unhex=h=>parseInt(h.slice(1),16);
const phaseText=p=>p+"°";
function setFx(o){for(const k in o)Object.assign(fx[k],o[k]);fxLocal=Date.now();send({c:"fx",fx:o});renderFx();updStatus()}
function mvBeatsL(k){return t(k===5?"mvBeatsR":"mvBeats")}
function secs(b){return (b*60/bpm*100/mspd).toFixed(1)+" "+t("sec")}
function renderFx(){
  if(!cfg)return;
  const multi=cfg.fixtures.length>1,set=(id,v)=>{if(!$(id)._drag)$(id).value=v};
  $("fxChips2").style.display=multi?"":"none";$("fxChips2").innerHTML=multi?$("fxChips").innerHTML:"";
  set("mdS",mdim);set("msS",mspd);set("mvS",fx.m.s);
  $("mdO").textContent=mdim+"%";$("msO").textContent=mspd+"%";$("mvO").textContent=fx.m.s+"%";$("bpmO").textContent=Math.round(bpm)+" BPM";
  const on=(a,f)=>!!a&&meet(f,toMask(sel));   // lit if it runs on a selected fixture
  $("mvCard").style.display=mvSel().length?"":"none";
  $("mvBtns").innerHTML=MV_PATH.map((d,k)=>`<button data-k="${k+1}" class="${on(fx.m.t===k+1,fx.m.f)?"on":""}"><svg viewBox="0 0 44 30"><path d="${d}"/></svg>${t("moveNames")[k]}</button>`).join("");
  const seg=(a,b)=>a.map(x=>`<button data-b="${x}" class="${x===b?"act":""}">${x}</button>`).join("");
  const more=(l,id,n)=>{   // the settings that every layer has
    const o=fx[l],k=o.t||(l==="d"?2:1);   // off: as for the first one that a single lamp can do, too
    $(id+"PF").style.display=hasPhase(l,k,n)?"":"none";set(id+"P",o.p);$(id+"PO").textContent=phaseText(o.p);
    $(id+"RF").style.display=hasRev(l,k,n)?"":"none";$(id+"R").checked=o.r;
    $(id+"WF").style.display=hasOrder(l,n)?"":"none";$(id+"W").innerHTML=orderOpts();$(id+"W").value=o.w||0;
    $(id+"T").textContent=secs(o.b);
  };
  $("mvBeats").innerHTML=seg(MV_BEATS,fx.m.b);$("mvBL").textContent=mvBeatsL(fx.m.t);more("m","mv",mvSel().length);
  for(const [l,id,bg,names,beats,pick] of LAYERS){
    const n=pick().length,o=fx[l];
    $(id+"Card").style.display=n?"":"none";
    $(id+"Btns").innerHTML=bg.map((b,k)=>l==="d"&&k!==1&&n<2?"":`<button data-k="${k+1}" class="${on(o.t===k+1,o.f)?"on":""}"><i style="background:${b||`linear-gradient(90deg,${hex(fx.c.c1)} 50%,${hex(fx.c.c2)} 50%)`}"></i>${t(names)[k]}</button>`).join("");
    $(id+"Beats").innerHTML=seg(CX_BEATS,o.b);$(id+"L").textContent=t(beats)[(o.t||(l==="d"?2:1))-1];more(l,id,n);
  }
  $("cxCols").style.display=fx.c.t===4?"":"none";
  if(document.activeElement!==$("cxA"))$("cxA").value=hex(fx.c.c1);if(document.activeElement!==$("cxB"))$("cxB").value=hex(fx.c.c2);
}
// Color effects need some light: raise a zero dimmer, and start from white if no color is set. Not during a show, as it would stop it.
function ensureLight(f){
  if(play)return;
  const d=gi(f,"dimmer");if(d>=0&&!vals[d])setG(d,255);
  const cs=["red","green","blue","white"].map(x=>gi(f,x)).filter(i=>i>=0);
  if(cs.length&&cs.every(i=>!vals[i])){const w=gi(f,"white");if(w>=0)setG(w,255);else cs.forEach(i=>setG(i,255))}
}
$("mvBtns").addEventListener("click",e=>{
  const b=e.target.closest("button");if(!b)return;const k=+b.dataset.k,f=toMask(mvSel());
  setFx({m:fx.m.t===k&&fx.m.f===f?{t:0}:{t:k,f}});
});
for(const [l,id,,,,pick] of LAYERS){
  $(id+"Btns").addEventListener("click",e=>{
    const b=e.target.closest("button");if(!b)return;const k=+b.dataset.k,a=pick(),f=toMask(a);
    if(fx[l].t===k&&fx[l].f===f)return setFx({[l]:{t:0}});
    a.forEach(ensureLight);updLive();setFx({[l]:{t:k,f}});
  });
  $(id+"Beats").addEventListener("click",e=>{const b=+e.target.dataset.b;if(b)setFx({[l]:{b}})});
}
[["m","mv"],["c","cx"],["d","dx"]].forEach(([l,id])=>{$(id+"R").onchange=e=>setFx({[l]:{r:e.target.checked}});$(id+"W").onchange=e=>setFx({[l]:{w:+e.target.value}})});
$("cxA").onchange=e=>setFx({c:{c1:unhex(e.target.value)}});$("cxB").onchange=e=>setFx({c:{c2:unhex(e.target.value)}});
$("mvBeats").addEventListener("click",e=>{const b=+e.target.dataset.b;if(b)setFx({m:{b}})});
// Sliders: send at most every 40 ms while dragging
let fxQueue={};
setInterval(()=>{for(const k in fxQueue)send(fxQueue[k]);fxQueue={}},40);
function fxSlider(id,fn){
  const e=$(id);
  e.addEventListener("input",()=>{e._drag=true;fxLocal=Date.now();fxQueue[id]=fn(+e.value);renderFx();updStatus()});
  e.addEventListener("change",()=>{e._drag=false;renderFx()});
}
fxSlider("mdS",v=>{mdim=v;return {c:"master",dim:v}});
fxSlider("msS",v=>{mspd=Math.abs(v-100)<6?100:v;return {c:"master",speed:mspd}});   // snaps to 100%
fxSlider("mvS",v=>{fx.m.s=v;return {c:"fx",fx:{m:{s:v}}}});
[["m","mv"],["c","cx"],["d","dx"]].forEach(([l,id])=>fxSlider(id+"P",v=>{fx[l].p=v;return {c:"fx",fx:{[l]:{p:v}}}}));
// Tap tempo: average of the last taps; a pause of 2 s starts over
let taps=[];
function setBpm(v,tap){bpm=Math.round(Math.max(40,Math.min(240,v))*10)/10;fxLocal=Date.now();send({c:"bpm",v:bpm,tap});renderFx()}
$("tap").addEventListener("pointerdown",e=>{
  const n=e.timeStamp;if(taps.length&&n-taps[taps.length-1]>2000)taps=[];
  taps.push(n);if(taps.length>9)taps.shift();
  setBpm(taps.length>2?60000*(taps.length-1)/(n-taps[0]):bpm,true);
});
document.querySelectorAll("[data-bpm]").forEach(b=>b.onclick=()=>{taps=[];setBpm(Math.round(bpm)+ +b.dataset.bpm,false)});
// Picking a color ends the color effect, as it would hide it
$("colors").addEventListener("click",e=>{if(e.target.dataset.k!==undefined)endHiding()});
function endHiding(){if(fx.c.t&&meet(fx.c.f,toMask(sel)))setFx({c:{t:0}})}

/* ---------- Scenes ---------- */
function sceneColor(s){
  const cp=pals.find(p=>(s.pr||[]).some(r=>r[1]===p.id));if(cp)return palRgb(cp);
  for(let f=0;f<cfg.fixtures.length;f++){
    const v=(s.v&&s.v[f])||[],ch=cfg.fixtures[f].channels;
    const g=x=>{const i=ch.findIndex(c=>c.type===x);return i>=0?(v[i]||0):0};
    if(["red","green","blue","white"].some(x=>ch.some(c=>c.type===x))){const w=g("white");return `rgb(${Math.min(255,g("red")+w)},${Math.min(255,g("green")+w)},${Math.min(255,g("blue")+w)})`}
  }
  return "#555";
}
function renderScenes(){
  $("fadeSeg").innerHTML=FADES.map(f=>`<button data-f="${f}" class="${f==fadeSel?"act":""}">${f} ${t("sec")}</button>`).join("");
  $("noScenes").style.display=scenes.length?"none":"";
  $("sceneGrid").innerHTML=scenes.map((s,k)=>`<div class="tile" data-k="${k}"><span class="sw" style="background:${sceneColor(s)}"></span><span class="n">${esc(s.name)}${s.fx&&Object.values(s.fx).some(l=>l.t)?` <span class="mut">✦</span>`:""}</span><button class="more" data-m="${k}">⋯</button></div>`).join("");
}
$("fadeSeg").addEventListener("click",e=>{if(e.target.dataset.f!==undefined){fadeSel=+e.target.dataset.f;renderScenes()}});
$("sceneGrid").addEventListener("click",async e=>{
  const mm=e.target.dataset.m;
  if(mm!==undefined){
    const m=+mm,list=copyCh(scenes),s=list[m];
    const a=prompt(t("sceneMenu",s.name));
    if(a==="1"){const n=prompt(t("newName"),s.name);if(n)s.name=n}
    else if(a==="2")capture(s)
    else if(a==="3"&&m>0){list.splice(m-1,0,list.splice(m,1)[0])}
    else if(a==="4"&&m<list.length-1){list.splice(m+1,0,list.splice(m,1)[0])}
    else if(a==="5"){const u=shows.filter(h=>h.steps.some(x=>x.scene===s.id)).map(h=>h.name);if(!confirm(t("confirmDel",s.name)+(u.length?"\n\n"+t("sceneUsed",u.join(", ")):"")))return;list.splice(m,1)}
    else return;
    await post("/api/scenes",list);scenes=list;renderScenes();renderPads();renderShows();toast(t("saved"));return;
  }
  const el=e.target.closest(".tile");if(!el)return;
  const s=scenes[el.dataset.k];
  send({c:"scene",id:s.id,fade:Math.round(fadeSel*1000)});lastLocal=0;
  document.querySelectorAll("#sceneGrid .tile").forEach(x=>x.classList.toggle("on",x===el));
});

/* ---------- Pads (the firmware runs them and tells which ones are lit; keys as in its parsePads) ---------- */
const PAD_COLS=["#ff3b3b","#ff7a1a","#ffc400","#2ecc55","#12c2b2","#19b5ff","#2f5bff","#8a4dff","#e23ce0","#ff4f93","#ffffff","#7d8496"];
let padEditing=false,pd=null,pdNamed=false,pdColored=false;   // pd: the pad open in the editor
const down=new Map();   // held pads: pointerId -> {id, el, timer}
function lum(h){const n=parseInt(h.slice(1),16);return (n>>16)*.3+(n>>8&255)*.59+(n&255)*.11}
function padOk(p){return p.k==="scene"?scenes.some(s=>s.id===p.ref):p.k==="show"?shows.some(s=>s.id===p.ref&&lostSteps(s)<s.steps.length):p.k==="pal"?pals.some(s=>s.id===p.ref):true}
function renderPads(){
  releaseAll();
  $("noPads").style.display=pads.length?"none":"";$("padEdit").style.display=pads.length||subs.length?"":"none";
  if(!pads.length&&!subs.length)padEditing=false;
  $("padAdd").style.display=padEditing||!pads.length?"":"none";$("padEdHelp").style.display=padEditing?"":"none";
  $("padEdit").textContent=t(padEditing?"padDone":"padEdit");$("padEdit").classList.toggle("grow",!padEditing);
  $("padGrid").classList.toggle("edit",padEditing);
  $("padGrid").innerHTML=pads.map(p=>{const c=PAD_COLS.includes(p.color)?p.color:PAD_COLS[5];
    return `<button class="pad ${p.hold?"hold":""} ${padOk(p)?"":"gone"}" data-id="${esc(p.id)}" style="--c:${c};--t:${lum(c)>140?"#000":"#fff"}"><span>${esc(p.name)}</span><small>${p.k==="scene"?"▦":p.k==="show"?"▶":p.k==="pal"?"◆":"✦"}${p.hold?" "+t("padHold"):""}</small></button>`}).join("");
  updPads();renderSubs();
}
function updPads(){document.querySelectorAll("#padGrid .pad").forEach(e=>{const on=!padEditing&&lit.includes(e.dataset.id);e.classList.toggle("lit",on);e.setAttribute("aria-pressed",on)})}
function release(pid){const h=down.get(pid);if(!h)return;down.delete(pid);clearInterval(h.timer);h.el.classList.remove("down");send({c:"pad",id:h.id,down:false})}
function releaseAll(){[...down.keys()].forEach(release)}
const padOf=e=>{const el=e.target.closest(".pad");return el&&pads.find(p=>p.id===el.dataset.id)};
$("padGrid").addEventListener("pointerdown",e=>{
  const p=padOf(e);if(!p||!p.hold||padEditing||!padOk(p)||e.button)return;
  const el=e.target.closest(".pad"),say=()=>send({c:"pad",id:p.id,down:true});
  if([...down.values()].some(h=>h.id===p.id))return;
  try{el.setPointerCapture(e.pointerId)}catch(x){}
  el.classList.add("down");down.set(e.pointerId,{id:p.id,el,timer:setInterval(say,400)});   // the firmware lets go if this stops
  lastLocal=fxLocal=0;say();
});
["pointerup","pointercancel","lostpointercapture"].forEach(ev=>$("padGrid").addEventListener(ev,e=>release(e.pointerId)));
["blur","pagehide"].forEach(ev=>window.addEventListener(ev,releaseAll));
document.addEventListener("visibilitychange",()=>{if(document.hidden)releaseAll()});
$("padGrid").addEventListener("contextmenu",e=>e.preventDefault());
$("padGrid").addEventListener("click",e=>{
  const p=padOf(e);if(!p)return;
  if(padEditing)return openPad(p);
  if(!padOk(p))return toast(t("padGone"));
  if(!p.hold){lastLocal=fxLocal=0;send({c:"pad",id:p.id})}
});
$("padEdit").onclick=()=>{padEditing=!padEditing;renderPads()};
$("padAdd").onclick=()=>{if(pads.length>=48)return toast(t("maxPads"));openPad(null)};

/* Pad editor */
const pdMoves=()=>cfg.fixtures.map((f,k)=>k).filter(f=>gi(f,"pan")>=0&&gi(f,"tilt")>=0);
const pdLights=()=>cfg.fixtures.map((f,k)=>k).filter(f=>["dimmer","red","green","blue","white","amber","uv"].some(x=>gi(f,x)>=0));
function pdFixtures(k){return k==="move"?pdMoves():k==="color"?pdLights().filter(hasRgb):pdLights()}
function pdWhats(){
  const g=[["scene",t("tabScenes"),scenes.map(s=>[s.id,s.name])],["show",t("tabShows"),shows.map(s=>[s.id,s.name])],
    ...PARTS.map(k=>["pal",palTitle(k),pals.filter(p=>p.k===k).map(p=>[p.id,p.name])]),
    ["move",t("moves"),pdMoves().length?t("moveNames").map((n,k)=>[k+1,n]):[]],
    ["color",t("colorFx"),pdFixtures("color").length?t("colorFxNames").map((n,k)=>[k+1,n]):[]],
    ["dim",t("dimFx"),t("dimFxNames").map((n,k)=>[k+1,n]).filter(x=>pdLights().length>(x[0]===2?0:1))]];
  return g.filter(x=>x[2].length).map(([k,l,a])=>({k,l,a}));
}
const PD_L={move:"m",color:"c",dim:"d"},pdFx=()=>pd.fx[PD_L[pd.k]];
const pdVal=()=>pd.k+":"+(pd.ref||(pd.fx?pdFx().t:""));
function openPad(p){
  const w=pdWhats();if(!p&&!w.length)return toast(t("needScene"));
  pd=p?JSON.parse(JSON.stringify(p)):{id:uid(),name:"",color:PAD_COLS[0],hold:false,fade:500,_new:true};
  pdNamed=pdColored=!!p;
  if(!p)pdPick(w[0].k,String(w[0].a[0][0]));
  $("pdName").value=pd.name;renderPd();
  $("pdSheet").classList.add("on");$("pdSheet").firstElementChild.scrollTop=0;
}
function closePad(){$("pdSheet").classList.remove("on");pd=null}
// Sets what the pad starts; the name and the color follow until the user changes them
function pdPick(k,v){
  const old=pd.fx&&pd.k===k?pdFx():null;
  pd.k=k;delete pd.ref;delete pd.fx;delete pd.f;
  if(k==="scene"||k==="show"){pd.ref=v;if(k==="show")pd.hold=false}
  else if(k==="pal"){pd.ref=v;pd.f=0}
  else{const l=PD_L[k];pd.fx={[l]:{...fx[l],f:0,...old,t:+v}}}   // starts from what is set on the Effects tab
  const o=pdWhats().filter(x=>x.k===k).flatMap(x=>x.a).find(x=>String(x[0])===v);
  if(!pdNamed){pd.name=o?o[1]:"";$("pdName").value=pd.name}
  if(!pdColored){
    const s=k==="scene"&&scenes.find(x=>x.id===v),p=k==="pal"&&pals.find(x=>x.id===v&&x.k==="color"),free=PAD_COLS.find(c=>!pads.some(p=>p.color===c));
    pd.color=s&&nearCol(sceneColor(s))||p&&nearCol(palRgb(p))||free||PAD_COLS[pads.length%10];
  }
}
// Closest pad color to an rgb(...) string, by hue; nothing for a dark scene
function nearCol(rgb){
  const h=([r,g,b])=>{const M=Math.max(r,g,b),d=M-Math.min(r,g,b);if(d<M*.2)return -1;return (M===r?(g-b)/d+6:M===g?(b-r)/d+2:(r-g)/d+4)%6};
  const a=(rgb.match(/\d+/g)||[]).map(Number);if(a.length!==3||Math.max(...a)<20)return null;
  const x=h(a);if(x<0)return "#ffffff";
  const dist=c=>{const n=parseInt(c.slice(1),16),d=Math.abs(h([n>>16,n>>8&255,n&255])-x);return Math.min(d,6-d)};
  return PAD_COLS.slice(0,10).reduce((m,c)=>dist(c)<dist(m)?c:m);
}
// Buttons to choose the fixtures of a pad or a fader, 0 = all; chipMask() = the mask after a tap on one of them
function fixChips(fixt,m){
  return `<button data-f="-1" class="${m?"":"on"}">${t("all")}</button>`+groups.filter(g=>fixt.some(f=>inMask(g.f,f))).map(g=>{const x=toMask(fixt.filter(f=>inMask(g.f,f)));return `<button data-m="${x}" class="g ${m===x?"on":""}">${esc(g.name)}</button>`}).join("")+
    fixt.map(f=>`<button data-f="${f}" class="${inMask(m,f)?"on":""}">${esc(cfg.fixtures[f].name||t("fixture")+" "+(f+1))}</button>`).join("");
}
function chipMask(e,old){
  const {f,m}=e.target.dataset;if(m)return +m;if(f===undefined)return null;
  if(+f<0)return 0;if(old>=NOFIX)old=0;
  return inMask(old,+f)?old-2**f:old+2**f;
}
function renderPd(){
  const seg=(a,cur,f=x=>x)=>a.map(x=>`<button data-v="${x}" class="${x===cur?"act":""}">${f(x)}</button>`).join(""),show=(id,on)=>$(id).style.display=on?"":"none";
  const isFx=!!pd.fx,mv=pd.k==="move",pl=pd.k==="pal"&&pals.find(p=>p.id===pd.ref),x=isFx?pdFx():pd,fixt=isFx?pdFixtures(pd.k):pl?palFix(pl):[],w=pdWhats(),cur=pdVal();
  $("pdTitle").textContent=t(pd._new?"padNew":"padChange");
  $("pdWhat").innerHTML=(w.some(g=>g.a.some(o=>g.k+":"+o[0]===cur))?"":`<option value="">${t("padLost")}</option>`)+
    w.map(g=>`<optgroup label="${esc(g.l)}">${g.a.map(o=>`<option value="${g.k}:${esc(o[0])}">${esc(o[1])}</option>`).join("")}</optgroup>`).join("");
  $("pdWhat").value=cur;if($("pdWhat").selectedIndex<0)$("pdWhat").value="";
  $("pdCols").innerHTML=PAD_COLS.map(c=>`<button data-c="${c}" aria-label="${c}" class="${c===pd.color?"on":""}" style="background:${c}"></button>`).join("");
  show("pdModeF",pd.k!=="show");$("pdMode").innerHTML=seg([0,1],pd.hold?1:0,k=>t("padModes")[k]);$("pdModeH").textContent=t(pd.k==="pal"?"padPalHelp":"padModeHelp")[pd.hold?1:0];
  show("pdFadeF",(pd.k==="scene"||pd.k==="pal")&&!pd.hold);$("pdFade").innerHTML=seg(FADES,pd.fade/1000,f=>f+" "+t("sec"));
  show("pdSizeF",mv);if(mv){$("pdSize").value=x.s;$("pdSizeO").textContent=x.s+"%"}
  show("pdBeatsF",isFx);if(isFx){$("pdBeatsL").textContent=mv?mvBeatsL(x.t):t(pd.k==="dim"?"dxBeats":"cxBeats")[x.t-1];$("pdBeats").innerHTML=seg(mv?MV_BEATS:CX_BEATS,x.b)}
  show("pdFixF",fixt.length>1);
  $("pdFix").innerHTML=fixChips(fixt,x.f);
  const n=isFx?(x.f?fixt.filter(f=>inMask(x.f,f)):fixt).length:0,l=PD_L[pd.k];
  show("pdPhF",isFx&&hasPhase(l,x.t,n));show("pdRF",isFx&&hasRev(l,x.t,n));show("pdWF",isFx&&hasOrder(l,n));show("pdColsF",pd.k==="color"&&x.t===4);
  if(isFx){const p=x.p??(l==="c"?360:0);$("pdPh").value=p;$("pdPhO").textContent=phaseText(p);$("pdRev").checked=!!x.r;$("pdW").innerHTML=orderOpts();$("pdW").value=x.w||0}
  if(pd.k==="color"){$("pdA").value=hex(x.c1??0xff0000);$("pdB").value=hex(x.c2??255)}
  const i=pads.findIndex(p=>p.id===pd.id);
  show("pdL",!pd._new);show("pdR",!pd._new);show("pdDel",!pd._new);$("pdL").disabled=i<=0;$("pdR").disabled=i>=pads.length-1;
}
$("pdWhat").onchange=e=>{const v=e.target.value,i=v.indexOf(":");if(i<0)return;pdPick(v.slice(0,i),v.slice(i+1));renderPd()};
$("pdName").oninput=e=>{pd.name=e.target.value;pdNamed=!!pd.name};
$("pdCols").onclick=e=>{const c=e.target.dataset.c;if(c){pd.color=c;pdColored=true;renderPd()}};
$("pdMode").onclick=e=>{const v=e.target.dataset.v;if(v){pd.hold=v==="1";renderPd()}};
$("pdFade").onclick=e=>{const v=e.target.dataset.v;if(v){pd.fade=v*1000;renderPd()}};
$("pdBeats").onclick=e=>{const v=e.target.dataset.v;if(v){pdFx().b=+v;renderPd()}};
$("pdSize").oninput=e=>{pd.fx.m.s=+e.target.value;$("pdSizeO").textContent=pd.fx.m.s+"%"};
$("pdPh").oninput=e=>{pdFx().p=+e.target.value;$("pdPhO").textContent=phaseText(pdFx().p)};
$("pdRev").onchange=e=>{pdFx().r=e.target.checked};$("pdW").onchange=e=>{pdFx().w=+e.target.value};
$("pdA").onchange=e=>{pdFx().c1=unhex(e.target.value)};$("pdB").onchange=e=>{pdFx().c2=unhex(e.target.value)};
$("pdFix").onclick=e=>{const x=pd.fx?pdFx():pd,m=chipMask(e,x.f||0);if(m!==null){x.f=m;renderPd()}};
async function savePads(list){await post("/api/pads",list);pads=list;renderPads()}
const pdMove=d=>async()=>{
  const a=[...pads],i=a.findIndex(p=>p.id===pd.id),j=i+d;if(i<0||j<0||j>=a.length)return;
  a.splice(j,0,a.splice(i,1)[0]);await savePads(a);if(pd)renderPd();
};
$("pdL").onclick=pdMove(-1);$("pdR").onclick=pdMove(1);
$("pdDel").onclick=async()=>{if(!confirm(t("confirmDel",pd.name)))return;const id=pd.id;await savePads(pads.filter(p=>p.id!==id));closePad()};
$("pdSave").onclick=async()=>{
  const {_new,...p}=pd;p.name=p.name.trim()||t("padNew");
  await savePads(_new?[...pads,p]:pads.map(x=>x.id===p.id?p:x));toast(t("padSaved"));closePad();
};
$("pdClose").onclick=closePad;
$("pdSheet").addEventListener("click",e=>{if(e.target===$("pdSheet"))closePad()});

/* ---------- Faders (the firmware mixes them; keys as in its parseSubs) ---------- */
const MAXSUBS=16,pct=v=>Math.round((v??0)/2.55),subScene=u=>scenes.find(x=>x.id===u.ref);
let sb=null,sbNamed=false,subQ={},subLocal=0;   // sb: the fader open in the editor
function renderSubs(){
  $("noSubs").style.display=subs.length?"none":"";$("subAdd").style.display=padEditing||!subs.length?"":"none";
  $("subList").innerHTML=subs.map(u=>{const gone=u.k==="scene"&&!subScene(u);
    return `<div class="fd" data-id="${esc(u.id)}"><div class="row"><b class="grow">${u.k==="scene"?"▦":"☀"} ${esc(u.name)}</b><span class="mut">${gone?t("padLost"):""}</span><output></output>${padEditing?`<button class="b s" data-ed="1">✎</button>`:""}</div><input type="range" class="big" min="0" max="255" aria-label="${esc(u.name)}" ${gone||padEditing?"disabled":""}></div>`}).join("");
  updSubs();
}
function updSubs(){
  if(Date.now()-subLocal<500){clearTimeout(updSubs.t);updSubs.t=setTimeout(updSubs,600)}   // the slider is ahead of what the ESP32 says
  document.querySelectorAll("#subList .fd").forEach((e,k)=>{
    const i=e.querySelector("input"),v=subL[k]??(subs[k]&&subs[k].k==="scene"?0:255);
    if(!i._drag&&Date.now()-subLocal>=500)i.value=v;
    e.querySelector("output").textContent=pct(+i.value)+"%";
  });
}
$("subList").addEventListener("input",e=>{const id=e.target.closest(".fd").dataset.id;e.target._drag=true;subLocal=Date.now();subQ[id]=+e.target.value;e.target.closest(".fd").querySelector("output").textContent=pct(+e.target.value)+"%"});
$("subList").addEventListener("change",e=>{e.target._drag=false;subLocal=Date.now()});
setInterval(()=>{if(Object.keys(subQ).length){send({c:"sub",v:subQ});subQ={}}},40);
$("subList").addEventListener("click",e=>{if(e.target.dataset.ed)openSub(subs.find(u=>u.id===e.target.closest(".fd").dataset.id))});
$("subAdd").onclick=()=>{if(subs.length>=MAXSUBS)return toast(t("maxSubs",MAXSUBS));openSub(null)};
function openSub(u){
  sb=u?{...u}:{id:uid(),name:"",k:scenes.length?"scene":"group",ref:scenes.length?scenes[0].id:"",f:0,_new:true};sbNamed=!!u;
  sbAuto();renderSb();$("sbSheet").classList.add("on");
}
function sbAuto(){if(!sbNamed)sb.name=sb.k==="scene"?(subScene(sb)||{name:""}).name:sb.f?fixNames(sb.f).slice(0,40):t("all");$("sbName").value=sb.name}
function closeSub(){$("sbSheet").classList.remove("on");sb=null}
function renderSb(){
  const lost=sb.k==="scene"&&!subScene(sb),i=subs.findIndex(u=>u.id===sb.id);
  $("sbTitle").textContent=t(sb._new?"subNew":"subChange");
  $("sbWhat").innerHTML=(lost?`<option value="scene:">${t("padLost")}</option>`:"")+`<option value="group:">${t("subGroup")}</option>`+(scenes.length?`<optgroup label="${esc(t("tabScenes"))}">${scenes.map(s=>`<option value="scene:${esc(s.id)}">${esc(s.name)}</option>`).join("")}</optgroup>`:"");
  $("sbWhat").value=sb.k==="group"?"group:":lost?"scene:":"scene:"+sb.ref;
  $("sbHelp").textContent=t("subHelp")[sb.k==="scene"?0:1];
  $("sbFixF").style.display=sb.k==="group"&&cfg.fixtures.length>1?"":"none";$("sbFix").innerHTML=fixChips(cfg.fixtures.map((f,k)=>k),sb.f);
  for(const x of ["sbL","sbR","sbDel"])$(x).style.display=sb._new?"none":"";$("sbL").disabled=i<=0;$("sbR").disabled=i>=subs.length-1;
}
$("sbWhat").onchange=e=>{const v=e.target.value,i=v.indexOf(":");sb.k=v.slice(0,i);sb.ref=v.slice(i+1);sbAuto();renderSb()};
$("sbName").oninput=e=>{sb.name=e.target.value;sbNamed=!!sb.name};
$("sbFix").onclick=e=>{const m=chipMask(e,sb.f||0);if(m!==null){sb.f=m;sbAuto();renderSb()}};
async function saveSubs(a){await post("/api/subs",a);const l=Object.fromEntries(subs.map((u,k)=>[u.id,subL[k]]));subs=a;subL=a.map(u=>l[u.id]??(u.k==="scene"?0:255));renderPads()}
$("sbSave").onclick=async()=>{const {_new,...u}=sb;u.name=u.name.trim()||t("subNew");if(u.k==="scene")u.f=0;await saveSubs(_new?[...subs,u]:subs.map(x=>x.id===u.id?u:x));toast(t("saved"));closeSub()};
$("sbDel").onclick=async()=>{if(!confirm(t("confirmDel",sb.name)))return;const id=sb.id;await saveSubs(subs.filter(u=>u.id!==id));closeSub()};
const sbMove=d=>async()=>{const a=[...subs],i=a.findIndex(u=>u.id===sb.id),j=i+d;if(i<0||j<0||j>=a.length)return;a.splice(j,0,a.splice(i,1)[0]);await saveSubs(a);if(sb)renderSb()};
$("sbL").onclick=sbMove(-1);$("sbR").onclick=sbMove(1);
$("sbClose").onclick=closeSub;$("sbSheet").addEventListener("click",e=>{if(e.target===$("sbSheet"))closeSub()});

/* ---------- Shows ---------- */
function showDur(sh){return sh.steps.reduce((a,s)=>a+s.fade+s.hold,0)/1000}
function renderShows(){
  $("showList").innerHTML=shows.length?shows.map((s,k)=>`<div class="card ${play===s.id?"playing":""}"><div class="row">
    <div class="grow"><b>${esc(s.name)}</b>${cfg&&cfg.autoplay===s.id?" ⭐":""}<div class="mut">${t("steps",s.steps.length)} · ${hasGo(s)?t("goSteps"):showDur(s).toFixed(1)+" "+t("sec")}${s.loop?" · "+t("loops"):""}</div>${lostSteps(s)?`<div class="lost">⚠ ${lostSteps(s)===s.steps.length?t("lostAll"):t("lostSome",lostSteps(s))}</div>`:""}</div>
    ${play===s.id?`<button class="b p" data-stop="1">■</button>`:lostSteps(s)===s.steps.length?"":(s.steps.length>1&&!s.steps.every(x=>x.go)?`<button class="b go" data-gop="${k}" title="${esc(t("goTip"))}">GO</button>`:"")+`<button class="b p" data-play="${k}">▶</button>`}
    <button class="b" data-ed="${k}">✎</button></div></div>`).join(""):`<p class="mut">${t("noShows")}</p>`;
  $("shHelp").style.display=shows.length?"":"none";
  updStatus();
}
$("showList").addEventListener("click",e=>{
  const d=e.target.dataset;
  if(d.play!==undefined)send({c:"play",id:shows[d.play].id});
  else if(d.gop!==undefined)send({c:"play",id:shows[d.gop].id,go:true});
  else if(d.stop)send({c:"stop"});
  else if(d.ed!==undefined)openEd(+d.ed);
});
$("newShow").onclick=()=>{
  if(!scenes.length)return toast(t("needScene"));
  openEd(-1);
};
function openEd(k){
  editShow=k<0?{id:uid(),name:`Show ${shows.length+1}`,loop:true,steps:scenes.slice(0,4).map(s=>({scene:s.id,fade:1000,hold:2000})),_new:true}:JSON.parse(JSON.stringify(shows[k]));
  $("seName").value=editShow.name;$("seLoop").checked=editShow.loop;
  $("showEd").style.display="";$("showList").style.display="none";$("newShow").style.display=$("shHelp").style.display="none";
  $("seDel")?.remove();
  if(!editShow._new){const b=document.createElement("button");b.className="b d";b.id="seDel";b.textContent=t("del");$("seCancel").after(b);b.onclick=async()=>{if(!confirm(t("confirmDelShow")))return;const id=editShow.id,a=shows.filter(s=>s.id!==id);await post("/api/shows",a);shows=a;if(ed.autoplay===id)ed.autoplay="";if(cfg.autoplay===id){const c={...cfg,autoplay:""};await post("/api/config",c);cfg=c;cfgSrc=JSON.stringify(c)}renderPads();closeEd()}}
  renderSteps();window.scrollTo(0,0);
}
function closeEd(){$("showEd").style.display="none";$("showList").style.display="";$("newShow").style.display="";editShow=null;renderShows();renderSettings()}
function renderSteps(){
  const opts=scenes.map(s=>`<option value="${s.id}">${esc(s.name)}</option>`).join("");
  $("seSteps").innerHTML=editShow.steps.map((st,k)=>`<div class="st ${stepScene(st)?"":"bad"}" data-k="${k}">
    <div><small>${t("stepScene",k+1)}</small><select data-f="scene">${stepScene(st)?"":`<option value="${esc(st.scene)}">${t("lostScene")}</option>`}${opts}</select></div>
    <div><small>${t("fade")}</small><input type="number" step="0.1" min="0" data-f="fade" value="${st.fade/1000}"></div>
    <div><small>${t("hold")}</small><input type="number" step="0.1" min="0" data-f="hold" value="${st.hold/1000}" ${st.go?"disabled":""}></div>
    <div class="ctl"><label class="row grow" style="gap:6px;flex-wrap:nowrap"><input type="checkbox" data-f="go" ${st.go?"checked":""}> ${t("goStep")}</label><button class="b s" data-a="up">↑</button><button class="b s" data-a="dn">↓</button><button class="b s" data-a="dup">⧉</button><button class="b s d" data-a="del">✕</button></div></div>`).join("");
  document.querySelectorAll("#seSteps .st").forEach(el=>el.querySelector("select").value=editShow.steps[el.dataset.k].scene);
  const lost=lostSteps(editShow);$("seLost").style.display=lost?"":"none";$("seLostT").textContent="⚠ "+t("lostEdit",lost);
  $("seGo").checked=editShow.steps.length>0&&editShow.steps.every(s=>s.go);
}
$("seLostB").onclick=()=>{editShow.steps=editShow.steps.filter(stepScene);renderSteps()};
$("seGo").onchange=e=>{editShow.steps.forEach(s=>s.go=e.target.checked);renderSteps()};
$("seSteps").addEventListener("change",e=>{
  const k=e.target.closest(".st").dataset.k,f=e.target.dataset.f,st=editShow.steps[k];
  if(f==="scene"){st.scene=e.target.value;renderSteps()}else if(f==="go"){st.go=e.target.checked;renderSteps()}else st[f]=Math.max(0,Math.round(parseFloat(e.target.value||0)*1000));
});
$("seSteps").addEventListener("click",e=>{
  const a=e.target.dataset.a;if(!a)return;const k=+e.target.closest(".st").dataset.k,s=editShow.steps;
  if(a==="up"&&k>0)s.splice(k-1,0,s.splice(k,1)[0]);
  if(a==="dn"&&k<s.length-1)s.splice(k+1,0,s.splice(k,1)[0]);
  if(a==="dup")s.splice(k+1,0,{...s[k]});
  if(a==="del")s.splice(k,1);
  renderSteps();
});
$("seAdd").onclick=()=>{if(!scenes.length)return toast(t("needScene"));const last=editShow.steps[editShow.steps.length-1];editShow.steps.push({scene:scenes[0].id,fade:last?last.fade:1000,hold:last?last.hold:2000,go:!!(last&&last.go)});renderSteps()};
$("seCancel").onclick=closeEd;
$("seSave").onclick=async()=>{
  const {_new,...sh}=editShow;sh.name=$("seName").value||"Show";sh.loop=$("seLoop").checked;
  if(!sh.steps.length)return toast(t("needStep"));
  const a=[...shows],i=a.findIndex(s=>s.id===sh.id);if(i<0)a.push(sh);else a[i]=sh;
  await post("/api/shows",a);shows=a;renderPads();toast(t("showSaved"));closeEd();
};

/* ---------- Settings ---------- */
function fxEnd(f){return f.start+f.channels.length-1}
function overlaps(k){const f=ed.fixtures[k];return ed.fixtures.some((g,j)=>j!==k&&f.start<=fxEnd(g)&&g.start<=fxEnd(f))}
function renderSettings(){
  const TYPES=t("types");
  $("fxList").innerHTML=ed.fixtures.map((f,k)=>`<div class="fxc" data-x="${k}">
    <div style="display:grid;grid-template-columns:1fr 84px;gap:8px"><label class="f" style="margin:0"><span class="mut">${t("name")}</span><input type="text" data-g="name" value="${esc(f.name)}"></label>
      <label class="f" style="margin:0"><span class="mut">${t("start")}</span><input type="number" data-g="start" min="1" max="512" value="${f.start}"></label></div>
    <div class="row mut" style="margin-top:6px"><span class="grow">DMX ${f.start}–${fxEnd(f)} · ${t("channels",f.channels.length)}</span>
      <button class="b s" data-ed="${k}">${openFx===k?t("chOpen"):t("chClosed")}</button>${ed.fixtures.length>1?`<button class="b s d" data-delf="${k}">✕</button>`:""}</div>
    ${["pan","tilt"].every(x=>f.channels.some(c=>c.type===x))?`<div style="display:grid;grid-template-columns:1fr 1fr;gap:8px;margin-top:6px"><label class="f" style="margin:0"><span class="mut">${t("panDeg")}</span><input type="number" data-g="panDeg" min="90" max="720" value="${f.panDeg||450}"></label>
      <label class="f" style="margin:0"><span class="mut">${t("tiltDeg")}</span><input type="number" data-g="tiltDeg" min="90" max="360" value="${f.tiltDeg||180}"></label></div>
      <div class="row" style="margin-top:8px"><label class="row grow" style="gap:6px"><input type="checkbox" data-g="panInv" ${f.panInv?"checked":""}> ${t("panInv")}</label><label class="row grow" style="gap:6px"><input type="checkbox" data-g="tiltInv" ${f.tiltInv?"checked":""}> ${t("tiltInv")}</label></div>
      <div class="lim">${[["pan",t("panLim")],["tilt",t("tiltLim")]].map(([a,n],j)=>`<span class="mut">${n}</span>`+["Min","Max"].map((m,i)=>`<input type="number" data-g="${a+m}" aria-label="${esc(n)} ${i?"max":"min"}" min="0" max="255" value="${limits(f)[2*j+i]}">`).join("<span>–</span>")).join("")}</div>`:""}
    ${overlaps(k)?`<div class="warn">${t("overlap")}</div>`:""}
    ${openFx===k?`<div class="chs">${f.channels.map((c,i)=>`<div class="chr" data-i="${i}"><b class="mut">${i+1}.</b><input type="text" data-f="name" value="${esc(c.name)}">
      <select data-f="type">${Object.entries(TYPES).map(([x,v])=>`<option value="${x}" ${x===c.type?"selected":""}>${v}</option>`).join("")}</select>
      <div class="chr2">${t("def")} <input type="number" min="0" max="255" data-f="def" value="${c.def}"><label class="row" style="gap:4px"><input type="checkbox" data-f="fade" ${c.fade?"checked":""}>${t("fades")}</label><span class="grow"></span><button class="b s d" data-del="${i}">✕</button></div></div>`).join("")}
      <div class="row"><button class="b s" data-chadd="${k}">${t("addCh")}</button><button class="b s" data-chtype="${k}">${t("loadType")}</button><button class="b s" data-tysave="${k}">${t("saveType")}</button></div></div>`:""}
  </div>`).join("");
  $("cAuto").innerHTML=`<option value="">${t("none")}</option><option value="@last" ${ed.autoplay==="@last"?"selected":""}>${t("lastState")}</option>`+shows.map(s=>`<option value="${s.id}" ${s.id===ed.autoplay?"selected":""}>${esc(s.name)}</option>`).join("");
  $("cApS").value=ed.apSsid;$("cApP").value=ed.apPass;$("cStS").value=ed.staSsid;$("cStP").value=ed.staPass;$("cHost").value=ed.host;
  $("cArt").checked=ed.artnet;$("cLed").checked=ed.led!==false;$("ledHelp").textContent=t("ledHelp");$("cUni").value=ed.artnetUni;$("cSacn").checked=!!ed.sacn;$("cSUni").value=ed.sacnUni||1;
  $("ipInfo").textContent=info.sta?t("staOk",info.ip,cfg.host):(cfg.staSsid?t("staFail"):"");
  $("fwInfo").textContent=`Firmware: ${info.fw||"?"}`;renderStat();
}
/* Language */
function setLang(l){if(l)localStorage.lang=l;lang=pickLang();textsOf="";applyI18n();if(cfg)renderAll()}
function setLangFile(x){langFile=x;try{if(x)localStorage.langFile=JSON.stringify(x);else delete localStorage.langFile}catch(e){}}
$("langSel").onchange=e=>setLang(e.target.value);
$("langGet").onclick=()=>{
  if(textsOf!==lang)buildTexts();
  const blob=new Blob([JSON.stringify({...texts,_code:lang,_language:langNames()[lang]},null,1)],{type:"application/json"});
  const a=document.createElement("a");a.href=URL.createObjectURL(blob);a.download=`beampad-lang-${lang}.json`;a.click();
};
$("langLoad").onclick=()=>$("langF").click();
$("langF").onchange=async e=>{
  const f=e.target.files[0];e.target.value="";if(!f)return;
  let d;try{d=JSON.parse(await f.text())}catch(x){return alert(t("langBad",x.message))}
  if(!d||typeof d._code!=="string"||!/^[a-z]{2,3}(-[a-z0-9]{2,8})*$/i.test(d._code))return alert(t("langBad",t("langCode")));
  if(typeof d._language!=="string"||!d._language.trim())return alert(t("langBad",t("langName")));
  d=Object.fromEntries(Object.keys(LANGS.en).filter(k=>k in d).map(k=>[k,d[k]]));   // only what BeamPad uses
  d._language=d._language.trim().slice(0,40);
  try{const j=await post("/api/lang",d);setLangFile({h:j.lang,f:d});info.lang=j.lang}catch(x){return}   // post() has shown the error
  setLang(d._code);toast(t("langSaved",d._language));
};
$("langDel").onclick=async()=>{
  if(!confirm(t("confirmDelLang",langFile.f._language)))return;
  try{await post("/api/lang",{})}catch(x){return}
  setLangFile(null);info.lang=0;setLang();
};
// Fetches the language file from the ESP32 if the phone's copy is not the same (h = its checksum, 0 = there is none)
async function loadLang(h){
  if(h===(langFile?langFile.h:0))return;
  try{
    const f=h?await (await fetch("/api/lang",{cache:"no-store",signal:later(20000)})).json():null;
    if(f&&typeof f._code!=="string")return;
    setLangFile(f&&{h,f});lang=pickLang();textsOf="";applyI18n();
  }catch(e){}
}
$("fxList").addEventListener("change",e=>{
  const x=e.target.closest(".fxc");if(!x)return;const f=ed.fixtures[x.dataset.x];
  const g=e.target.dataset.g;
  if(g==="name")f.name=e.target.value;
  else if(g==="start"){f.start=Math.max(1,Math.min(512,+e.target.value||1));renderSettings();return}
  else if(g==="panDeg"||g==="tiltDeg"){f[g]=Math.max(90,Math.min(g==="panDeg"?720:360,+e.target.value||0));e.target.value=f[g];return}
  else if(g==="panInv"||g==="tiltInv"){f[g]=e.target.checked;return}
  else if(/M(in|ax)$/.test(g||"")){   // the lower limit cannot be above the upper one
    const a=g.slice(0,-3),lo=/Min$/.test(g),v=e.target.value===""?(lo?0:255):Math.max(0,Math.min(255,Math.round(+e.target.value)||0));
    f[g]=lo?Math.min(v,f[a+"Max"]??255):Math.max(v,f[a+"Min"]??0);e.target.value=f[g];return;
  }
  const r=e.target.closest(".chr");if(!r)return;const c=f.channels[r.dataset.i],k=e.target.dataset.f;
  if(k==="fade")c.fade=e.target.checked;else if(k==="def")c.def=Math.max(0,Math.min(255,+e.target.value||0));else c[k]=e.target.value;
});
$("fxList").addEventListener("click",e=>{
  const d=e.target.dataset,x=e.target.closest(".fxc");if(!x)return;const f=ed.fixtures[x.dataset.x];
  if(d.ed!==undefined){openFx=openFx===+d.ed?-1:+d.ed}
  else if(d.delf!==undefined){if(!confirm(t("confirmDelFx",f.name)))return;ed.fixtures.splice(+d.delf,1);fixMap.splice(+d.delf,1);openFx=-1}
  else if(d.del!==undefined){if(f.channels.length<=1)return;f.channels.splice(+d.del,1)}
  else if(d.chadd!==undefined){if(f.channels.length>=32)return toast(t("max32"));f.channels.push({name:`${t("channel")} ${f.channels.length+1}`,type:"generic",def:0,fade:true})}
  else if(d.chtype!==undefined){openTypes(+d.chtype);return}
  else if(d.tysave!==undefined){saveType(f);return}
  else return;
  renderSettings();
});
// Start address for a new fixture with n channels: after the last one, or else the first gap that fits (0 = none)
function nextAddr(n){
  const free=a=>a+n-1<=512&&ed.fixtures.every(f=>a>fxEnd(f)||a+n-1<f.start);
  const end=ed.fixtures.reduce((a,f)=>Math.max(a,fxEnd(f)+1),1);
  if(free(end))return end;
  for(let a=1;a+n-1<=512;a++)if(free(a))return a;
  return 0;
}
function copyCh(ch){return JSON.parse(JSON.stringify(ch))}
// Pan/tilt range (degrees) of a fixture or type, only if it was set
function ranges(o){const r={};for(const k of ["panDeg","tiltDeg"])if(o[k])r[k]=o[k];return r}
function addFixture(name,src){   // src: a fixture or a type
  const ch=src.channels;
  if(ed.fixtures.length>=MAXFIX)return toast(t("maxFix",MAXFIX));
  const start=nextAddr(ch.length);if(!start)return toast(t("noAddr"));
  const used=x=>ed.fixtures.some(f=>f.name===x);
  let n=name,k=2;if(used(n)||used(name+" 1"))do n=`${name} ${k++}`;while(used(n));
  ed.fixtures.push({name:n,start,...ranges(src),channels:copyCh(ch)});fixMap.push(-1);renderSettings();toast(t("added"));
}
$("fxAdd").onclick=()=>openTypes(-1);
$("fxDup").onclick=()=>{const l=ed.fixtures[ed.fixtures.length-1];addFixture(l.name.replace(/ \d+$/,"")||t("fixture"),l)};

/* Fixture types */
let tyFor=-1,tyShown=[];   // fixture whose type is being changed (-1 = adding a new one); the types listed in the sheet
function openTypes(k){tyFor=k;qxShow(null);renderTypes();$("tySheet").classList.add("on");$("tySheet").firstElementChild.scrollTop=0}
function closeTypes(){$("tySheet").classList.remove("on")}
function renderTypes(){
  const own=ed.types.length,T=t("types");
  tyShown=[...ed.types,...builtinTypes()];
  const row=(y,k)=>`<div class="li"><button class="ty" data-pick="${k}"><b>${esc(y.name)}</b><span class="mut">${t("channels",y.channels.length)}: ${y.channels.map(c=>esc(c.type==="generic"?c.name:T[c.type]||c.name)).join(", ")}</span></button>${k<own?`<button class="b s" data-ren="${k}">✎</button><button class="b s d" data-dely="${k}">✕</button>`:""}</div>`;
  $("tyTitle").textContent=tyFor<0?t("pickNew"):t("pickChange",ed.fixtures[tyFor].name);
  $("tyList").innerHTML=`<h3>${t("ownTypes")}</h3>${own?tyShown.slice(0,own).map(row).join(""):`<p class="mut">${t("noTypes")}</p>`}
    <h3>${t("builtin")}</h3><p class="mut" style="margin:4px 0 0">${t("typicalNote")}</p>${tyShown.slice(own).map((y,k)=>row(y,k+own)).join("")}`;
}
// Adds a fixture of this type, or changes the type of the one the sheet was opened for
function useType(y){
  if(tyFor<0)addFixture(y.name,y);
  else{const f=ed.fixtures[tyFor];if(!confirm(t("confirmLoadType",f.name,y.name)))return false;delete f.panDeg;delete f.tiltDeg;Object.assign(f,ranges(y));f.channels=copyCh(y.channels);renderSettings();toast(t("changed"))}
  closeTypes();return true;
}
function saveType(f){
  const n=(prompt(t("typeName"),f.name)||"").trim();if(!n)return;
  const y={name:n,...ranges(f),channels:copyCh(f.channels)},k=ed.types.findIndex(x=>x.name===n);
  if(k>=0){if(!confirm(t("confirmOverType",n)))return;ed.types[k]=y}
  else{if(ed.types.length>=MAXTYPES)return toast(t("maxTypes"));ed.types.push(y)}
  toast(t("typeSaved"));
}
$("tyClose").onclick=closeTypes;
$("tySheet").addEventListener("click",e=>{if(e.target===$("tySheet"))closeTypes()});
$("tyList").addEventListener("click",e=>{
  const d=e.target.dataset;
  if(d.pick!==undefined)useType(tyShown[d.pick]);
  else if(d.ren!==undefined){
    const y=ed.types[d.ren],n=(prompt(t("newName"),y.name)||"").trim();if(!n||n===y.name)return;
    const o=ed.types.findIndex(x=>x.name===n);
    if(o>=0){if(!confirm(t("confirmOverType",n)))return;ed.types.splice(o,1)}
    y.name=n;renderTypes();toast(t("changed"));
  }else if(d.dely!==undefined){
    if(!confirm(t("confirmDelType",ed.types[d.dely].name)))return;ed.types.splice(+d.dely,1);renderTypes();toast(t("changed"));
  }
});
/* Fixture profiles of QLC+ (.qxf, an XML file): every mode becomes a type */
const QX_COL={Red:"red",Green:"green",Blue:"blue",White:"white",Amber:"amber",UV:"uv"};
// One channel -> {name, type, def, fade}. The preset tells what it does; older files only have a group and a color.
function qxChannel(c){
  const kid=n=>[...c.children].find(e=>e.localName===n),g=kid("Group"),P=c.getAttribute("Preset")||"",name=(c.getAttribute("Name")||"").trim();
  const group=g?g.textContent.trim():"",fine=/Fine$/.test(P)||!!g&&g.getAttribute("Byte")==="1",col=kid("Colour")?kid("Colour").textContent.trim():"";
  const caps=[...c.children].filter(e=>e.localName==="Capability").map(e=>({a:+e.getAttribute("Min")||0,b:+e.getAttribute("Max")||0,p:e.getAttribute("Preset")||"",s:e.textContent.trim()}));
  let type="generic",m;
  if(/^PositionPan/.test(P)||!P&&group==="Pan")type=fine?"panfine":"pan";
  else if(/^PositionTilt/.test(P)||!P&&group==="Tilt")type=fine?"tiltfine":"tilt";
  else if(fine);                                                           // the fine half of anything else stays a plain slider
  else if(/^((red|green|blue)[ -]*)?lasers?([ -]*(on|off|dimmer|dimming|intensity|on ?\/ ?off|source on|red|green|blue|\d))?$/i.test(name.replace(":","")))type="laser";
  else if((m=/^Intensity(Red|Green|Blue|White|Amber|UV)$/.exec(P)))type=QX_COL[m[1]];
  else if(/^Intensity(Master)?Dimmer$/.test(P))type="dimmer";
  else if(P==="ShutterStrobeSlowFast"||P==="ShutterStrobeFastSlow"||group==="Shutter")type=/iris/i.test(name)||/^ShutterIris/.test(P)?"iris":"strobe";
  else if(/^Speed(PanTilt|Pan|Tilt)/.test(P)||group==="Speed"&&/pan|tilt|p\s*\/\s*t|x\s*\/\s*y|movement|moving/i.test(name))type="speed";
  else if(!P&&group==="Intensity")type=QX_COL[col]||(!col||col==="Generic"?"dimmer":"generic");
  else if(!P&&group==="Colour"||P==="ColorWheel"||P==="ColorMacro")type="color";
  else if(/^Beam(Focus|Zoom)/.test(P))type=/^BeamFocus/.test(P)?"focus":"zoom";
  else if(/^ShutterIris/.test(P))type="iris";
  else if(/^Gobo(Index|Shake)/.test(P)||!P&&group==="Gobo"&&/rot|index|speed|shake/i.test(name))type="goborot";
  else if(P==="GoboWheel"||P==="GoboMacro"||!P&&group==="Gobo")type="gobo";
  else if(/^Prism/.test(P)||group==="Prism")type=/^PrismRotation/.test(P)||/rot|index|speed/i.test(name)?"prismrot":"prism";
  else if(!P&&(group==="Beam"||group==="Effect")&&/focus|zoom|iris|frost/i.test(name))type=/focus/i.test(name)?"focus":/zoom/i.test(name)?"zoom":/iris/i.test(name)?"iris":"frost";
  else if(group==="Maintenance"||group==="Effect")type="function";
  const own=c.getAttribute("Default"),light=["dimmer","laser",...Object.values(QX_COL)].includes(type);
  let def=type==="pan"||type==="tilt"?128:own===null&&/^Speed(PanTilt|Pan|Tilt)SlowFast$/.test(P)?255:light||own===null?0:Math.max(0,Math.min(255,Math.round(+own)||0)),open=0;
  if(type==="strobe"){                                                     // many shutters are closed at 0
    const o=caps.find(x=>x.p==="ShutterOpen")||caps.find(x=>/^(shutter |led )?open|no strobe|strobe off/i.test(x.s));
    open=o&&o.a>0?Math.min(255,Math.round((o.a+o.b)/2)):0;if(own!==null)open=def;def=0;
  }
  return {name:name.slice(0,40)||t("types")[type],type,def,fade:light&&type!=="laser"||/^(pan|tilt)/.test(type),open};
}
function parseQxf(text){
  const d=new DOMParser().parseFromString(text,"application/xml"),R=d.documentElement;
  if(!R||R.localName!=="FixtureDefinition")return null;
  const kids=(e,n)=>[...e.children].filter(x=>x.localName===n),txt=n=>kids(R,n)[0]?kids(R,n)[0].textContent.trim():"";
  const chans={};kids(R,"Channel").forEach(c=>chans[c.getAttribute("Name")]=c);
  const title=[txt("Manufacturer"),txt("Model")].filter(Boolean).join(" ").slice(0,40)||t("fixture"),all=kids(R,"Mode");
  const deg=(m,k,a,b)=>{for(const p of [...kids(m,"Physical"),...kids(R,"Physical")])for(const f of kids(p,"Focus")){const v=Math.round(+f.getAttribute(k));if(v>0)return Math.max(a,Math.min(b,v))}return 0};
  const modes=all.map(m=>{
    const list=kids(m,"Channel").sort((a,b)=>a.getAttribute("Number")-b.getAttribute("Number")).map(c=>c.textContent);
    const ch=list.map(n=>{const c=chans[n]||[...Object.values(chans)].find(x=>x.getAttribute("Name").trim()===n.trim());return c?qxChannel(c):{name:n.trim().slice(0,40),type:"generic",def:0,fade:false,open:0}});
    const has=x=>ch.some(c=>c.type===x),rgb=Object.values(QX_COL).some(has),n=x=>ch.filter(c=>c.type===x).length;
    let dims=0;
    const channels=ch.map(({open,...c})=>{
      if(c.type==="strobe"&&(rgb||has("dimmer")))c.def=open;               // without a dimmer or colors an open shutter would light up at once
      else if(c.type==="strobe"&&open)c.hi=open;                           // so only Highlight opens it
      if(c.type==="dimmer"&&dims++&&rgb)c.def=255;                         // further dimmers (of segments) stay open, the first one is the main one
      return c;
    });
    const o={name:title+(all.length>1?" · "+(m.getAttribute("Name")||"").trim().slice(0,24):""),mode:(m.getAttribute("Name")||"").trim(),channels,cells:n("pan")>1||n("red")>1||n("white")>1&&n("red")<1};
    if(has("pan")&&deg(m,"PanMax",90,720))o.panDeg=deg(m,"PanMax",90,720);
    if(has("tilt")&&deg(m,"TiltMax",90,360))o.tiltDeg=deg(m,"TiltMax",90,360);
    return o;
  }).filter(m=>m.channels.length);
  return modes.length?{title,modes}:null;
}
let qx=null;
function qxShow(q){
  qx=q;$("tyMain").style.display=q?"none":"";$("qxModes").style.display=q?"":"none";if(!q)return;
  const T=t("types");
  $("qxModes").innerHTML=`<h3>${esc(q.title)}</h3><p style="margin:6px 0 0"><b>${t("qxPick")}</b></p><p class="mut" style="margin:4px 0 0">${t("qxNote")}</p>`+q.modes.map((m,k)=>{
    const big=m.channels.length>32;
    return `<div class="li"><button class="ty" data-qx="${k}" ${big?"disabled":""}><b>${esc(m.mode||q.title)} · ${t("channels",m.channels.length)}</b><span class="mut">${big?t("qxMany"):m.channels.map((c,i)=>`${i+1} ${esc(c.name)}`+(c.type==="generic"||T[c.type].toLowerCase()===c.name.toLowerCase()?"":` (${T[c.type]})`)).join(", ")+(m.cells?`<br>⚠ ${t("qxCells")}`:"")}</span></button></div>`}).join("")+`<button class="b s" id="qxBk" style="margin-top:12px">${t("qxBack")}</button>`;
  $("tySheet").firstElementChild.scrollTop=0;
}
$("qxB").onclick=()=>$("qxF").click();
$("qxF").onchange=async e=>{
  const f=e.target.files[0];e.target.value="";if(!f)return;
  let q=null;try{if(f.size<3e6)q=parseQxf(await f.text())}catch(x){}
  if(q)qxShow(q);else toast(t("qxBad"));
};
$("qxModes").addEventListener("click",e=>{
  if(e.target.id==="qxBk")return qxShow(null);
  const k=e.target.dataset.qx;if(k===undefined||!qx)return;
  const m=qx.modes[k],y={name:m.name,...ranges(m),channels:copyCh(m.channels)},i=ed.types.findIndex(x=>x.name===y.name);
  if(!useType(y))return;
  if(i>=0)ed.types[i]=y;else if(ed.types.length<MAXTYPES)ed.types.push(y);  // kept for the next fixture of the same kind, if there is room
});
// The fields below the fixtures go into ed as they are typed, so drawing the tab again does not lose them
function readForm(){
  ed.autoplay=$("cAuto").value;ed.apSsid=$("cApS").value;ed.apPass=$("cApP").value;ed.staSsid=$("cStS").value;ed.staPass=$("cStP").value;ed.host=$("cHost").value;
  ed.artnet=$("cArt").checked;ed.led=$("cLed").checked;ed.artnetUni=Math.max(0,Math.min(32767,Math.round(+$("cUni").value)||0));
  ed.sacn=$("cSacn").checked;ed.sacnUni=Math.max(1,Math.min(63999,Math.round(+$("cSUni").value)||1));
}
["cAuto","cApS","cApP","cStS","cStP","cHost","cArt","cUni","cSacn","cSUni","cLed"].forEach(id=>["input","change"].forEach(ev=>$(id).addEventListener(ev,readForm)));
const bytes=x=>new Blob([x]).size;
$("cSave").onclick=async()=>{
  readForm();
  const c=copyCh(ed);
  c.apSsid=c.apSsid.trim()||"BeamPad";c.staSsid=c.staSsid.trim();
  c.host=c.host.normalize("NFD").replace(/[\u0300-\u036f]/g,"").replace(/[^a-z0-9]+/gi,"-").slice(0,32).replace(/^-+|-+$/g,"")||"beampad";   // it becomes a web address
  if(c.apPass&&(c.apPass.length<8||bytes(c.apPass)>63))return toast(t("pass8"));
  if(bytes(c.apSsid)>32||bytes(c.staSsid)>32)return toast(t("ssid32"));
  if(c.fixtures.reduce((a,f)=>a+f.channels.length,0)>512)return toast(t("max512"));
  if(bytes(JSON.stringify(c))>(info.maxBody||60000))return toast(t("tooBig"));   // the firmware refuses larger uploads
  const b=$("cSave"),map=Array.from({length:fixN},(x,k)=>fixMap.indexOf(k));
  let j,run=null;b.disabled=true;
  try{
    await rollback();
    if(map.some((x,k)=>x!==k))run=await remapFixtures(map);   // before the config, as that may restart the ESP32
    j=await post("/api/config",c);
  }catch(e){try{await rollback()}catch(x){}return}
  finally{b.disabled=false}
  cfg=c;cfgSrc=JSON.stringify(c);edit();
  calcOffs();vals=defVals();lastLocal=0;
  sel=sel.filter(i=>i<cfg.fixtures.length);if(!sel.length)sel=[0];
  if(run)setFx(run);
  renderAll();send({c:"state"});
  toast(j.restart?t("restarting"):t("settingsSaved"));
};
$("exp").onclick=()=>{
  const blob=new Blob([JSON.stringify({config:cfg,scenes,shows,pads,pals,groups,subs},null,1)],{type:"application/json"});
  const a=document.createElement("a");a.href=URL.createObjectURL(blob);a.download=`beampad-${new Date().toISOString().slice(0,10)}.json`;a.click();
};
$("impB").onclick=()=>$("imp").click();
$("imp").onchange=async e=>{
  const f=e.target.files[0];if(!f)return;
  e.target.value="";
  let d;try{d=JSON.parse(await f.text())}catch(x){}
  const lists=["groups","pals","scenes","shows","pads","subs"];
  if(!d||typeof d!=="object"||!(d.config||d.scenes)||d.config&&!(Array.isArray(d.config.fixtures)&&d.config.fixtures.length)||lists.some(k=>d[k]&&!Array.isArray(d[k])))return toast(t("badFile"));
  if(!confirm(t("confirmImport")))return;
  try{
    for(const k of lists)if(d[k])await post("/api/"+(k==="pals"?"palettes":k),d[k]);
    if(d.config)await post("/api/config",d.config);   // the last one, as it may restart the ESP32
    toast(t("restored"));
  }catch(x){}   // post() has shown the error
  setTimeout(reload,1500);
};
/* Firmware update over WiFi */
$("upB").onclick=()=>$("upF").click();
$("upF").onchange=async e=>{
  const f=e.target.files[0];e.target.value="";if(!f)return;
  if(!info.otaMax)return alert(t("noOta"));
  if(f.size>info.otaMax)return alert(t("notFw"));
  const buf=await f.arrayBuffer();
  // the firmware contains a marker with its version and chip (FW_MARK in main.cpp); 0xE9 starts every ESP32 image
  const m=new Uint8Array(buf)[0]===0xE9&&new TextDecoder("latin1").decode(buf).match(/BEAMPAD-FW\|([\w.-]+)\|(\w+)\|/);
  if(!m)return alert(t("notFw"));
  if(m[2]!==info.chip)return alert(t("wrongChip",m[2],info.chip));
  if(!confirm(t("confirmUpdate",info.fw,m[1])))return;
  const say=s=>$("upMsg").textContent=s;
  $("upP").style.display="";$("upB").disabled=true;$("upBar").value=0;say(t("uploading",0));
  try{await sendFw(buf,p=>{$("upBar").value=p;say(t("uploading",Math.round(p*100)))})}
  catch(x){say(t("upFail",x.message));$("upB").disabled=false;return}
  say(t("upWait"));
  let seen=null;
  for(const end=Date.now()+60000;Date.now()<end;){
    await new Promise(r=>setTimeout(r,3000));
    try{const d=await (await fetch("/api/data",{cache:"no-store",signal:AbortSignal.timeout(4000)})).json();seen=d.fw;
      if(d.fw===m[1]){say(t("upDone",d.fw));setTimeout(()=>location.reload(),1500);return}
    }catch(x){}
  }
  say(seen?t("upOld",seen):t("upGone"));$("upB").disabled=false;
};
function sendFw(buf,progress){
  return new Promise((ok,fail)=>{
    const x=new XMLHttpRequest();x.open("POST","/api/update");
    x.setRequestHeader("Content-Type","application/octet-stream");x.setRequestHeader("X-BeamPad","1");
    x.upload.onprogress=e=>progress(e.loaded/e.total);
    x.onload=()=>{let j={};try{j=JSON.parse(x.responseText)}catch(e){}j.ok?ok():fail(new Error(j.err||x.status))};
    x.onerror=()=>fail(new Error(t("noConn")));
    x.send(buf);
  });
}
$("rst").onclick=async()=>{if(confirm(t("confirmRestart"))){await post("/api/restart");toast(t("restartingNow"))}};
$("fac").onclick=async()=>{if(confirm(t("confirmFactory"))){await post("/api/factory");toast(t("factoryDone"))}};

/* ---------- ESP32 status (refreshed while the Settings tab is open) ---------- */
let stat=null,statBusy=false;
const dbm=r=>`${String(r).replace("-","−")}\u00a0dBm`;   // these two characters keep it on one line
const sigText=r=>`${t("stSigN")[r>=-60?0:r>=-70?1:r>=-80?2:3]} (${dbm(r)})`;
const kb=b=>b>=1048576?`${(b/1048576).toFixed(1)} MB`:`${Math.round(b/1024)} KB`;
function renderStat(){
  const s=stat;if(!s)return;
  const lv=s.temp>=85?2:s.temp>=70?1:0,m=Math.floor(s.up/60),li=(k,v)=>`<div class="stl"><span>${k}</span><b>${esc(v)}</b></div>`,
    has=s.temp!==undefined,ph=s.ap.rssi;
  $("stBox").innerHTML=`<div class="sts">
      ${has?`<div class="${["ok","warm","hot"][lv]}"><b>${s.temp} °C</b><span>${t("stTemp")}: ${t("stTempN")[lv]}</span></div>`:""}
      <div><b>${s.sta?dbm(s.sta.rssi):"–"}</b><span>${t("stSig")}</span></div>
      <div><b>${m>=1440?t("stUpD",Math.floor(m/1440),Math.floor(m/60)%24):m>=60?t("stUpH",Math.floor(m/60),m%60):t("stUpM",m)}</b><span>${t("stLoad")}</span></div></div>
    ${has&&lv===2?`<div class="warn">${t("stHot")}</div>`:""}${s.reset==="brownout"?`<div class="warn">${t("stBrown")}</div>`:""}
    ${has?li(t("stMax"),`${s.tempMax} °C`):""}
    ${li(t("stSta"),s.sta?`${s.sta.ssid} · ${s.sta.ip} · ${sigText(s.sta.rssi)}`:t("stNo"))}
    ${li(t("stAp"),`${s.ap.ip} · ${t("stPhones",ph.length)}${ph.length?` (${ph.map(dbm).join(", ")})`:""}`)}
    ${li(t("stCh"),s.ap.ch)}${li(t("stWs"),s.ws)}
    ${li(t("stDmx"),t("stFps",s.dmx)+(s.art?" · "+(s.src||"Art-Net"):""))}
    ${li(t("stHeap"),`${kb(s.heap)} / ${kb(s.heapSize)} · ${t("stLeast",kb(s.heapMin))}`)}
    ${li(t("stFs"),`${kb(s.fs)} / ${kb(s.fsSize)}`)}
    ${li(t("stReset"),t("stResetN")[s.reset]||s.reset)}
    ${li(t("stChip"),`${s.model} · ${s.mhz} MHz`)}
    ${has?`<p class="mut" style="margin-bottom:0">${t("stHelp")}</p>`:""}`;
  $("stCard").style.display="";
}
async function loadStat(){
  if(statBusy||document.hidden||$("upB").disabled||!$("t-set").classList.contains("act"))return;
  statBusy=true;
  try{stat=await (await fetch("/api/status",{cache:"no-store",signal:later(5000)})).json();renderStat();$("stBox").classList.remove("old")}
  catch(e){$("stBox").classList.add("old")}   // greyed out: these are the last known values
  finally{statBusy=false}
}
setInterval(loadStat,4000);

/* ---------- Navigation ---------- */
document.querySelectorAll("nav button").forEach(b=>b.onclick=()=>{
  document.querySelectorAll("nav button").forEach(x=>x.classList.toggle("act",x===b));
  document.querySelectorAll("section").forEach(s=>s.classList.toggle("act",s.id==="t-"+b.dataset.t));
  if(b.dataset.t==="set"){renderSettings();loadStat()}
  if(b.dataset.t==="pads"){padEditing=false;renderPads()}else releaseAll();
  window.scrollTo(0,0);
});
function renderAll(){renderLive();renderHl();renderPads();renderFx();renderScenes();renderShows();renderSettings();updStatus()}

applyI18n();
load().then(connect).catch(()=>{toast(t("noConn"));setTimeout(()=>location.reload(),3000)});
</script>
</body>
</html>
)HTML";
static const uint8_t ICON_PNG[] PROGMEM = {137,80,78,71,13,10,26,10,0,0,0,13,73,72,68,82,0,0,0,180,0,0,0,180,8,2,0,0,0,178,175,145,101,0,0,55,157,73,68,65,84,120,218,237,157,249,155,85,213,149,247,239,191,208,93,12,69,81,204,32,67,149,128,200,168,76,162,130,138,40,42,131,138,81,28,80,84,16,141,19,226,44,138,65,49,226,20,81,9,6,19,227,16,231,33,206,49,106,156,141,177,211,137,102,80,19,59,73,39,157,188,157,126,58,79,247,59,60,239,47,239,119,173,239,218,251,172,125,206,185,165,121,83,183,184,69,206,243,172,31,170,238,61,247,220,115,235,126,234,187,190,107,237,125,246,174,253,67,75,107,21,85,148,70,173,250,19,84,81,193,81,69,5,199,23,142,127,108,25,144,70,155,139,228,169,10,142,221,31,133,150,150,54,68,159,150,129,26,237,125,179,24,212,175,16,125,37,236,128,62,18,242,42,158,225,239,7,151,218,110,45,12,70,3,191,99,253,214,7,247,215,104,109,25,18,98,232,128,58,209,42,97,135,241,85,253,36,6,5,98,6,182,4,153,169,224,232,77,10,65,32,34,13,14,130,97,109,18,195,7,90,140,104,207,98,164,11,123,112,160,132,28,217,38,49,108,128,132,65,227,89,9,160,12,168,224,232,5,76,16,136,64,67,228,96,228,32,137,81,136,193,18,123,32,134,72,140,174,19,123,12,182,24,53,200,66,208,33,49,56,109,96,133,160,236,134,148,212,118,59,38,68,33,240,95,142,239,175,221,128,16,20,8,193,80,137,49,195,36,198,34,134,75,140,235,50,198,14,179,24,51,84,34,66,35,172,80,99,6,154,168,136,162,236,102,148,212,122,57,22,94,39,40,18,17,8,81,133,64,131,113,48,162,165,3,49,178,165,19,49,74,98,207,24,123,72,140,215,216,115,84,18,157,60,158,175,141,196,4,86,68,90,8,10,222,154,114,18,181,4,151,215,171,17,169,245,78,44,162,84,12,113,58,17,153,136,64,128,134,113,164,33,16,32,95,255,232,150,9,136,49,45,19,67,236,53,182,16,99,36,236,0,30,207,215,242,60,129,21,81,23,130,130,55,117,148,152,150,224,242,40,36,184,224,222,136,72,173,119,98,97,150,162,77,115,7,172,64,129,9,3,34,210,16,33,24,215,50,73,99,239,142,62,140,201,157,117,162,67,66,142,193,193,124,85,132,198,179,66,80,10,148,72,198,81,33,17,83,130,11,238,141,136,212,122,81,18,113,88,152,165,160,84,64,222,139,76,16,136,72,3,190,99,126,229,123,246,153,130,24,223,103,170,198,180,9,93,198,120,9,57,146,175,10,208,120,86,12,148,2,37,81,72,196,148,48,215,4,68,122,77,162,233,5,112,68,111,65,181,136,25,68,45,133,72,5,228,189,148,9,2,161,223,171,124,193,250,125,79,159,40,49,99,47,137,125,16,147,44,246,45,132,60,190,151,197,140,137,18,211,39,72,76,83,86,166,146,21,130,82,70,73,20,146,44,215,4,21,49,47,82,193,241,183,10,134,86,34,98,57,93,18,25,197,12,50,92,176,16,169,40,99,34,3,34,208,96,16,236,221,103,38,98,114,159,89,136,41,18,179,187,140,89,60,146,175,34,52,56,85,96,197,64,193,219,21,41,9,66,98,185,134,42,194,68,211,95,36,4,136,52,123,150,169,53,179,96,132,60,66,203,57,34,170,5,177,24,21,176,72,117,130,201,34,2,1,26,246,157,172,52,224,203,158,138,232,59,103,154,196,92,196,244,190,251,197,152,225,194,63,206,35,241,18,188,112,170,18,163,184,128,21,17,24,130,130,183,195,155,42,37,153,150,4,33,241,136,136,138,104,81,131,44,51,52,102,153,10,142,191,90,48,66,49,34,246,130,150,51,36,145,76,45,2,22,147,105,35,84,39,34,19,1,136,64,131,18,48,15,177,79,223,253,17,251,246,61,32,198,204,190,7,230,194,63,203,227,249,218,128,139,176,66,80,168,40,129,18,106,9,132,100,178,71,132,42,194,68,67,187,74,35,210,223,178,76,147,74,72,173,89,29,134,9,6,164,88,91,88,163,163,183,240,88,116,26,22,146,59,224,12,10,76,24,16,138,194,254,17,130,89,125,231,35,102,247,93,48,187,159,196,156,126,7,149,6,159,197,97,60,222,65,99,172,16,148,2,37,146,113,84,72,196,148,20,16,17,47,162,21,13,179,140,73,72,115,186,144,90,19,166,18,58,12,47,24,195,131,229,172,131,197,62,204,29,101,76,28,64,26,136,2,190,242,185,253,14,70,236,215,239,16,198,188,126,11,187,136,120,24,95,101,196,40,46,4,165,140,18,201,56,42,36,37,136,208,174,226,227,164,18,66,23,210,116,124,212,154,45,149,192,207,59,135,65,193,232,96,37,2,175,71,111,81,192,66,164,2,82,95,194,68,0,66,191,99,249,190,247,239,119,40,226,128,126,139,52,14,59,144,209,255,240,124,232,227,7,72,200,145,124,149,226,178,144,172,16,148,50,74,162,144,36,136,208,139,224,35,176,162,97,150,161,81,13,46,164,233,82,76,173,249,200,144,74,181,84,48,58,90,164,12,65,82,247,88,76,21,44,68,42,246,233,59,175,192,68,6,4,190,96,66,48,95,98,241,2,137,35,14,178,56,146,113,176,198,65,89,200,179,11,36,22,207,151,48,104,200,10,65,193,91,20,40,9,66,146,71,68,139,154,150,189,75,37,4,31,25,31,188,217,248,168,53,13,25,98,50,152,74,224,234,135,5,50,162,96,176,18,129,227,163,183,8,106,65,44,68,42,152,59,130,78,128,9,252,175,171,54,4,26,200,129,18,112,212,33,253,151,32,22,74,44,93,216,186,244,208,66,224,65,121,74,15,67,224,37,129,27,99,5,167,197,201,241,22,120,35,165,68,181,68,51,14,133,132,136,80,69,232,69,38,132,138,38,74,8,249,24,102,133,140,164,152,96,65,154,130,143,90,19,144,145,152,12,159,74,162,96,196,60,50,73,4,99,102,76,34,25,22,34,21,7,211,67,168,78,68,38,8,196,81,134,130,124,241,203,22,73,44,63,76,226,104,198,225,173,199,228,34,62,133,195,22,73,44,195,11,149,24,99,5,167,197,201,29,37,212,18,8,201,193,20,18,135,136,36,26,181,171,46,203,56,9,113,41,38,179,32,248,179,236,114,62,106,187,150,12,103,63,243,38,99,180,52,181,88,166,154,96,88,30,9,222,34,98,49,215,176,176,220,145,103,194,128,88,30,57,88,220,122,44,226,136,214,21,71,12,144,56,114,192,113,165,193,103,113,24,143,143,196,224,84,4,37,79,137,102,28,21,18,49,37,17,17,122,17,92,118,200,50,38,33,248,104,248,128,248,152,69,11,18,45,234,174,229,163,214,60,100,12,109,25,93,76,37,116,24,248,159,155,108,130,49,87,177,216,31,9,94,147,136,195,162,255,225,204,29,69,38,8,4,190,102,126,235,71,13,248,18,98,201,128,227,17,75,7,156,208,69,240,24,30,111,196,40,43,4,165,64,137,100,28,21,18,67,68,84,164,239,2,245,34,98,87,67,150,137,18,82,146,98,134,54,19,31,181,38,200,38,210,201,40,144,65,239,41,77,173,73,78,48,246,17,44,68,48,144,224,153,68,28,22,34,21,144,253,60,19,170,13,164,65,191,242,149,203,6,172,92,222,118,162,198,73,71,103,113,178,11,123,112,185,132,28,137,151,44,149,56,129,172,80,87,242,148,100,66,18,17,97,162,57,72,237,170,101,25,74,8,62,20,62,26,62,32,62,38,62,108,142,143,193,142,143,93,152,95,106,187,202,129,214,35,35,154,140,152,74,242,130,161,121,68,189,133,37,145,128,133,72,5,44,66,129,9,5,162,77,128,32,4,199,180,157,124,108,219,41,136,21,109,171,86,12,68,156,138,56,206,197,10,139,85,56,128,71,30,19,160,17,80,218,4,20,156,182,64,9,17,89,74,68,152,104,212,177,46,100,150,201,73,136,75,49,102,65,234,243,177,107,252,105,109,87,213,38,197,108,98,246,179,15,201,96,177,234,83,73,38,24,180,156,168,45,153,68,168,22,148,138,35,90,143,117,58,1,38,40,15,0,66,105,24,184,74,191,254,211,190,36,177,250,120,137,211,17,39,20,226,120,139,213,95,146,56,237,56,9,193,69,65,57,5,39,196,105,113,114,165,36,104,73,16,18,167,34,240,34,102,87,163,132,208,133,4,62,102,226,99,226,195,178,17,66,139,90,204,47,187,170,126,233,105,56,66,63,131,181,73,41,25,176,159,102,50,166,246,157,29,82,137,56,140,76,48,52,143,160,182,60,196,176,88,174,88,152,84,64,252,153,56,2,19,171,86,24,16,171,3,7,103,172,108,63,19,113,98,251,26,196,73,22,107,93,200,35,124,150,71,226,37,36,6,39,193,169,112,66,156,54,80,194,164,19,132,164,117,69,84,17,245,34,150,101,50,9,81,23,18,82,140,89,16,229,99,106,29,62,88,223,74,255,99,119,134,163,165,165,141,157,46,146,49,36,151,77,148,140,137,25,25,115,50,50,66,42,65,34,167,96,28,2,193,104,93,186,40,36,145,12,139,182,149,16,127,38,142,132,137,246,51,72,3,57,56,185,253,172,83,16,131,214,33,86,73,156,93,136,117,124,22,135,225,96,18,67,86,112,170,148,18,38,157,147,52,221,24,34,76,52,184,60,181,171,81,66,146,20,227,44,136,89,212,200,71,204,47,67,50,62,164,63,214,195,253,245,90,15,143,155,176,7,26,251,25,117,200,48,251,137,12,237,83,9,82,120,42,24,71,211,91,228,176,128,81,64,10,136,76,156,216,126,102,6,132,114,112,170,196,57,167,13,250,50,98,53,98,240,185,229,161,7,32,112,240,169,74,12,94,238,64,241,148,156,186,66,132,36,65,132,94,132,89,38,147,144,124,138,241,22,181,132,143,216,255,96,255,180,135,199,95,106,61,92,184,234,64,43,123,160,32,163,131,181,73,112,160,57,50,18,147,161,169,132,14,195,4,131,121,4,41,95,147,72,130,5,82,64,208,137,181,248,215,135,12,68,32,240,173,159,62,248,60,196,25,131,207,71,156,57,248,130,16,23,186,176,7,121,12,143,199,11,29,40,162,40,56,185,105,73,138,136,216,17,245,34,49,203,136,132,168,81,197,71,208,20,147,88,16,207,135,249,143,172,126,97,255,131,253,245,97,61,92,220,214,122,208,106,136,9,213,33,120,233,142,143,16,50,246,100,213,154,35,99,70,66,134,152,140,152,74,14,109,93,138,116,190,24,100,4,193,64,202,215,36,146,96,129,255,108,167,19,231,172,30,68,32,140,134,53,67,46,92,51,100,253,90,137,139,206,178,216,176,206,197,89,18,242,248,90,137,245,107,36,46,36,43,167,43,43,56,33,78,235,180,36,65,228,88,67,228,68,39,33,116,33,89,138,193,135,194,71,115,22,53,207,71,168,111,217,31,227,248,75,102,78,119,31,56,130,213,136,38,20,100,140,27,101,100,76,234,180,170,53,243,25,158,140,96,50,146,84,18,5,67,243,136,120,11,20,20,57,44,156,78,40,16,131,47,140,52,224,235,63,123,232,197,136,115,134,94,162,113,233,151,11,113,142,132,60,203,35,149,152,192,138,74,11,78,27,181,164,128,136,120,17,181,171,153,132,248,20,163,133,174,88,16,207,71,244,31,90,191,176,255,33,253,49,237,159,202,248,156,55,167,61,147,92,106,61,149,80,50,171,225,202,19,246,64,217,207,176,218,196,249,140,60,25,135,183,30,13,149,142,130,113,180,9,198,105,40,56,87,138,183,72,176,96,226,80,157,88,239,128,48,20,206,29,122,217,185,195,46,63,79,226,10,196,249,22,87,106,200,207,231,89,92,142,195,112,48,113,57,91,89,33,40,56,109,208,146,243,60,34,154,104,224,69,196,174,226,242,142,246,18,34,41,166,11,62,172,126,209,250,150,253,49,246,215,39,56,115,42,230,163,191,154,143,30,72,46,181,30,72,40,218,239,146,57,93,193,106,68,19,202,238,248,12,246,51,88,155,148,146,177,72,200,200,167,146,21,3,87,81,48,212,114,174,85,44,206,142,88,80,42,4,11,85,8,2,65,26,64,192,5,136,225,87,93,56,124,35,98,189,196,213,133,216,200,103,113,216,5,10,141,177,98,160,92,130,211,158,21,132,196,33,34,137,70,189,72,148,144,124,138,81,11,82,206,7,235,23,246,63,180,127,202,241,23,111,78,153,92,134,245,239,145,228,82,235,177,132,50,216,18,138,55,161,44,79,172,7,202,170,149,14,180,62,25,146,74,80,61,34,181,227,191,243,132,32,24,171,20,11,232,188,195,98,131,38,14,232,132,48,1,49,192,119,124,161,2,129,239,254,162,225,215,108,64,140,216,132,184,120,196,181,165,193,103,113,24,14,198,75,148,21,130,34,148,224,180,170,37,64,100,67,68,132,137,6,23,67,9,57,193,36,68,202,93,92,54,46,190,62,31,226,79,89,223,178,63,166,253,117,45,94,130,57,197,159,78,39,127,244,92,114,169,245,72,66,25,22,19,10,7,226,145,77,189,9,101,15,148,253,12,173,77,74,201,48,147,17,200,160,195,160,96,152,229,132,206,123,44,84,42,84,39,134,95,5,37,184,104,248,213,4,2,95,252,37,35,190,114,233,136,205,151,142,220,124,217,200,235,98,92,62,242,122,132,127,4,7,224,48,28,108,172,8,40,34,42,56,33,181,228,220,20,17,245,34,102,87,41,33,184,72,92,106,228,99,153,240,113,124,145,15,245,167,135,176,255,193,254,105,106,78,39,113,112,223,37,151,97,61,144,92,106,141,150,13,87,161,100,9,37,90,13,154,80,118,199,181,7,106,85,171,214,38,244,25,69,50,78,35,25,39,183,175,93,69,50,40,24,67,46,140,73,132,88,168,84,152,78,92,60,98,19,129,184,76,129,0,4,87,140,220,114,197,168,45,87,142,186,65,227,171,87,185,184,82,66,30,199,1,56,44,16,19,65,217,20,181,228,130,12,17,75,52,184,12,74,136,150,51,112,33,145,143,211,138,124,4,255,97,245,45,62,62,254,8,236,175,7,115,26,205,71,150,92,92,229,210,88,241,168,53,84,54,66,203,203,18,10,43,148,208,239,178,65,181,88,158,104,15,148,157,46,86,173,234,64,53,155,4,50,196,126,210,100,196,84,18,5,67,45,231,37,33,137,24,22,81,39,34,16,17,133,141,163,110,220,184,199,214,171,37,110,186,166,16,87,75,108,197,1,56,44,226,18,65,137,90,66,68,84,69,36,209,224,2,214,57,9,113,41,70,44,72,176,168,228,131,249,133,254,84,251,31,253,14,155,39,124,28,28,139,23,14,206,225,15,197,206,88,168,92,58,88,185,196,182,88,227,196,163,214,224,198,134,181,188,134,171,108,48,161,116,134,132,50,69,19,74,180,26,218,29,103,15,148,253,140,88,155,228,200,88,147,146,1,135,65,193,184,244,92,245,22,23,74,18,1,22,80,139,107,85,42,4,11,124,181,4,2,95,185,126,253,55,111,218,227,230,107,71,223,162,113,235,87,44,110,211,144,159,175,149,144,103,113,216,53,18,202,138,129,114,3,17,193,201,21,17,170,8,18,205,21,184,0,92,6,46,6,151,132,11,75,249,88,227,249,48,255,209,186,66,235,91,246,199,22,31,32,124,44,76,205,135,37,151,206,144,92,180,114,177,182,24,254,188,13,109,123,212,26,42,27,57,31,26,43,20,159,80,82,171,33,221,241,133,253,151,178,159,193,218,36,102,19,79,6,242,122,76,37,72,249,168,32,240,191,203,60,162,73,36,170,197,22,195,66,153,32,16,228,96,243,152,175,93,39,113,251,245,18,219,10,113,251,117,18,95,195,97,36,38,128,114,19,78,21,16,217,18,85,4,111,26,178,12,36,132,46,36,164,152,65,231,22,248,160,63,149,250,133,253,15,237,159,202,40,127,206,124,184,228,146,85,46,169,51,109,160,120,212,26,47,27,121,31,26,43,20,159,80,162,213,88,40,38,116,57,59,93,172,90,163,3,141,217,196,145,17,83,201,21,23,152,96,108,138,73,132,88,80,42,54,41,19,155,71,223,134,239,155,52,108,25,123,199,13,18,119,126,85,226,174,66,220,121,131,196,29,56,44,176,242,181,205,74,9,78,69,33,241,42,130,55,101,150,193,101,224,98,152,98,112,121,5,62,50,127,202,250,150,253,49,237,175,123,243,145,36,151,80,185,228,157,105,163,197,163,214,147,178,1,99,21,154,161,76,40,243,210,132,18,173,198,49,71,14,88,177,100,192,241,236,103,116,65,6,189,167,166,18,19,12,72,189,120,139,81,91,34,22,148,138,205,202,196,150,49,219,240,125,227,139,191,113,236,93,55,142,219,190,117,220,215,17,55,141,219,33,209,177,227,102,13,252,192,71,248,44,14,187,209,88,185,99,139,82,162,90,34,66,18,17,193,219,225,77,153,101,40,33,231,7,151,218,5,31,236,127,104,255,52,154,83,49,31,105,114,177,202,37,180,77,123,84,60,106,13,40,82,74,100,35,140,161,72,99,3,38,107,106,144,13,152,243,36,161,56,171,1,215,198,78,151,54,64,89,155,136,207,72,200,24,118,217,249,46,149,160,242,164,96,192,28,100,106,65,44,84,36,110,28,119,23,105,80,14,238,190,165,227,27,183,118,236,188,181,83,226,182,206,123,98,240,17,60,133,3,112,216,205,29,198,10,94,142,147,168,150,24,34,84,17,188,29,37,4,23,224,248,184,18,151,231,249,8,254,131,245,203,106,246,199,150,57,243,177,176,53,77,46,90,185,72,219,212,156,169,180,61,56,230,82,20,143,150,6,136,71,173,7,138,148,58,178,193,102,168,85,40,172,93,153,80,156,213,144,30,232,202,246,51,78,210,170,85,29,104,9,25,27,134,95,195,84,130,106,130,130,161,222,34,195,66,164,66,117,2,95,51,129,80,8,190,249,181,206,111,222,190,231,183,16,219,246,188,55,23,124,28,7,220,38,113,79,0,133,136,108,255,170,67,4,111,132,183,51,9,9,46,100,67,25,31,167,27,31,236,127,156,241,165,204,156,154,249,192,199,183,202,86,43,151,57,154,92,232,76,235,137,71,67,203,150,90,227,122,27,185,34,133,110,67,100,163,239,108,142,187,210,135,30,208,111,81,168,80,152,80,142,99,66,241,38,244,20,33,227,28,152,255,53,131,233,64,153,77,82,50,44,149,80,48,196,91,104,18,17,44,110,18,44,68,39,240,53,19,8,124,253,119,236,249,237,59,198,223,119,167,196,253,119,21,226,78,137,251,112,0,14,35,43,10,202,61,212,146,155,20,17,81,145,49,219,174,83,199,138,55,197,91,51,197,228,249,48,255,113,209,26,171,95,164,63,230,205,105,72,46,199,49,185,132,202,197,156,105,24,179,141,226,81,44,91,26,213,243,168,53,98,36,69,91,162,121,217,24,95,144,13,231,67,89,161,152,108,132,132,146,89,13,118,186,180,159,193,218,196,124,134,39,131,169,4,86,0,182,17,255,211,234,45,238,218,154,98,65,38,240,173,227,235,223,62,225,129,237,19,30,252,250,132,7,119,76,248,142,196,196,135,178,208,71,240,212,118,137,7,238,34,40,74,137,71,4,39,199,91,220,64,9,25,125,219,181,33,197,20,248,160,63,101,125,123,1,251,99,209,124,232,248,173,37,23,173,92,100,230,7,254,32,222,153,122,241,24,95,46,30,13,25,109,169,53,32,167,112,78,185,181,68,243,178,17,221,134,147,13,231,67,143,43,75,40,102,66,165,211,101,85,171,57,208,18,50,36,149,68,193,208,36,210,185,211,97,33,76,16,136,187,39,62,116,247,196,135,191,49,241,145,157,123,33,30,45,196,35,120,10,7,220,173,172,40,40,15,224,229,17,17,156,22,39,199,91,80,66,240,166,154,98,242,124,208,127,104,253,194,254,199,250,104,78,139,201,37,138,199,33,5,241,72,157,71,38,30,108,152,226,15,142,63,123,183,103,150,90,119,231,148,18,43,218,209,103,239,208,219,72,100,99,94,34,27,226,67,101,150,70,168,80,92,66,145,102,23,114,246,58,177,26,218,207,24,126,21,29,104,74,134,152,12,232,60,12,193,214,113,219,241,159,77,111,129,140,224,176,16,38,190,49,241,97,124,247,247,236,245,232,55,247,122,236,155,147,30,255,214,164,39,16,247,186,224,35,120,10,7,220,99,160,8,37,120,121,68,4,167,165,23,81,9,81,23,98,124,220,234,249,160,63,213,250,86,251,99,102,62,164,57,230,146,139,138,135,38,23,115,166,65,60,230,149,136,7,123,30,245,108,105,91,147,194,209,39,155,183,145,203,41,108,137,102,189,13,22,41,245,100,99,133,200,6,43,148,44,161,152,213,208,78,215,250,225,87,179,54,161,3,141,154,161,100,88,42,137,130,129,140,176,125,124,196,194,152,80,26,158,252,246,222,136,167,238,219,251,105,196,253,147,191,27,131,143,224,41,28,128,195,4,20,165,68,181,68,17,25,15,68,238,139,18,18,83,204,22,167,31,244,167,172,95,164,255,33,230,244,114,154,15,159,92,240,49,241,97,87,116,45,30,161,108,97,207,131,13,211,162,45,197,31,31,95,65,51,194,161,57,101,80,89,78,137,35,41,89,75,148,189,13,22,41,5,217,48,31,122,82,251,26,86,40,76,40,209,106,172,135,213,24,177,137,253,12,58,208,34,25,81,48,212,91,60,184,67,213,66,176,80,157,192,87,78,26,30,152,252,12,226,193,41,207,126,103,202,115,185,192,131,124,150,172,224,37,212,18,69,228,97,156,16,167,189,203,73,72,145,15,250,83,246,63,180,63,230,205,199,250,51,178,202,197,156,41,62,120,65,60,88,182,88,207,131,13,83,78,245,96,77,91,150,89,6,117,99,102,169,53,56,167,176,95,94,180,162,177,183,81,34,27,199,59,217,96,66,57,43,36,148,11,53,161,32,151,179,159,33,85,171,57,80,102,147,60,25,240,10,119,107,18,161,90,80,39,4,136,201,2,196,67,83,158,127,120,234,11,136,71,166,190,152,11,62,142,3,4,148,201,2,10,181,132,42,130,19,226,180,95,47,231,67,253,135,213,47,91,217,255,8,230,195,146,75,168,108,207,139,226,113,124,153,120,224,143,195,158,7,254,92,69,91,138,63,44,254,188,13,205,44,181,238,174,83,114,57,37,14,179,137,21,69,73,54,83,172,40,39,122,177,37,154,245,54,150,181,173,140,110,163,40,27,40,8,99,66,137,86,99,211,30,55,127,197,106,147,148,140,241,32,67,82,73,20,140,123,85,45,168,19,100,2,4,60,58,237,165,199,166,125,239,177,105,47,63,62,29,241,125,23,47,227,65,60,133,3,8,10,94,66,45,193,73,112,170,40,33,120,11,188,17,222,206,243,161,254,244,118,169,111,247,184,217,155,15,75,46,117,197,131,206,99,165,239,121,176,97,138,63,215,108,17,15,173,105,147,204,50,169,144,89,186,179,102,169,117,119,203,188,110,78,153,214,119,206,62,125,231,197,10,118,126,255,195,15,238,127,228,161,173,75,57,46,191,68,134,81,88,164,228,101,35,248,80,173,93,93,66,161,9,189,78,171,214,27,233,64,59,119,6,205,120,96,135,145,97,130,129,236,64,181,16,44,148,9,16,240,196,244,239,63,57,227,149,39,103,188,250,148,196,107,79,107,60,37,241,234,147,18,175,60,97,160,124,15,47,193,11,169,34,56,21,37,4,39,151,20,67,62,84,63,232,63,180,126,185,3,23,70,115,234,147,11,43,23,239,76,189,243,192,199,199,31,1,127,138,48,154,207,134,169,175,105,231,77,251,156,204,210,157,221,176,90,3,122,95,185,58,37,201,41,57,43,186,168,117,217,226,214,99,98,111,35,12,163,88,145,146,147,141,139,130,108,100,9,37,88,13,148,148,40,28,96,15,153,77,114,100,60,0,50,32,24,83,159,135,12,40,22,194,4,8,120,122,159,215,190,187,207,15,158,217,231,245,103,246,125,227,89,23,248,21,15,226,41,28,160,160,188,130,151,8,34,83,95,196,73,84,66,138,124,72,126,17,127,218,177,19,23,19,205,71,76,46,161,114,41,17,15,150,45,113,192,37,244,60,56,85,44,177,165,133,204,146,171,89,186,185,27,214,93,112,196,222,215,200,161,45,163,211,150,121,90,167,36,86,116,201,97,173,203,105,69,217,18,101,111,227,228,246,181,167,14,58,91,139,148,232,54,50,217,208,10,5,181,43,18,202,173,80,111,90,13,109,115,73,109,162,62,35,35,227,62,33,227,25,10,6,114,132,170,5,177,16,38,158,221,247,205,231,102,190,245,188,196,219,47,72,188,163,241,246,243,18,111,225,41,28,128,195,112,48,94,130,23,226,229,143,6,9,209,20,147,241,161,249,229,126,92,0,46,3,23,19,204,7,146,11,196,227,102,92,176,84,46,169,120,224,163,225,3,106,217,194,1,23,246,60,172,97,170,182,52,12,213,170,45,197,159,174,80,179,248,110,88,156,62,216,109,227,44,181,238,51,28,86,196,14,107,25,83,232,125,229,234,20,105,111,196,156,146,179,162,39,182,159,121,202,160,179,114,178,113,190,115,27,148,13,148,3,210,32,15,9,133,86,3,229,37,29,40,12,65,208,140,72,6,5,67,177,216,87,176,192,215,255,194,172,119,94,156,245,238,75,179,222,123,105,246,123,223,155,253,195,24,248,21,15,226,41,28,240,60,17,217,87,16,193,203,113,18,156,42,242,17,244,227,81,250,83,92,64,52,31,184,176,45,146,92,88,185,100,226,129,15,114,126,137,120,176,97,154,179,165,150,89,216,240,40,212,44,185,110,152,47,104,155,6,142,122,134,163,163,37,246,190,102,166,45,243,164,78,241,57,37,88,209,179,99,111,227,156,161,151,176,72,217,48,252,154,75,165,72,137,178,193,10,5,9,69,100,131,9,101,251,132,7,80,100,238,20,50,30,103,54,33,25,200,8,112,15,248,239,71,166,64,214,32,22,47,205,122,23,28,188,60,231,253,239,207,249,209,43,115,62,120,101,174,139,57,31,224,65,60,37,160,100,136,188,241,93,147,16,73,49,129,15,230,151,199,241,166,90,223,62,192,228,162,205,83,169,108,113,145,184,84,138,199,229,34,30,236,169,179,108,201,122,30,218,48,117,182,84,51,75,161,102,241,221,176,48,3,168,145,182,163,187,224,240,131,109,121,195,49,165,207,172,233,125,231,166,189,175,92,157,146,203,41,153,21,253,242,208,75,217,219,200,201,198,230,84,54,92,66,145,170,21,5,197,253,129,140,71,141,12,216,11,10,198,219,47,6,44,0,193,171,115,255,233,181,253,126,252,131,253,254,89,227,39,26,242,51,30,196,83,56,128,136,224,37,120,33,94,142,147,224,84,79,56,253,192,27,73,253,34,201,229,17,151,92,50,241,216,92,34,30,236,121,228,108,105,150,89,240,7,41,212,44,190,27,38,211,7,203,108,135,13,194,117,87,183,163,214,125,110,52,235,112,248,49,122,111,56,74,122,95,54,169,199,234,20,201,41,237,103,149,89,81,235,109,176,72,137,110,35,147,141,241,34,27,119,79,124,136,9,5,5,39,202,10,152,71,245,25,212,140,215,159,219,247,77,88,10,228,139,151,103,27,22,128,224,245,121,63,121,99,222,79,223,220,255,195,55,247,255,232,45,141,55,37,62,196,131,120,10,7,24,34,179,223,199,11,241,242,231,140,15,230,151,151,196,159,78,126,22,111,23,146,139,138,199,120,47,30,209,121,88,217,194,158,71,137,45,213,161,56,87,179,200,12,245,98,55,44,181,29,217,32,92,218,237,232,30,79,90,235,110,55,154,116,205,195,24,125,61,195,225,122,95,105,157,146,207,41,193,138,178,183,177,121,244,109,91,198,110,43,151,13,75,40,176,26,82,155,192,66,62,105,217,68,201,152,253,158,8,198,220,15,32,12,248,238,223,156,247,33,104,120,251,128,159,189,115,192,207,223,57,240,23,239,106,224,7,252,138,7,5,148,121,31,226,48,28,140,151,224,133,120,57,78,162,250,65,255,241,50,222,2,111,68,243,129,183,174,35,30,218,19,99,207,35,179,165,73,102,241,53,11,254,20,105,55,172,158,237,144,65,184,66,31,189,59,61,105,173,219,219,95,35,91,58,156,27,181,174,121,161,195,81,106,56,194,24,172,25,14,169,83,74,115,10,92,222,13,161,72,137,110,131,178,113,47,101,99,202,179,180,26,79,78,127,229,105,243,25,111,139,102,204,121,159,130,1,97,80,44,126,14,26,222,59,240,227,31,206,255,228,125,137,79,53,62,193,175,120,16,79,225,0,28,134,131,41,33,194,199,172,247,52,191,188,33,254,116,250,43,52,31,120,59,105,142,121,241,8,206,131,61,177,235,234,100,150,80,179,68,219,177,22,127,132,58,182,35,233,118,184,62,122,244,164,221,223,10,235,46,56,108,198,104,58,76,95,238,70,67,135,195,55,70,101,60,165,204,112,88,157,114,201,136,107,11,57,197,122,27,177,72,65,61,25,101,227,161,41,49,161,188,134,66,3,118,18,166,65,178,201,220,15,2,25,80,11,193,2,40,252,104,193,175,62,56,232,215,255,36,241,153,198,175,241,43,30,124,95,17,193,97,56,152,124,136,126,204,126,95,253,199,91,56,45,78,110,201,37,17,143,172,108,137,61,143,66,102,177,154,5,31,176,104,59,194,56,139,111,149,74,183,163,212,147,106,43,204,15,223,203,172,210,238,42,88,254,118,56,252,116,98,43,85,120,43,172,150,42,165,237,175,204,141,186,14,71,214,24,205,12,199,48,24,142,171,156,225,8,57,101,76,62,167,236,152,240,157,157,209,109,68,217,152,241,138,37,148,89,239,192,84,194,58,32,65,144,12,168,194,15,231,127,252,163,5,159,130,131,31,31,252,47,255,124,240,111,126,114,200,111,99,224,87,60,168,136,124,138,195,112,48,249,144,252,50,231,3,156,10,39,12,201,37,17,15,92,128,148,45,197,204,50,198,50,139,214,44,209,118,92,133,15,24,109,71,218,42,181,110,71,169,39,77,91,97,118,51,173,43,88,108,214,224,63,252,205,158,180,214,189,117,236,240,150,177,101,165,138,159,221,19,219,95,209,141,2,142,216,225,240,141,209,50,195,17,234,148,173,227,182,23,114,202,99,247,78,178,34,133,110,3,182,241,153,144,80,80,154,34,47,192,64,32,77,64,12,148,140,95,65,39,192,193,79,15,249,221,135,11,255,245,163,133,191,255,232,208,63,72,44,252,61,126,197,131,120,10,7,224,48,28,172,250,241,17,94,142,147,224,84,76,46,56,249,83,153,243,208,178,101,210,147,184,140,66,102,177,154,5,23,95,180,29,248,152,105,171,84,186,29,234,73,79,116,158,84,90,97,58,200,146,205,253,41,43,88,186,185,154,237,46,56,138,117,44,75,149,125,92,111,116,65,177,84,73,219,95,69,55,26,26,163,35,55,215,49,28,46,167,236,245,152,207,41,168,54,159,246,178,161,9,5,101,8,108,4,146,5,36,1,95,252,79,14,249,13,56,248,217,161,127,248,249,162,127,251,197,162,63,254,242,176,63,33,240,3,126,197,131,120,10,7,40,31,159,226,37,120,33,94,206,228,18,197,3,111,241,68,46,179,88,195,84,50,11,46,175,212,118,224,227,184,86,105,209,147,102,173,176,98,193,226,224,152,173,55,195,113,120,54,169,102,187,107,86,88,55,192,81,28,85,41,214,177,51,147,58,86,110,65,72,122,163,161,84,89,53,104,157,107,127,73,215,188,224,70,101,164,77,139,88,111,56,164,78,249,214,164,199,239,219,251,41,20,150,46,167,188,254,28,221,134,250,80,202,6,114,4,204,4,140,5,132,129,100,128,134,143,15,251,31,159,28,254,239,159,30,254,103,4,126,192,175,120,144,124,168,126,252,26,47,209,228,98,226,129,19,226,180,56,57,222,34,203,44,82,211,74,67,140,53,75,106,59,238,228,56,92,206,147,134,62,122,108,133,149,22,44,114,203,130,76,12,203,230,118,148,84,179,197,17,150,93,15,135,27,114,171,219,228,208,145,250,48,193,71,231,5,166,117,172,204,37,46,244,70,99,251,43,118,205,11,110,180,115,103,29,195,17,115,202,235,146,83,102,75,78,161,219,8,178,241,43,88,10,36,14,146,1,26,126,181,248,63,126,125,196,127,126,166,129,31,240,43,30,36,31,56,12,7,227,37,20,15,58,15,201,44,179,153,89,216,243,120,25,111,90,106,59,112,145,57,79,138,15,226,250,232,210,10,75,11,22,233,147,42,28,39,251,106,54,204,26,140,19,127,186,110,117,116,207,240,91,55,195,49,34,129,35,78,227,40,54,57,178,9,62,174,113,110,117,236,154,193,177,55,106,67,42,105,169,34,93,243,155,59,118,100,110,84,91,230,168,36,83,195,129,58,229,141,23,102,190,77,43,202,156,162,110,227,147,15,130,108,32,125,64,36,128,194,103,71,252,229,55,71,253,215,111,143,250,111,4,126,192,175,120,16,79,225,0,138,7,94,130,23,226,229,150,89,104,75,205,118,188,150,218,142,39,216,74,119,158,116,71,232,163,103,5,203,197,89,193,162,125,82,29,129,11,213,172,53,209,211,137,63,133,86,71,201,240,91,147,194,49,172,20,142,112,151,74,6,199,252,60,28,249,38,71,218,56,47,214,177,50,164,114,227,184,187,92,169,34,227,41,218,225,8,110,116,26,224,248,254,211,51,94,123,22,112,100,134,195,231,20,184,141,223,126,116,232,239,85,54,254,12,169,0,16,255,186,228,127,254,126,233,255,70,224,7,252,138,7,241,20,14,192,97,56,24,47,137,153,5,167,114,182,227,141,167,181,160,197,155,58,79,74,56,30,112,5,75,28,100,41,86,179,89,19,61,215,234,192,31,199,195,49,63,223,7,147,201,232,117,224,24,214,116,112,20,7,235,63,23,142,101,93,193,17,155,28,177,113,46,227,109,91,10,112,220,157,194,17,220,232,107,209,141,138,225,48,56,126,249,190,90,81,230,20,216,207,79,23,255,249,179,35,255,2,193,0,22,127,92,254,127,17,248,1,191,226,65,60,133,3,152,89,4,142,5,159,226,229,98,59,246,19,219,225,60,41,135,90,94,242,112,220,93,128,99,75,54,2,103,77,244,98,171,163,216,7,251,43,225,144,129,251,94,1,199,148,110,129,227,162,158,130,227,15,1,142,63,244,20,28,23,117,27,28,83,122,1,28,221,157,86,46,251,130,105,229,238,124,90,81,56,210,180,242,122,150,86,62,117,105,229,79,40,79,62,179,180,242,191,254,176,236,255,32,240,131,218,142,255,252,84,210,202,159,92,90,249,212,10,150,66,90,121,66,210,202,231,192,81,63,173,92,182,219,167,149,30,51,164,183,125,49,67,42,141,243,103,163,33,157,91,207,144,254,241,99,45,85,84,60,254,235,119,75,254,27,129,31,240,171,24,210,195,255,29,7,148,27,210,185,102,72,159,53,67,250,253,47,102,72,111,251,251,52,164,165,165,236,244,47,88,202,230,224,64,93,183,174,171,82,118,91,215,165,108,190,61,154,149,178,218,1,155,159,148,178,72,28,44,101,33,21,255,114,228,95,16,159,133,82,54,230,20,43,101,231,179,148,253,48,45,101,179,38,233,231,149,178,219,234,149,178,235,242,99,111,2,199,23,46,101,167,55,111,41,251,133,155,96,7,126,110,19,172,48,7,172,56,36,43,211,205,175,143,77,176,78,54,193,100,176,126,231,94,108,130,249,129,149,87,11,77,48,142,170,252,50,100,22,21,143,67,255,13,16,124,204,14,216,226,255,144,56,252,207,31,43,25,120,42,54,73,53,167,192,112,252,12,39,41,52,193,94,77,135,87,30,199,197,104,19,236,126,206,71,103,19,236,122,107,130,221,84,54,48,155,204,7,251,2,77,176,3,123,71,19,44,222,232,246,5,218,231,7,213,109,159,203,10,45,54,153,99,117,89,251,252,178,164,125,126,123,108,159,223,222,89,54,36,59,149,237,243,87,74,219,231,239,68,241,80,231,17,155,164,236,157,199,14,122,104,159,255,246,199,58,188,242,158,12,175,212,107,159,191,194,89,63,37,3,179,73,251,252,118,55,106,95,210,62,95,157,76,233,232,162,125,126,208,23,107,159,15,106,162,177,149,129,97,65,142,191,126,224,237,164,178,129,183,139,146,129,183,145,155,229,46,166,61,108,224,237,134,146,129,183,135,147,129,183,105,47,134,241,122,151,89,230,254,88,197,227,35,29,146,253,228,131,192,199,79,23,254,238,163,133,191,7,13,49,240,43,30,36,25,31,200,192,91,236,157,255,20,39,73,115,74,177,201,241,24,46,38,55,240,118,67,28,120,219,67,238,113,10,99,43,113,224,237,162,178,129,183,147,254,63,6,222,134,116,235,29,247,181,110,159,93,60,138,67,246,125,146,33,251,125,203,134,236,211,155,18,108,200,254,180,100,200,254,114,55,100,223,213,52,176,48,175,184,100,200,254,185,125,223,124,209,137,135,54,209,57,100,255,9,7,102,97,41,4,17,137,223,105,200,168,61,30,12,67,178,159,232,172,159,108,74,135,78,41,229,124,193,58,67,246,137,27,205,79,6,195,7,113,67,246,151,187,153,130,37,67,246,248,19,149,77,35,77,135,236,13,142,238,159,99,220,45,147,125,218,203,38,251,148,78,61,247,183,51,101,179,139,143,201,102,23,251,27,221,46,46,107,117,228,61,169,31,123,203,77,246,121,194,139,71,112,30,146,92,196,153,218,148,142,247,23,124,250,129,32,242,107,82,66,38,100,190,207,130,95,189,31,38,115,224,96,188,196,77,6,123,55,202,198,19,37,147,125,220,168,91,193,141,150,53,57,46,78,111,125,147,57,198,199,228,231,24,219,173,77,233,77,179,54,1,61,189,239,45,78,246,105,111,186,105,130,133,155,86,74,167,9,218,125,9,139,187,154,38,216,213,212,115,111,59,234,77,233,120,88,111,110,203,230,251,232,4,82,206,234,80,253,248,80,39,131,253,28,54,83,16,153,255,9,80,248,145,6,126,208,153,130,192,226,151,239,200,52,65,104,134,145,193,132,226,166,145,82,54,186,158,204,81,52,28,249,9,232,103,38,117,236,25,185,251,222,220,221,9,93,79,19,244,183,174,52,205,52,193,58,19,140,253,34,96,115,202,250,96,229,19,140,101,212,126,80,238,166,149,141,153,237,144,249,62,55,151,222,151,160,5,237,35,133,153,130,47,103,83,207,37,185,120,62,100,210,121,64,228,23,64,193,197,47,136,5,167,161,71,50,240,242,23,102,249,9,232,47,231,100,3,23,176,163,206,221,9,184,108,222,84,237,38,115,184,91,87,6,213,27,175,63,38,222,49,91,58,193,120,207,252,237,212,77,54,193,184,203,38,105,253,106,54,189,53,97,69,249,100,176,226,76,193,66,102,209,89,29,119,140,191,111,187,221,235,246,152,159,99,28,111,90,121,70,203,90,185,151,41,78,64,159,251,99,67,100,94,188,47,225,103,26,122,119,194,60,195,2,135,101,83,207,65,198,204,183,158,73,111,93,113,179,139,105,69,31,188,35,63,129,116,91,217,173,9,201,28,65,239,70,87,148,220,154,240,57,117,108,35,218,163,221,118,83,83,157,187,168,101,101,142,73,190,96,49,79,122,88,157,105,164,69,219,145,244,73,11,19,208,239,216,90,16,143,232,60,124,114,145,178,150,124,236,251,22,111,93,129,169,148,27,221,2,34,188,129,37,134,221,215,164,88,168,96,252,48,220,180,34,100,104,191,60,73,40,209,109,228,100,99,171,221,110,95,126,71,228,151,75,238,181,79,110,151,45,44,196,224,151,248,145,53,209,199,231,235,216,238,108,114,52,240,118,72,55,199,120,70,97,5,65,185,29,50,220,98,127,108,225,118,200,181,101,183,67,110,204,221,186,226,110,135,84,241,232,252,86,188,175,105,103,122,163,236,35,129,143,244,166,183,119,120,127,44,190,123,82,130,196,17,131,76,24,22,179,223,123,81,110,135,244,183,187,189,194,59,238,253,237,178,59,221,29,77,184,152,84,54,138,55,173,108,44,187,29,114,237,9,249,27,237,143,229,141,246,101,183,67,206,138,183,67,166,179,139,155,236,118,72,127,35,245,224,250,158,148,182,163,176,56,135,183,29,201,76,210,226,250,11,151,148,137,135,119,30,119,134,165,124,194,45,246,79,211,124,4,62,236,118,89,20,26,122,115,189,34,50,235,221,120,23,245,203,179,223,71,184,123,169,223,37,22,146,74,210,27,101,101,45,6,181,26,225,94,183,199,194,141,212,137,219,40,202,198,37,159,179,10,195,234,216,254,202,25,14,186,209,194,226,79,137,27,29,220,132,55,82,167,203,143,142,172,183,84,220,140,188,237,8,173,176,146,37,24,242,153,197,207,52,46,19,15,43,91,182,101,139,115,60,194,202,133,124,48,191,132,27,237,37,197,124,87,215,228,120,78,239,181,151,245,23,102,189,163,119,220,75,240,103,91,133,65,238,175,7,22,146,74,184,74,199,163,33,155,216,42,63,90,161,184,132,82,114,23,117,38,27,174,49,250,185,57,37,172,12,182,164,176,50,88,23,203,198,141,236,222,5,73,187,125,241,150,145,245,109,199,220,226,58,130,139,210,133,105,253,154,79,171,69,60,184,42,237,37,190,27,86,122,59,245,77,29,218,243,232,148,101,125,182,219,178,62,122,71,117,194,199,11,186,206,19,23,244,121,85,179,204,15,190,155,173,220,242,166,139,55,200,132,170,5,176,160,96,228,22,231,16,50,190,25,200,216,206,197,125,58,181,183,209,177,163,244,22,234,180,247,197,198,168,116,205,243,43,63,13,88,89,236,112,228,238,162,174,99,56,70,54,227,226,45,165,203,211,166,182,131,203,62,237,95,182,236,83,221,69,38,115,247,218,23,214,111,145,178,37,244,60,182,187,5,193,238,147,181,24,38,60,20,244,67,150,112,185,159,139,251,104,138,33,34,162,34,211,185,230,147,46,248,180,15,226,7,26,182,248,147,172,252,52,157,107,250,188,204,197,193,184,50,152,174,47,248,212,189,182,108,11,200,160,213,184,207,45,11,182,157,189,141,80,164,36,110,227,252,114,217,40,93,112,178,184,236,19,12,199,28,191,254,66,193,112,12,109,186,101,159,202,214,111,233,40,91,242,124,94,89,102,89,126,132,136,135,95,103,50,185,105,214,137,71,178,242,211,70,93,0,223,47,37,120,139,91,197,69,249,176,252,98,203,130,5,9,121,104,234,243,92,25,236,81,183,90,220,19,46,226,154,113,143,134,213,192,240,18,10,198,253,97,77,193,152,77,116,217,90,35,227,150,220,130,130,72,40,197,53,159,130,108,20,110,145,141,141,81,228,148,99,115,203,250,228,230,248,164,43,183,116,52,98,229,150,238,93,106,82,118,210,112,43,63,229,186,29,229,153,165,100,169,201,129,161,225,81,111,205,56,215,243,200,146,75,88,132,148,203,156,155,126,132,101,227,118,114,65,65,89,149,246,41,46,63,170,107,143,62,255,80,92,103,82,64,201,226,145,184,136,160,36,17,91,71,144,37,171,164,18,93,170,133,75,129,73,54,201,200,248,70,97,41,210,173,177,183,177,33,172,115,157,91,45,238,148,246,176,166,207,192,146,165,38,235,229,148,92,135,35,174,249,212,189,123,107,116,227,34,181,249,253,18,204,118,228,51,11,197,163,176,182,117,118,107,100,42,30,97,213,243,116,253,167,77,233,242,197,183,114,9,168,104,78,11,75,145,62,20,36,196,16,137,139,212,186,21,106,159,127,72,227,59,186,246,104,92,167,54,44,82,251,148,46,101,252,56,5,67,215,49,78,22,33,141,38,52,44,245,116,107,186,136,241,166,226,106,79,113,5,116,202,70,102,69,7,228,87,184,158,163,117,10,151,18,204,229,148,56,24,235,58,28,109,77,8,71,178,65,83,46,179,20,150,141,43,89,83,176,40,30,209,121,232,202,113,23,157,147,57,211,171,139,11,159,71,62,182,166,124,112,213,115,93,9,159,75,158,219,122,231,247,238,29,41,73,214,182,14,97,43,92,223,155,173,93,108,107,211,238,40,172,128,158,105,134,35,35,93,254,252,106,250,208,208,219,200,220,70,81,54,74,214,17,236,151,95,222,58,151,83,26,180,101,83,247,174,125,158,21,180,197,154,165,116,63,13,110,46,108,27,52,101,91,119,69,241,200,122,30,107,116,115,208,80,214,38,149,203,198,176,184,160,231,195,47,127,126,135,237,161,193,205,18,184,83,194,163,247,36,171,226,203,26,231,224,224,94,93,236,156,235,157,59,38,184,234,57,177,80,193,40,93,248,92,201,224,242,129,220,187,201,109,156,112,149,43,95,179,222,134,22,41,230,54,18,217,208,169,95,243,235,239,170,145,171,83,186,189,136,109,196,150,26,109,117,150,63,47,95,86,48,93,199,56,21,143,172,108,241,206,116,125,178,217,138,238,245,231,246,237,10,124,100,27,39,236,136,18,194,21,242,137,200,215,117,119,21,191,159,198,61,202,138,139,100,87,141,29,182,95,194,131,220,120,133,123,243,132,93,87,118,196,45,19,114,100,152,213,200,42,20,75,40,209,135,114,63,175,92,145,18,100,35,91,187,248,243,22,17,204,45,124,222,172,187,38,116,185,113,66,102,75,203,197,35,89,30,63,93,176,54,75,46,23,248,109,154,214,151,240,113,83,216,189,43,217,163,41,238,173,65,21,209,173,153,220,78,60,2,74,62,118,100,219,172,128,9,77,34,14,11,238,164,17,247,107,186,62,221,76,195,147,177,62,221,172,137,155,17,7,31,234,22,166,109,91,153,219,79,163,40,27,101,86,180,129,91,38,52,116,27,175,52,179,212,217,59,65,197,163,100,99,141,216,48,245,201,197,45,146,159,237,173,81,198,199,45,186,69,232,237,33,197,112,87,30,67,68,183,241,186,119,155,236,225,101,91,54,221,101,172,100,129,95,195,102,94,247,225,176,109,226,45,108,143,38,221,236,237,110,221,15,112,123,72,37,201,54,77,41,25,86,187,186,109,222,206,243,9,37,182,68,235,108,166,81,190,95,66,71,201,30,128,189,97,27,175,162,45,253,34,226,17,202,150,37,126,39,47,159,92,78,74,183,134,92,87,198,135,219,230,109,235,166,144,98,174,183,189,66,13,17,219,17,178,51,82,242,173,219,179,77,255,190,125,135,198,54,221,139,73,69,34,219,218,141,251,50,221,236,176,208,221,187,44,149,100,27,0,198,13,188,82,50,214,165,27,68,158,148,38,148,116,15,175,37,165,123,120,149,202,198,176,6,239,30,218,253,91,135,210,150,150,236,215,84,16,15,95,182,196,233,97,209,153,114,203,38,78,2,90,25,55,149,29,28,246,243,210,206,71,224,99,99,198,135,214,183,27,179,29,101,111,211,61,167,13,17,238,17,121,83,186,111,168,223,52,52,191,129,104,216,61,244,166,108,95,200,136,133,236,139,96,130,145,219,26,82,179,73,32,227,82,238,110,47,181,171,89,13,238,161,17,118,119,115,62,52,78,250,74,119,255,251,92,217,104,200,6,111,61,177,233,48,107,218,156,120,164,187,135,90,195,52,58,211,176,71,100,110,59,234,53,113,227,38,199,199,37,186,127,125,201,214,178,87,233,182,245,182,135,168,109,68,205,93,168,239,204,40,113,123,204,22,130,91,15,127,221,49,193,237,66,183,113,107,106,183,99,104,189,77,101,77,51,34,25,161,118,93,227,55,165,94,18,18,74,244,161,177,37,234,139,148,156,108,140,108,188,108,52,112,187,114,214,180,117,196,35,191,239,176,238,205,147,57,211,194,238,178,110,15,209,82,62,178,77,169,165,63,22,37,132,46,228,234,108,11,123,238,95,159,219,171,252,46,101,69,112,113,97,155,150,251,29,203,175,179,141,134,111,227,166,246,87,7,135,113,69,182,163,253,38,92,128,223,142,58,71,198,41,245,183,179,95,20,54,133,12,62,180,124,199,225,162,108,180,53,76,54,26,5,135,171,105,75,156,135,235,121,120,103,234,147,75,178,47,117,220,44,18,14,78,103,123,100,124,172,25,178,62,217,206,126,152,109,103,31,37,4,38,224,74,100,25,85,17,20,153,155,70,223,130,255,120,165,68,180,68,65,81,86,24,99,53,244,231,176,127,189,110,97,63,230,182,175,80,42,36,137,136,90,40,22,97,151,114,21,140,96,50,114,27,217,59,50,6,145,140,108,59,72,191,23,181,142,177,101,9,37,250,80,109,137,150,236,24,234,100,163,251,43,216,198,194,81,79,60,124,207,35,52,76,253,214,212,49,185,176,114,17,243,33,3,114,194,199,201,43,60,31,237,158,15,110,67,204,45,69,99,138,49,151,106,136,168,138,208,139,224,63,254,154,160,37,10,138,176,34,184,184,248,138,197,173,215,234,158,245,56,88,183,173,55,111,65,181,32,22,116,24,65,48,174,196,5,224,50,112,49,178,197,48,183,176,79,52,67,200,80,19,202,113,249,227,195,166,59,182,139,125,72,40,230,67,117,36,69,90,162,190,183,209,99,178,209,64,56,114,206,35,246,60,116,215,55,25,109,9,206,212,39,151,88,185,100,230,35,152,211,60,31,244,167,220,192,252,204,193,23,174,29,114,81,76,49,148,16,186,144,136,8,148,63,8,137,82,50,234,70,5,69,124,171,198,205,162,43,26,215,88,220,164,64,108,221,168,58,97,76,168,84,224,84,14,11,113,24,20,12,151,74,216,32,143,155,215,23,200,96,87,67,200,48,171,33,163,175,161,66,201,18,138,12,192,138,15,13,119,46,101,189,141,70,187,141,198,194,65,241,8,91,2,202,80,92,108,152,234,198,111,126,95,123,75,46,172,92,116,134,169,85,182,200,196,113,3,243,148,143,211,83,62,206,99,255,84,83,140,72,136,186,212,4,17,40,127,66,201,200,45,4,5,217,225,170,44,110,212,176,95,175,12,64,80,39,34,19,76,34,17,11,113,24,153,96,108,96,15,148,253,12,71,198,233,57,50,130,9,181,218,85,173,134,85,40,185,132,18,124,104,214,18,13,195,108,50,6,219,56,217,104,44,28,81,60,66,195,52,115,166,186,247,91,76,46,86,185,164,230,163,46,31,72,216,193,159,74,115,253,148,65,235,124,138,161,75,85,23,18,17,145,68,3,67,144,80,50,98,51,65,33,43,165,193,103,113,24,14,246,76,172,215,36,130,211,58,44,204,123,38,169,100,208,58,92,30,46,50,56,208,174,200,240,86,195,53,54,98,66,201,124,168,142,206,75,75,180,209,178,209,88,56,124,195,52,140,182,100,206,212,37,23,27,173,245,149,109,48,167,86,188,100,124,152,63,149,250,133,253,143,147,132,143,68,66,232,66,28,34,146,104,96,8,40,36,70,137,129,34,172,16,151,92,240,113,28,128,195,112,176,99,226,42,245,22,192,226,178,136,5,29,134,23,12,92,18,59,93,199,187,218,4,23,159,146,193,137,94,98,66,125,237,202,209,87,173,80,44,161,164,62,84,70,82,26,212,18,237,81,56,192,117,206,153,186,228,18,43,23,107,139,209,124,68,115,90,228,195,252,71,198,199,169,95,26,184,218,89,16,147,144,136,200,90,67,228,226,115,134,94,138,10,2,255,229,129,146,43,47,24,78,80,132,21,197,133,113,141,134,252,188,222,98,163,0,49,252,42,213,9,50,1,169,128,183,144,36,66,123,17,177,160,96,172,18,193,136,38,99,53,251,25,145,140,224,51,138,100,136,9,13,86,67,90,94,58,105,195,42,20,151,80,18,31,218,80,217,104,56,28,20,143,210,228,194,202,69,167,167,211,124,176,109,106,124,204,53,62,14,11,124,44,137,124,176,255,177,156,253,83,181,32,65,66,204,133,20,16,89,31,133,228,28,106,137,129,66,86,4,23,35,38,196,249,22,87,156,39,113,57,14,198,75,240,66,188,60,74,5,147,72,138,133,56,12,92,6,5,131,38,3,23,201,161,19,169,90,51,50,150,4,50,164,60,153,27,200,152,161,100,232,116,30,90,141,164,66,201,37,148,70,203,70,79,192,17,102,16,198,228,98,149,139,55,31,58,21,72,204,105,108,171,59,62,68,63,130,255,208,250,182,213,248,88,214,118,98,65,66,52,203,68,68,6,9,34,103,72,57,147,163,228,98,130,162,138,194,184,172,16,151,42,13,6,4,117,194,51,129,211,10,22,131,12,139,83,4,11,58,140,84,48,34,25,173,82,181,226,35,4,159,97,154,225,200,152,167,100,176,25,154,88,13,87,161,196,132,50,176,7,190,184,158,128,35,38,23,86,46,156,234,17,42,91,89,201,131,109,83,248,175,88,188,148,242,129,146,143,131,47,139,91,143,141,22,100,121,219,73,148,16,117,33,37,136,192,4,80,72,34,37,107,134,172,39,40,26,27,214,89,92,236,98,131,162,176,129,199,40,16,41,19,131,207,197,105,139,88,28,47,88,68,193,200,76,134,14,170,177,159,81,151,140,105,70,70,104,134,234,170,27,193,106,200,164,13,86,40,61,147,80,122,14,142,88,185,232,84,143,196,124,164,230,180,132,15,231,63,216,255,96,255,52,73,49,81,66,86,12,100,150,201,16,129,206,163,106,200,81,66,80,206,24,124,193,153,26,138,75,73,240,217,51,2,16,121,38,212,91,120,44,36,143,12,92,149,23,12,77,37,184,96,92,54,46,30,31,129,181,137,247,25,57,50,188,9,45,88,141,134,87,40,187,0,142,88,185,176,45,134,220,201,182,105,52,167,58,149,176,30,31,7,177,255,113,96,255,195,23,244,63,226,224,254,71,5,139,154,73,8,93,136,22,186,130,72,80,17,241,34,240,134,41,37,6,10,89,97,240,187,247,17,159,226,145,120,9,94,152,50,33,222,2,111,97,106,97,88,152,195,136,130,161,169,132,246,83,123,160,161,159,193,218,164,14,25,153,9,13,179,0,173,229,213,3,21,202,174,129,35,180,197,104,62,188,57,237,130,143,253,82,62,14,213,254,186,79,49,42,33,173,43,2,34,43,21,17,36,154,83,52,209,136,23,129,55,196,127,118,160,36,130,66,86,4,151,72,140,139,179,87,89,172,59,69,226,44,2,129,151,7,38,206,80,203,41,222,66,147,136,168,133,98,97,121,68,29,6,5,195,82,9,46,27,23,143,143,144,146,177,95,61,50,70,41,25,67,3,25,180,26,125,122,196,106,236,26,56,104,62,180,109,154,153,211,88,188,20,249,96,125,203,254,216,236,126,11,230,166,41,38,72,136,185,16,102,25,167,34,226,69,162,144,132,116,19,65,17,86,40,42,140,147,93,196,7,121,12,14,38,16,212,9,156,42,74,5,222,34,96,33,106,193,60,66,135,161,222,83,4,195,167,18,233,142,107,15,148,253,140,169,117,201,96,121,226,77,104,207,89,141,93,3,71,224,163,221,153,211,46,248,176,250,54,227,67,199,95,246,235,183,48,149,144,163,22,182,74,150,137,136,196,68,179,44,19,18,165,68,181,132,160,168,162,80,84,78,215,111,93,163,93,35,254,42,40,144,6,3,130,58,225,153,192,91,196,36,226,176,88,190,208,28,134,23,140,133,28,55,73,201,152,137,143,217,5,25,206,132,182,247,48,25,187,0,14,103,78,179,226,165,192,135,212,47,40,231,80,238,239,221,103,230,148,62,179,167,245,157,235,45,200,220,126,135,80,66,130,11,145,44,19,17,137,137,38,10,73,164,4,158,128,160,28,219,182,10,95,243,10,97,37,198,105,46,236,193,21,70,67,4,34,207,4,222,194,37,145,136,133,180,49,232,48,130,96,228,76,198,92,237,129,178,159,97,181,73,129,140,172,60,233,187,43,200,216,53,112,196,206,24,188,119,129,143,78,199,7,251,99,236,175,139,5,241,18,50,71,36,68,92,136,54,202,114,136,44,35,34,81,72,34,37,17,148,192,138,225,82,26,68,129,52,68,32,18,38,84,42,2,22,203,60,22,154,71,162,195,72,4,3,31,4,31,7,31,10,31,13,31,16,31,211,145,209,89,32,163,135,250,93,77,4,71,23,124,176,190,29,211,178,215,184,150,189,59,251,76,25,223,103,218,196,62,51,156,5,201,36,132,46,132,89,38,34,98,137,70,237,106,20,18,161,68,180,196,64,57,106,192,241,75,36,78,88,106,177,114,89,33,150,102,40,144,6,3,2,39,193,169,28,19,98,57,241,118,33,137,120,44,204,97,68,193,192,197,59,147,193,238,56,59,93,86,181,54,21,25,187,18,142,50,62,70,165,124,76,212,254,186,89,16,151,98,50,9,9,89,70,140,42,17,209,68,179,152,118,85,132,164,255,210,64,73,6,10,89,161,168,196,80,104,44,252,227,71,4,26,34,16,56,85,96,130,82,33,150,83,188,69,192,130,198,147,121,36,21,12,75,37,52,25,248,104,248,128,236,116,57,50,70,53,9,25,187,24,14,199,135,248,15,216,242,208,255,24,59,82,251,235,197,20,99,18,18,92,72,14,145,160,34,139,14,52,33,33,37,166,37,144,125,5,197,20,69,89,17,92,98,44,214,56,60,137,163,121,228,34,1,98,217,161,154,59,168,19,56,45,153,192,27,225,237,240,166,81,45,60,22,116,24,184,96,10,70,89,42,217,19,31,86,111,134,102,213,154,249,140,93,75,198,174,135,35,229,99,104,236,143,177,191,30,249,208,20,227,37,68,92,72,204,50,17,145,144,104,14,153,87,160,132,25,135,160,168,162,136,168,40,46,66,76,157,88,170,40,144,134,8,132,228,142,28,19,120,59,188,105,76,34,17,11,230,145,224,48,188,96,100,100,176,59,62,196,245,51,154,132,140,166,128,35,173,111,201,199,200,33,121,11,34,41,38,74,136,186,16,102,153,4,17,243,34,98,87,15,202,81,194,140,51,95,98,113,96,197,112,209,56,170,16,71,18,5,149,7,210,160,64,104,238,200,49,129,183,195,155,210,91,20,176,96,177,154,9,70,49,149,224,195,226,35,71,50,250,236,162,218,164,73,225,112,253,177,65,173,54,254,66,11,34,41,38,149,16,113,33,90,232,230,17,209,68,179,31,17,49,33,113,148,64,240,9,202,254,2,138,178,194,48,98,74,226,64,213,6,149,7,210,16,129,200,51,129,183,11,88,236,55,173,28,11,115,24,94,48,240,209,240,1,105,50,240,145,217,29,239,249,78,87,47,128,35,199,135,183,32,195,156,132,140,110,153,40,46,36,100,25,143,72,240,34,98,87,163,144,144,146,89,125,23,64,240,9,74,96,69,68,37,196,161,251,23,98,158,114,192,224,241,124,173,0,33,185,35,199,196,60,90,78,122,11,143,5,243,72,135,229,145,76,48,134,137,96,100,38,163,9,201,104,46,56,74,45,72,123,203,72,173,114,51,23,194,44,67,163,234,17,161,23,153,172,21,13,133,36,80,146,129,18,21,101,118,192,37,196,193,115,93,204,81,8,24,56,140,199,147,134,8,4,78,27,152,160,84,0,139,153,193,91,56,44,212,120,50,143,68,135,161,130,129,122,117,100,179,153,140,102,135,131,247,68,249,20,19,36,36,186,16,203,50,99,156,138,64,183,181,35,50,125,47,19,18,82,130,116,35,90,18,65,161,162,144,149,136,75,215,193,35,249,170,25,14,8,209,137,190,179,241,22,100,2,111,138,183,86,203,105,73,132,106,129,139,116,37,73,116,24,34,24,105,42,105,107,194,47,162,25,225,96,138,105,105,25,24,37,164,205,36,36,201,50,94,69,198,25,34,83,130,144,100,148,48,227,136,156,152,162,144,21,193,37,18,83,47,120,204,116,65,129,52,72,226,152,18,114,135,103,130,82,129,11,136,197,72,84,11,159,71,212,97,140,108,75,4,163,185,82,73,47,128,35,166,24,88,119,231,66,44,203,176,214,141,42,162,94,196,236,42,115,141,167,132,25,103,146,4,65,33,43,130,75,32,70,160,41,196,108,114,160,1,121,160,66,192,76,16,8,201,29,57,38,88,137,208,114,6,44,58,20,139,177,67,146,60,18,5,163,25,83,73,175,129,35,72,136,185,16,151,101,34,34,162,34,72,228,193,174,78,8,66,50,137,233,166,179,207,20,205,56,2,202,4,1,133,172,100,184,40,49,229,49,201,66,80,80,121,32,13,17,8,228,142,41,76,31,100,130,25,132,150,115,132,97,65,181,96,165,106,121,36,58,140,166,21,140,94,3,135,47,100,250,182,12,82,68,134,18,145,152,104,212,139,192,174,102,185,38,82,50,182,101,82,148,19,42,10,89,25,47,172,48,166,7,104,146,152,16,56,80,20,140,6,42,132,19,137,132,9,102,16,92,134,214,168,89,18,9,88,48,143,52,93,73,210,235,225,112,89,38,135,136,36,154,96,87,45,215,80,72,148,146,12,148,49,2,138,40,10,69,5,223,110,135,126,205,84,23,21,152,44,58,45,200,129,160,64,121,8,10,145,1,129,183,8,76,88,6,193,101,208,114,50,137,228,176,104,242,60,210,139,225,40,67,68,188,136,218,85,230,154,72,137,104,137,7,37,42,74,96,101,98,144,22,31,38,6,62,226,193,124,45,21,194,3,129,55,194,219,145,9,92,0,46,67,155,90,230,45,122,41,22,189,21,142,20,17,216,213,193,58,174,27,133,36,163,132,25,71,229,196,64,33,43,17,23,18,211,69,196,195,248,42,158,33,0,97,185,195,51,65,169,208,74,4,150,83,188,69,47,197,162,119,195,145,179,171,253,50,33,49,74,104,74,32,239,14,20,99,37,226,162,196,24,52,101,49,110,184,197,216,97,129,6,85,136,8,132,89,138,200,4,165,2,23,211,91,44,231,238,12,135,71,36,8,137,81,130,76,175,25,199,131,98,172,12,150,175,118,15,18,19,160,49,116,248,245,51,134,100,28,48,132,6,85,8,15,132,88,10,207,4,165,162,183,99,177,251,192,81,74,9,50,125,10,138,177,210,38,172,16,23,198,200,192,77,18,237,22,35,52,89,16,5,163,65,21,194,3,177,187,49,177,123,194,225,98,64,10,138,40,138,186,19,49,40,196,37,16,51,116,128,125,229,197,24,26,56,32,10,164,193,20,34,5,98,192,110,249,103,220,93,225,40,81,20,178,18,113,161,180,184,24,236,34,123,188,175,67,129,52,236,126,10,241,119,13,71,169,174,104,180,181,116,25,255,168,28,236,198,218,80,193,81,69,5,71,21,21,28,85,84,112,84,81,193,81,69,5,71,21,21,28,85,84,112,84,81,193,81,69,5,71,245,87,168,162,130,163,138,10,142,42,42,56,170,168,224,168,162,130,163,138,10,142,42,42,56,170,168,224,168,162,130,163,138,10,142,42,170,168,224,168,162,130,163,138,10,142,42,42,56,170,168,224,168,162,130,163,138,10,142,42,42,56,170,168,224,168,162,130,163,138,42,42,56,170,168,224,168,162,130,163,138,10,142,42,42,56,170,168,224,168,162,130,163,138,10,142,42,42,56,170,248,59,137,255,7,33,90,125,85,158,132,251,185,0,0,0,0,73,69,78,68,174,66,96,130};
static const size_t ICON_PNG_LEN = 14294;
