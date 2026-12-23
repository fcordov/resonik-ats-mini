#ifndef PAGE_CONTROL_H
#define PAGE_CONTROL_H

#include "PageCommon.h"

// RESONIK R4 (test): the Web Control page (/control), see WebControl.cpp.
// R5: the RESONIK bar, the page menu and the footer are the frame every
// page shares (PageCommon.h); WebControl.cpp puts them in at {{{frame_top}}}
// and {{{frame_foot}}} when the page is first asked for.

static const char webControlPage[] = R"HTML(<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>RESONIK Web Control</title>
<style>
)HTML" PAGE_FRAME_CSS R"HTML(
:root{--bg:#09202a;--card:#0f2f3c;--line:#1d4a5c;--text:#eef5f7;--muted:#8fb0bd;--accent:#06D7A0;--blue:#108AB1}
*{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--text);font:15px/1.4 system-ui,-apple-system,Segoe UI,Roboto,sans-serif}
main{max-width:720px;margin:0 auto;padding:0 16px 4px}
#st{display:inline-block;font:600 12px/1.4 system-ui,sans-serif;padding:2px 8px;border-radius:9px;background:#5b2a2a;color:#fff}
#st.on{background:#0c5a45}
.screen{background:#000;border-radius:10px;padding:6px;border:2px solid var(--line)}
canvas{width:100%;aspect-ratio:320/170;display:block;image-rendering:pixelated;border-radius:4px}
.row{display:flex;gap:8px;margin-top:10px;flex-wrap:wrap}
button{flex:1;min-width:64px;padding:12px 6px;border:0;border-radius:10px;background:var(--card);color:var(--text);
 font:600 15px system-ui,sans-serif;cursor:pointer;touch-action:manipulation;user-select:none;-webkit-user-select:none}
button:active{background:var(--blue)}
button.big{font-size:22px;padding:14px 6px}
button.acc{background:#0c5a45}
.freq{display:flex;gap:8px;margin-top:10px}
.freq input{flex:2;min-width:0;padding:11px;border-radius:10px;border:1px solid var(--line);background:#06171e;color:var(--text);font:600 16px system-ui}
.freq button{flex:1}
.audio{margin-top:12px;padding:10px 12px;border-radius:10px;background:var(--card);font-size:13px;color:var(--muted)}
.audio b{color:var(--text)}
.hint{font-size:12px;color:var(--muted);margin-top:12px}
.panel{position:relative;background:var(--card);border-radius:10px;padding:10px 14px;margin-bottom:10px}
.pf{display:flex;align-items:baseline;justify-content:space-between;gap:10px;flex-wrap:wrap}
#pfq{font:700 40px/1.1 ui-monospace,SFMono-Regular,Menlo,Consolas,monospace;letter-spacing:1px;color:#fff}
#pfq small{font-size:18px;color:var(--muted);margin-left:6px}
.tags span{display:inline-block;font-size:12px;font-weight:600;padding:2px 8px;margin:2px 0 2px 4px;border-radius:8px;background:#06171e;color:var(--muted)}
.tags span.m{background:var(--blue);color:#fff}
.sm{display:flex;align-items:center;gap:10px;margin-top:6px;font-size:13px;color:var(--muted)}
.sm .bar{flex:1;height:10px;border-radius:5px;background:#06171e;overflow:hidden}
.sm .bar i{display:block;height:100%;width:0;background:linear-gradient(90deg,var(--accent),#f5c542 70%,#ff6b6b);transition:width .2s}
#ps,#rt{white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.psr{display:flex;align-items:center;gap:10px;margin-top:6px}
#ps{flex:1;min-width:0;font-size:22px;line-height:30px;height:30px;font-weight:700;color:var(--accent)}
#clk{flex:0 0 auto;font-size:13px;color:var(--muted);font-variant-numeric:tabular-nums;white-space:nowrap}
#clk b{color:var(--text);font-weight:600}
#rt{font-size:14px;line-height:20px;height:20px;color:var(--text);margin-top:2px}
.scope{margin-top:12px;background:var(--card);border-radius:10px;padding:10px 12px}
.scope h2{font-size:14px;margin:0 0 8px;display:flex;justify-content:space-between;align-items:center;gap:8px}
.scope h2 button{flex:0 0 auto;min-width:0;padding:6px 14px;font-size:13px}
.scbt{display:flex;gap:8px}
.scope h2 button:disabled{opacity:.45}
#bvb{background:#06171e}#bvb.on{background:var(--blue)}
#bvc{width:100%;border-radius:8px;background:#041f29;cursor:crosshair}
#sc{width:100%;height:140px;aspect-ratio:auto;image-rendering:auto;background:#06171e;cursor:crosshair}
#scl{font-size:12px;color:var(--muted);margin-top:6px}
a{color:var(--accent)}
.card{margin-top:12px;background:var(--card);border-radius:10px;padding:10px 12px}
.card h2{font-size:14px;margin:0 0 8px;color:var(--text)}
.grid{display:grid;grid-template-columns:1fr 1fr;gap:8px}
.grid label{display:flex;flex-direction:column;gap:4px;font-size:12px;color:var(--muted)}
select,.num input{width:100%;padding:9px 8px;border-radius:8px;border:1px solid var(--line);background:#06171e;color:var(--text);font:600 14px system-ui,sans-serif}
.seg{display:flex;gap:6px;flex-wrap:wrap}
.seg button{padding:9px 6px;font-size:14px;min-width:54px}
.seg button.on{background:var(--blue);color:#fff}
.seg .st{display:inline-block;margin-left:10px;padding:1px 9px;border-radius:8px;font-size:12px;font-weight:700;letter-spacing:.04em;background:rgba(0,0,0,.25);color:#cfe3ea;vertical-align:1px}
.seg .st.on{background:var(--accent);color:#06171e}
.chips{display:flex;gap:6px;flex-wrap:wrap}
.chips button{flex:0 0 auto;min-width:0;padding:7px 10px;font-size:13px;background:#06171e}
.chips button.on{background:var(--blue)}
.vol{display:flex;align-items:center;gap:10px;margin-top:10px}
.vol span{min-width:36px;text-align:right;font-weight:700}
input[type=range]{flex:1;width:100%;accent-color:var(--accent)}
details.card>summary{cursor:pointer;font-weight:700;font-size:14px;list-style:none;display:flex;justify-content:space-between}
details.card>summary::after{content:'+';color:var(--muted)}
details.card[open]>summary::after{content:'\2212'}
details.card[open]>summary{margin-bottom:10px}
.set{display:grid;grid-template-columns:1fr 1fr;gap:10px 12px}
.set .it{display:flex;flex-direction:column;gap:4px;font-size:12px;color:var(--muted)}
.set .it.off{opacity:.4}
.set .it .rv{display:flex;align-items:center;gap:8px}
.set .it .ih{font-size:11px;line-height:1.35;opacity:.85}
.set .it .rv b{min-width:64px;text-align:right;color:var(--text);font-size:13px}
.tg{display:flex;align-items:center;gap:8px;color:var(--text);font-size:14px;padding:8px 0}
.tg input{width:20px;height:20px;accent-color:var(--accent)}
.mem{display:flex;gap:6px;align-items:center;margin:4px 0}
.mem button.t{flex:1;text-align:left;padding:8px 10px;background:#06171e;font-size:13px}
.mem button.x{flex:0 0 36px;min-width:0;padding:8px 0;background:#3a2020}
@media (max-width:520px){.set,.grid{grid-template-columns:1fr}}
.tabs{display:flex;gap:4px;margin:0 0 2px;overflow-x:auto;scrollbar-width:none}
.tabs button{flex:1;min-width:0;padding:10px 4px;font-size:13px;border-radius:9px 9px 0 0;background:#0b2631;color:var(--muted)}
.tabs button.on{background:var(--card);color:var(--text)}
section[data-tab]{display:none}section[data-tab].on{display:block}
section[data-tab]>:first-child{margin-top:0}
#map{width:100%;display:block;background:#06171e;border-radius:8px}
#map .land{fill:#1d4a5c}
#map .grid{stroke:#123744;stroke-width:.6;fill:none}
#map .stn{cursor:pointer}
#map .dot{stroke:#06171e;stroke-width:1.5}
#map .lbl{font:600 10px system-ui,sans-serif;fill:#8fb0bd}
#map .pulse{fill:none;stroke-width:2.5;transform-box:fill-box;transform-origin:center;animation:hb 1s ease-out infinite}
@keyframes hb{0%{transform:scale(.6);opacity:1}100%{transform:scale(2.6);opacity:0}}
.bfw{margin:0 0 10px;padding:8px 10px;border-radius:8px;background:#0e3a48}
.bfh{display:flex;justify-content:space-between;align-items:baseline;gap:8px;flex-wrap:wrap;font-size:13px;margin-bottom:6px}
.bfh span{color:var(--muted)}
.bfr{display:grid;grid-template-columns:minmax(0,1fr) 110px 110px;gap:8px}
.dpr{display:grid;grid-template-columns:minmax(0,1.3fr) minmax(0,1fr) 110px 110px;gap:8px}
.bfr select,.dpr select{width:100%;min-width:0}
.bfr button,.dpr button{padding:9px 6px;font-size:14px;background:#06171e}
.dtr{display:grid;grid-template-columns:64px minmax(0,1fr) 64px minmax(0,1fr) 110px;gap:8px;align-items:center;margin-top:8px}
.dtr button{padding:9px 6px;font-size:14px;background:#06171e;min-width:0;width:100%}#dtf{text-align:center;font-weight:700;color:var(--text);white-space:nowrap}
.dtr input{min-width:0;padding:9px 10px;border-radius:10px;border:1px solid var(--line);background:#06171e;color:var(--text);font:600 15px system-ui}
@media(max-width:520px){.bfr{grid-template-columns:minmax(0,1fr) 68px 68px}.dpr{grid-template-columns:minmax(0,1fr) minmax(0,1fr)}.dtr{grid-template-columns:64px minmax(0,1fr) 64px}.dtr input{grid-column:1/3}}
.bfr button:disabled,.dpr button:disabled,.dpr select:disabled{opacity:.45}
.bfw .hint{margin:8px 0 0}
.dctl{display:grid;grid-template-columns:1fr 2fr 1.4fr auto;gap:8px;align-items:end;margin:10px 0 0}
.dctl label{display:flex;flex-direction:column;gap:4px;font-size:12px;color:var(--muted);min-width:0}
.dctl input,.dctl select{height:38px;box-sizing:border-box}
.dctl input{width:100%;min-width:0;padding:9px 8px;border-radius:8px;border:1px solid var(--line);background:#06171e;color:var(--text);font:600 14px system-ui,sans-serif}
.dbtn{display:flex;gap:8px}
.dbtn button{flex:0 0 auto;min-width:0;height:38px;padding:0 14px;font-size:14px;white-space:nowrap;background:#06171e}
#dlog{display:none;font-family:monospace;font-size:13px;line-height:1.35;white-space:pre-wrap;overflow-wrap:anywhere;max-height:19em;overflow-y:auto;background:#06171e;border:1px solid var(--line);border-radius:8px;padding:8px 10px;margin:8px 0 0}
#nvb{margin-top:12px;padding-top:10px;border-top:1px solid var(--line)}
.nvc{display:grid;grid-template-columns:1fr 1fr;gap:8px}
.nvc label{display:flex;flex-direction:column;gap:4px;font-size:12px;color:var(--muted);min-width:0}
.nvc select{width:100%;min-width:0;height:38px;box-sizing:border-box}
.nvc select:disabled{opacity:.45}
button.pop{margin-right:auto;margin-left:6px;padding:2px 8px;font-size:13px;border-radius:6px;background:#0b2631;color:var(--muted);flex:0 0 auto}body.pop button.pop{display:none}
#oatab{width:100%;font-size:13px;border-collapse:collapse;margin-top:8px}
#eatab{width:100%;font-size:13px;border-collapse:collapse;margin-top:8px}
#eatab th,#eatab td{text-align:left;padding:4px 8px 4px 0;white-space:nowrap}
#eatab th{color:var(--muted);font-size:12px;font-weight:600}
#eatab td:nth-child(2){white-space:normal}
#eatab tbody tr{cursor:pointer}
#eatab tr.on td{color:var(--accent);font-weight:600}
.eseg{display:inline-flex;border:1px solid var(--line);border-radius:8px;overflow:hidden}.eseg button{white-space:nowrap;border:0;background:transparent;color:var(--muted);padding:6px 12px;font:600 13px system-ui,sans-serif;cursor:pointer}.eseg button.on{background:#0e4a5e;color:var(--text)}
.esum{display:grid;grid-template-columns:repeat(auto-fit,minmax(96px,1fr));gap:6px;margin:8px 0}.esum div{background:#06171e;border:1px solid var(--line);border-radius:8px;padding:6px 8px}.esum b{display:block;font-size:16px}.esum span{color:var(--muted);font-size:11px}
.eset{display:flex;flex-wrap:wrap;gap:6px;align-items:center;color:var(--muted);font-size:12px;margin:8px 0}.esp{display:inline-flex;align-items:center;gap:4px;white-space:nowrap}.eset select{padding:4px 6px;width:auto;flex:0 0 auto;min-width:0}#oatab th,#oatab td{text-align:left;padding:4px 8px 4px 0;white-space:nowrap}#oatab th{color:var(--muted);font-size:12px;font-weight:600}#oatab td:nth-child(2),#oatab td:nth-child(3),#oatab td:nth-child(4),#oatab td:nth-child(6){white-space:normal}.oaw{overflow-x:auto;max-width:100%}#oatab tbody tr{cursor:pointer}#oatab tr.on td{color:var(--accent);font-weight:600}
@media(max-width:560px){#oatab{font-size:12px}#oatab th:nth-child(6),#oatab td:nth-child(6),#oatab th:nth-child(7),#oatab td:nth-child(7){display:none}}
#nvtab{width:100%;font-size:13px;border-collapse:collapse;margin-top:8px}
#nvtab th,#nvtab td{text-align:left;padding:4px 8px 4px 0;white-space:nowrap}
#nvtab th{color:var(--muted);font-size:12px;font-weight:600}
#nvtab tbody tr{cursor:pointer}
#nvtab tr.on td{color:var(--accent);font-weight:600}
#nvtab th:last-child,#nvtab td:last-child{text-align:right;padding-right:0}
#nvtab small{color:var(--muted);font-weight:400}
@media(max-width:560px){#nvtab{font-size:12px}#nvtab th:nth-child(5),#nvtab td:nth-child(5){display:none}#nvtab th,#nvtab td{padding-right:6px}}
#dtab{width:100%;font-size:13px;border-collapse:collapse;margin-top:10px}
#dtab th,#dtab td{text-align:left;padding:4px 8px 4px 0;white-space:nowrap}
#dtab th{color:var(--muted);font-size:12px;font-weight:600}
@media(max-width:560px){.dctl{grid-template-columns:1fr 1fr}.dbtn button{flex:1}#dtab th:nth-child(2),#dtab td:nth-child(2){display:none}#dtab{font-size:12px}#dtab th,#dtab td{padding-right:6px}}
.bnds{display:flex;gap:6px;flex-wrap:wrap;margin-bottom:8px}
.bnds button{flex:1;min-width:92px;padding:7px 6px;font-size:12px;background:#06171e;border:2px solid transparent;text-align:left;line-height:1.3}
.bnds button.on{border-color:currentColor}
.bnds b{display:block;font-size:13px;color:var(--text)}
.lg{display:flex;gap:14px;flex-wrap:wrap;font-size:12px;color:var(--muted);margin-top:8px}
.lg i{display:inline-block;width:10px;height:10px;border-radius:50%;margin-right:5px;vertical-align:-1px}
</style></head><body>
{{{frame_top}}}<main>
<div class="panel">
 <div class="pf"><div id="pfq">&mdash;</div><div class="tags" id="tags"></div></div>
 <div class="sm"><span id="sv" style="min-width:64px">S&ndash;</span><div class="bar"><i id="sb"></i></div><span id="sn"></span></div>
 <canvas id="sgr" width="600" height="56" style="width:100%;height:56px;display:block;margin:6px 0 2px;background:#06171e;border-radius:8px;cursor:pointer" title="Signal (green, dBµV) and SNR (yellow, dB) over the last three minutes. Click to hide or show"></canvas>
 <div class="psr"><div id="ps"></div><div id="clk" title="The radio's clock"></div><button id="shot" type="button" title="Save a picture of the radio's screen, without leaving this page" style="flex:0 0 auto;padding:4px 10px;font-size:13px;line-height:1.3;border:1px solid var(--line);border-radius:8px;background:#06171e;color:var(--text);cursor:pointer">&#128247; Screenshot</button></div><div id="rt"></div>
 <div id="note" style="display:none;position:fixed;left:50%;bottom:14px;transform:translateX(-50%);z-index:30;width:max-content;max-width:92vw;box-sizing:border-box;padding:8px 14px;border-radius:10px;background:#06171e;color:var(--accent);font-size:13px;text-align:center;box-shadow:0 0 0 1px var(--line),0 6px 18px rgba(0,0,0,.5)"></div>
</div>
<nav class="tabs" id="tabs"><button data-t="rx" class="on">Receiver</button><button data-t="mem">Memory</button><button data-t="bcn">Beacons</button><button data-t="oa">EiBi</button><button data-t="dec">Decodes</button><button data-t="set">Settings</button><button data-t="more">More</button></nav>
<section data-tab="rx" class="on">
<div class="row" style="margin-top:0">
 <button class="big" data-hold="r" title="Left arrow: one step down">&#9664;</button>
 <button data-seek="-" title="Seek down">&#9664;&#9664; Seek</button>
 <button data-seek="+" title="Seek up">Seek &#9654;&#9654;</button>
 <button class="big" data-hold="R" title="Right arrow: one step up">&#9654;</button>
</div>
<div class="freq"><input id="f" inputmode="decimal" placeholder="Frequency in kHz, e.g. 7074"><button id="go">Tune</button></div>
<div class="card">
 <div class="seg" id="modes"></div>
 <div class="grid" style="margin-top:10px">
  <label>Band<select id="q4096"></select></label>
  <label>Step<select id="q5120"></select></label>
  <label>Filter<select id="q4864"></select></label>
  <label>AGC / attenuator<select id="q4608"></select></label>
 </div>
 <div class="vol"><span style="min-width:0;font-weight:600;color:var(--muted)">Volume</span><input type="range" id="q4352" min="0" max="63"><span id="q4352v"></span></div>
</div>
<div class="card"><h2>Bands</h2><div class="chips" id="bands"></div></div>
<div class="scope"><h2><span>Band scope</span><span class="scbt"><button id="scb" class="acc">Sweep</button><button id="bvb">Band View</button></span></h2>
 <canvas id="sc" width="640" height="140"></canvas>
 <canvas id="bvc" width="640" height="380" style="display:none"></canvas>
 <div id="scl">Sweep measures the signal at 41 points around the frequency (the sound is muted for 2&ndash;3 seconds).
 Click a peak to tune to it.</div></div>
</section>
<section data-tab="mem"><div class="card"><h2>Memories</h2>
 <div id="mems"></div>
 <div class="row"><button id="msave">Save this station</button><a href="/memory" style="flex:1;text-align:center;padding:12px 0">Edit names</a></div></div></section>
<section data-tab="bcn"><div class="card"><h2>NCDXF/IARU beacons <span id="bclk" style="float:right;color:var(--muted);font-weight:600"></span></h2>
 <div id="bckw" class="hint" style="display:none;color:var(--accent);margin:0 0 8px"></div>
 <div class="bfw"><div class="bfh"><b>Follow a beacon</b><span id="bfolt"></span></div>
  <div class="bfr"><select id="bsel"></select><button id="bgo">Start</button><button id="bstop">Stop</button></div></div>
 <div class="bnds" id="bnds"></div>
 <svg id="map" viewBox="0 0 720 300" role="img" aria-label="World map of the 18 beacons">
  <g class="grid" id="mgrid"></g><path class="land" d="M224 288l3 1l3 0l-3 1l-2 1l-3 0l-2-1l-2 0l-3-1l-2-1l-2-2l4 1l3 1l1-2l2-1l2 0l1 3zM243 282l2 1l-4 1l-2 1l1-2l2 0zM501 279l-4 1l0-2l2 0l2 0zM651 262l2 0l2 0l2 0l0 2l-1 2l-2 1l-2 0l-1-2l-2-3l2 0zM706 262l2 0l0 2l-2 2l0 2l-3 0l-1 2l-1 2l-2 1l-2 0l-4-1l1-2l3-2l2-1l2-1l2-2l1-2l2-1zM709 252l2 2l3 2l2-1l1 2l-3 1l0 2l-2 3l-2 0l0-2l-2-2l1-3l0-3l-3-3l3 1zM694 224l-2 0l-2-2l-2-1l2 0l2 1l2 2zM717 215l-1 2l-1-2l2 0zM460 207l0 3l0 2l0 2l-1 2l-1 2l-1 3l-1 4l-1 3l-1 2l-3 1l-3-1l-1-3l0-3l1-2l1-2l-1-2l0-3l1-3l2 0l2 0l1-2l2-2l2-2l0-2l2 2zM647 208l2 0l2 2l0 3l1 3l1 2l2 1l3 2l1 2l0 2l2 0l1 2l2 2l2 2l0 2l0 2l1 3l-1 3l0 2l-1 2l-2 1l0 2l-2 2l-1 3l0 2l-3 1l-2 0l-2 2l-2-1l-2-1l-2 2l-2-1l-2 0l-2-1l-1-3l-2-2l-2 0l0-2l-2 2l1-2l1-2l-2 1l-2 2l-2-1l-1-3l-3-2l-3-1l-4 0l-3 1l-2 1l-2-1l-2 1l-2 1l-1 2l-3 0l-3 0l-2 1l-2 0l-2 1l-2 0l-2-1l-1-2l2-3l-2-3l0-2l-1-2l-1-2l-1-2l0-2l1 2l-1-3l0-2l1-2l0-2l3-1l2-2l2 0l3 0l2-1l2-1l1-2l2-1l1-3l1 2l0-2l2 0l0-2l1-2l2 0l2-1l2 1l2 1l2-3l1-2l2 0l2-1l0-2l2 2l2 0l2 0l2 0l0 2l-1 2l-1 2l2 1l2 1l2 2l2 1l3 0l1-2l0-3l0-3l1-2l0-2l1-2l1 3l1 2l0 2zM601 200l-3-1l2 0l2 1zM682 200l-2 0l-1-2l2 1zM609 200l-2 1l1-2l2-1l2-1l2 0l-2 1l-2 1zM596 196l2 1l-2 1l-3 0l2-1zM606 196l-3 2l-3 0l1-2l2 1l3-1zM680 197l-2-1l-2-1l2 0l2 2zM577 194l4 0l4 0l4 2l2 1l-2 1l-2-1l-2 0l-2 0l-2-1l-2-1l-2 0l-4 0l-2-1l1-2l3 0l2 1zM672 194l-2-1l-1-3l2 2l1 2zM664 191l-2 1l-2 1l-2-1l2-1l2 0l1-3l2 1l-1 2zM621 186l1 2l-2-1l-2 0l-2 0l3-1l2 0zM666 189l-2-2l-3-2l2 1l2 1l1 2zM628 182l1 4l2 1l2-2l2-2l2 0l3 2l2 0l3 2l4 1l2 1l1 2l3 1l-1 3l2 1l1 2l2 0l0 2l3 1l-2 0l-2 0l-2-1l-2-1l-2-3l-3-1l-2 1l0 2l-2 1l-3-1l-2-1l-2-1l-3 1l1-2l1-3l-5-3l-2 0l-3-2l-3-1l2-1l2 0l-4-1l-2-1l2-2l4 1zM610 177l-1 2l-2 1l-2-1l-3 0l-2 1l2 3l5-2l-2 2l-2 1l2 2l1 3l0 2l-2 0l1-2l-2 1l0-2l-1-3l-1 3l0 3l-2 0l0-2l0-2l-1-3l2-4l2-3l4 1l2 0l2-1zM617 178l-1 3l-1-3l0-2l2 1zM572 192l-3 0l-1-2l-3-2l-2-2l-1-2l-2-3l-2-3l-1-2l-2-1l-1-2l-3-3l4 0l2 1l1 2l3 3l2 0l2 1l1 2l2 1l0 2l1 2l2 1l1 4l0 3zM596 176l2 2l-2 0l-1 2l0 2l-2 1l0 2l-1 3l-2 0l-2-1l-4 0l-2-1l-2 0l0-3l-2-2l0-2l0-2l3 0l2-2l3-1l1-2l2-2l2-1l2-3l2 1l2 2l0 2l-2 3l1 2zM613 163l0 3l-2 0l0 2l-3 0l0-2l-1-2l-3 2l1-2l2-1l2 0l2-1l0-2l2 2zM522 168l-2-2l-1-2l1-4l2 1l1 2l1 2l-1 2zM238 160l-2 0l1-2l1 2zM608 159l-1 2l-2 0l1-2l2-1zM597 161l-3 2l3-2l1-2l1-2l0 2l-2 2zM604 156l2 1l-1 2l-1-2zM611 156l1 2l-2-1l1 2l-2-1l1-2zM603 154l0 2l-2-3l2 1zM603 143l2 1l0 2l-2 2l0 2l2 2l3 0l0 2l-2-1l-2-1l-2 1l-1-2l-1-2l0-2l1-2l0-2l2 0zM206 144l-2 0l2-1l2 1l-2 0zM215 140l2 1l3 0l2 0l1 2l-2 0l-2 1l-2 1l-2-1l-2 0l-2-1l2 0l2 0l-1-2zM581 143l-2 1l-2-1l0-2l3-1l2 0l-1 3zM49 142l-1-2l2 0l0 2zM201 134l2 1l3 2l2 1l2 1l2 0l-2 1l-3 0l-3 0l2-1l-2 0l-1-2l-2 0l-2-1l-3 0l-2-1l-2 1l-2 0l2-1l3-1l2 0l2 0l2 0zM602 134l-1 2l-1-2l1-3l2-2l1 2l-2 3zM629 112l-1 2l-2 1l-1-2l2-1l2 0zM429 109l-3 2l0-2l3 0zM407 109l3 0l2 0l-3 1l-2-1zM391 104l0 2l-2 0l-4-1l2-1l3 0zM378 98l2 1l-1 3l-2 0l0-3zM642 106l0 2l-1 2l-3 1l-4 0l-2 2l-2-1l-3-1l-3 1l-2 0l2 2l-1 3l-2 1l0-3l-2-2l2 0l3-3l5-1l2 0l2-4l2 1l3-2l2-3l0-2l3-2l1 3l0 2l-2 2l0 2zM379 96l-2-1l2-1l0 2zM648 92l3-1l0 2l-3 1l-2 2l-3-1l-1 2l-2 0l0-2l1-2l2 0l0-3l3 1l2 1zM233 87l3 0l-2 1l-2-1zM236 82l-3-1l-2-1l3 1l2 0zM113 83l-4-1l-3-1l-2-1l-1-2l2 1l2 0l2 1l3 2zM248 79l-2 1l2 0l2 1l3 1l1 2l0 3l-2-1l0-2l-3 2l-2-1l-2 0l-4 0l1-2l3-4l2-2l2 0l-1 2zM95 72l2 0l-1 2l2 2l-2-1l-2-2zM647 79l2 3l-3-1l-1 3l2 2l0 2l-2-1l-1-3l0-2l0-4l-1-2l0-3l2-1l2 3l0 4zM346 75l-3 2l-3-1l2-2l-1-2l2-1l2-1l2 0l2 1l-1 3l-2 1zM54 66l-2 1l-1-2l3-1l2 1l-2 1zM354 63l-2 2l2 0l2 0l-2 3l2 0l2 3l2 2l3 2l0 2l-2 1l-3 0l-3 1l-2 1l-2-1l-3 1l3-2l2-1l-3 0l2-2l-2-1l4-1l-1-2l-3-1l0-2l-2-2l0-2l2-1l2 0l2 0zM196 55l-2 1l-2 0l2-2l2 0zM17 52l2 1l2 0l2 0l-2 1l-2 0l-2-1zM190 49l2 1l2 0l3 1l3 2l-2 0l-3 0l-3 0l-3 1l-3-1l2-3l2-1zM331 47l2 3l-3 1l-6 2l-4 0l-6-1l2-1l-4-1l4 0l-5-1l2-2l3 0l3 2l3-2l2 1l4-1l3 0zM208 46l-2 0l0-2l2-1l2 1l-2 2zM0 42l5 2l5 2l6 0l4 2l-2 1l-3 0l0 2l-3 0l-4-1l-2-1l-3 0l-3-1l0 2zM720 50l-3 1l-2 0l2 1l2 2l-4 1l-6 1l-2 1l-3 1l-3 1l-3 0l-5 1l-3 1l-3-1l-1 2l-2 2l2 1l0 3l-2 0l0 2l-3 1l-1 3l-3 0l-1 2l-2 2l-2-4l-1-5l1-3l2-1l3-1l3-3l4-2l3-1l2-3l-2 0l-2 2l-5 2l-1-3l-6 1l-5 3l2 2l-4 0l-3 0l-3-1l-3 1l-6-1l-7 1l-6 4l-8 5l3 0l3 1l2-1l2 1l3 2l0 2l-2 2l0 2l-1 3l-3 3l-3 4l-3 2l-4 2l-2-1l-3 2l-2 1l-1 2l-2 2l-2 0l0 2l2 1l1 2l1 4l-3 1l-3 1l0-2l-1-2l2-1l-2-1l-2-1l0-2l-1-2l-3 1l-2 1l-2 0l1-2l0-2l-4 2l-3 2l0 2l2 0l1 2l3-2l3 1l-3 2l-3 2l1 2l1 2l1 2l2 2l-1 2l1 3l-1 2l-2 2l-2 3l-2 2l-2 2l-3 1l-2 1l-2 1l-2 0l-2 1l-2 0l-1 2l-2-1l-2-1l-4 2l-2 3l2 2l2 3l2 1l2 5l-1 4l-4 2l-1 2l-3 2l0-3l-3-1l-2-3l-2-1l-1-2l-2 0l0 2l-1 3l-1 2l0 2l2 0l1 3l2 2l2 1l2 2l0 2l0 2l1 3l-3-1l-2-2l-2-2l0-2l0-2l-2-2l-1-2l-2-1l1-3l1-3l-1-3l-1-4l-1-2l-1-2l-3 3l-3-1l1-3l-2-4l-2-2l-1-2l-1-3l-2 0l0 2l-2 0l-3 1l-2 0l0 2l-4 2l-2 2l-2 2l-2 1l-2 2l-2 2l0 2l1 2l-1 2l0 3l-2 2l-2 2l-3-1l-1-3l-1-2l-1-2l-1-3l-2-4l-1-4l0-2l0-3l-1-2l-3 1l-4-2l1-2l-3-1l-2-2l-1-2l-4 1l-3 0l-3 0l-4-1l-2 0l-2 0l-1-3l-3 0l-2 1l-2-1l-2-1l-2-1l-1-2l-2-2l-2-1l-2 1l1 3l1 2l2 2l0 2l2 1l0-2l1 2l0 2l2 0l2 0l2-2l2-1l2-2l0 2l1 3l2 1l2 1l2 1l-1 2l-2 2l-2 2l-2 2l-2 1l0 2l-3 0l-2 1l-2 1l-2 2l-3 1l-2 1l-2 1l-2 0l-2 0l-1 2l-2 0l-2-1l1-2l-1-2l0-2l-1-2l-1-2l-2-1l0-2l-2-1l-2-3l0-2l-1-2l-2-2l-1-2l-1-2l-2-2l-2-1l1-2l-2 2l-2-1l-1-3l0 3l2 2l1 3l2 2l1 2l0 2l2 2l1 2l0 2l1 3l2 1l1 2l1 2l3 3l3 2l1 2l-1 2l2 0l1 2l3 0l2-1l2 0l2-1l2 0l2 0l1 2l-1 3l-1 2l-1 2l-2 3l-2 3l-2 2l-2 2l-3 2l-2 1l-2 3l-2 2l-2 3l-1 2l-2 3l2 2l0 2l0 2l1 2l1 2l0 2l0 4l0 3l-2 2l-2 1l-2 1l-2 2l-3 2l-1 2l1 2l1 3l0 2l-3 2l-2 1l0 2l-1 2l0 2l-2 2l-2 2l-3 3l-2 2l-3 1l-3 1l-3 0l-2 0l-2 1l-2 0l-2 1l-2-2l-1-3l0-2l-1-2l-2-4l-2-1l-1-2l0-2l-1-4l0-3l-1-2l-2-4l-2-3l-1-3l1-3l1-3l2-2l0-2l0-2l-1-3l0-3l-2-2l0-3l-2-2l-2-2l-1-2l-1-2l1-3l0-4l0-2l-2-2l-2 0l-2 1l-2-2l-2-3l-2 0l-2 0l-3 1l-3 1l-3 2l-2-1l-2 0l-4 0l-3 1l-3-1l-2-1l-2-1l-1-2l-2-1l-1-3l-2-2l-2-2l-2-1l-1-2l0-2l-1-2l1-2l0-2l1-3l-1-2l0-2l-1-2l0-2l1-2l2-3l1-2l1-2l3-2l3-1l1-2l3-2l-1-2l1-2l2-2l2-1l3-3l0-2l2 0l3 1l2 1l3-1l2-1l3-1l3-1l4 0l3 0l2 0l2 0l2-1l1 2l2-1l-1 2l1 2l-2 1l2 1l1 2l2 0l3 1l2 0l1 2l2 1l3 0l2 1l2-1l0-2l2-1l4 0l2 1l2 0l3 1l2 0l2 1l2 0l3-1l2 1l2 0l2 0l2-2l0-2l1-2l1-3l0-2l-3-1l-1 2l-3 0l-2-1l-2 0l-2 1l-2-1l-2 0l-1-2l0-3l-2-1l3-2l3 0l4-1l3-1l2-1l3 0l4 1l3 1l2 0l2 0l2-1l0-2l-2-1l-4-3l-2 0l-2-1l2-1l0-2l3-1l-2 0l-2 1l-2 0l-2 0l0 2l3 0l-3 1l-2 1l-3-2l2-1l-4-1l-2 0l-2 2l-2 4l-2 2l1 2l2 0l-3 1l-2 2l-1-2l-2 0l-3 1l2 1l-2 0l-2-1l1 2l1 2l1 2l-2-1l0 3l-3-1l-1-3l-2-2l-1-2l0-2l-1-2l-3-1l-3-1l-2-1l0-2l-2 0l-2-1l-1 2l2 2l3 3l2 0l2 2l3 1l-2 0l-2 1l1 2l-2 2l0-2l-1-2l-2-1l-2-1l-3-1l-2-2l-2-3l-2-1l-2 1l-3 2l-4-1l-3 1l0 2l-2 2l-2 0l-2 2l0 3l-1 2l-2 0l-1 2l-3 0l-2 0l-2 1l-2-2l-2 0l-2 0l-1-3l-1-2l1-3l0-2l-1-2l3-1l2 0l3 0l2 0l2 0l3 0l2-5l-2-2l-2-1l-3-1l2-2l4 1l-1-3l2 1l5-1l0-2l2 0l2-1l2-3l3-1l2 0l2 0l2-1l-1-2l-1-3l3-1l2-1l0 2l-2 2l1 2l2 0l2 1l3 0l3 0l3-1l2-1l2 1l2 0l4-1l-1-2l0-2l3-2l2 2l2-2l-2-1l2-2l3 0l2 0l2 0l2-1l-2-1l-3 0l-4 1l-3 0l-3-1l0-2l-1-2l3-3l4-2l2 0l-3-2l-4 1l-2 1l-2 3l-4 2l-2 2l2 2l2 1l-2 2l-2 1l-1 3l-1 2l-3 0l-3 1l-1-2l-1-2l-2-3l-5 1l-3 1l-3-1l0-2l-1-5l2-1l5-2l4-2l4-3l5-4l3-1l5-3l5-1l3 1l3-2l4 0l3 0l7 1l-3 1l2 1l2-1l4 1l5 1l8 2l1 2l-2 1l-3 1l-9-2l-2 1l4 1l0 3l2 1l2 0l-1-2l6 1l2-1l3-3l2 0l2 1l1-2l-2-1l0-2l6 1l-2 1l2 2l3-1l4-2l7-2l2 0l-2 2l2 0l2-1l4 0l3-1l2 1l2-1l-2-1l7 0l3 1l7 2l-1-2l-2-1l-1-2l4-3l1-2l2 0l5 0l1 2l-2 1l2 2l-1 3l2 1l-1 2l-3 2l2 1l3-2l2-2l0-2l-2 0l1-3l-3-2l4-1l-1-2l2 1l0 2l2 1l-1-2l3-1l4 0l4 2l-2-2l0-2l4-1l4 0l5 0l-2-1l2-1l3 0l4-1l5-1l6 0l6-1l4 0l2-2l5 0l3 0l-3 1l5 0l2 1l6 0l5 1l-1 2l-6 1l4 1l2 0l2 1l3-1l7 1l8 1l5-1l3 0l3 1l0 2l2 2l4 0l2-2l3 1l3 0l4 0l5 0l-2-2l3-1l18 2l2 1l5 1l8 0l4 0l2 1l-1 2l3 0l3 0l3 0l4 0l4 0l3 2l3-1l-2-1l7-1l4 0l6 1zM458 97l1 2l2 0l-2 1l-1 2l0 3l2 0l2 1l3 1l3-1l-1-2l1-2l-2-1l0-3l2 1l0-2l-2-1l0 2l-1-2l0-2l-2 0l-1-2l1-2l3-1l0-3l-2 0l-2 0l-2 1l-2 0l-3 2l-2 2l2 2l2 3zM169 42l-2 0l-2 0l-2 0l-3-1l2 0l2-1l2 0l3 2zM0 37l2 0l3 0l-2 1l-3 0zM179 41l0 2l3-2l2 2l1 3l2-2l2-2l0-2l3 0l3 1l2 1l-1 2l1 2l-4 1l-2 0l-3 0l-2 3l-3 2l-3 0l-2 2l-2 0l-2 2l-2 2l-1 2l0 2l3 0l0 2l1 2l3-1l4 1l2 1l4 2l2 0l3 1l2 0l1 3l1 3l3 2l2-1l1-2l-1-3l-2-1l4-1l2-2l1-2l-2-2l-2-2l2-2l-1-2l0-3l5 0l2 1l3 0l3 1l4 1l0 2l0 2l2 0l2 2l3-2l2-2l2 1l3 3l2 2l2 2l2 2l3 0l2 2l2 1l1 3l-2 0l-5 2l-2 2l-3 0l-5-1l-3 0l-2 1l-4 2l-3 3l-2 1l5-3l4-1l3 0l2 1l-2 1l0 2l1 2l3 1l3-1l2-2l1 2l-2 1l-5 2l-4 2l-1-2l3-2l-3 0l-2 1l-2 1l-2 1l-2 1l-2 1l1 2l-3 1l-2 1l2 0l-3 1l-2 0l1 2l-2 1l-1 2l-1 2l1-2l-2-2l0 2l0 2l2 3l-2 1l-2 1l-2 1l-1 2l-3 1l-2 2l0 2l1 3l1 2l1 2l0 2l-1 2l-2-1l-1-2l-1-2l0-2l-2-3l-3 1l-2-1l-3-1l-2 0l-2 1l0 2l-3 0l-3-1l-3 0l-3 2l-2 0l-2 2l0 2l0 3l-1 4l1 2l1 3l1 2l3 2l3 0l3 0l2-2l1-2l2-2l2 0l2 0l0 2l0 2l-1 2l-1 2l0 2l0 2l2-1l2 0l2 0l2 0l2 1l0 2l0 2l0 2l0 2l0 2l2 2l2 1l2 0l2-1l2 0l2 1l3-1l1-2l2-1l2 0l2-1l1-2l2 1l-2 1l1 2l0 3l1-2l-1-2l3-1l2 0l2 1l4 1l2 1l4-1l2 0l2 2l1 2l3 1l1 2l2 1l3 1l2 0l2 0l2 1l2 2l2 2l1 3l1 2l-1 2l4 0l0 2l4 0l3 1l1 2l2 0l4 1l3 0l3 1l3 3l3 0l1 3l1 2l-1 3l-4 4l-1 2l-2 2l-1 2l0 3l0 3l-1 2l-1 3l-2 3l0 2l-2 1l-2 1l-3 1l-2 1l-2 0l-2 2l-2 2l0 2l0 2l-2 2l-2 4l-2 2l-2 0l0 2l-2 2l-3 2l-2 0l-2-1l-2 0l2 2l1 2l-2 3l-3 1l-4 1l-3 0l0 2l0 2l-3 0l-2 0l0 2l2 0l-1 2l-2 3l-2 1l-2 1l0 2l2 1l2 0l-1 2l-2 1l-2 3l-2 1l0 3l2 1l-3 0l-3 1l0 2l-3-1l-2-1l-3-1l-1-2l0-2l0-4l1-2l2-1l-3-1l2-1l0-4l3 1l1-4l-2-1l0 3l-2-1l1-2l1-4l0-3l0-3l2-3l1-3l1-3l0-3l0-2l0-2l1-3l1-4l0-4l1-4l0-3l-1-3l-2-1l-4-3l-3-2l-2-2l-1-2l-1-3l-2-3l-2-4l-2-3l-3-2l0-3l2-2l1-2l-2-1l0-2l2-3l2-2l1-2l2-2l0-2l0-2l0-2l-1-2l0-2l-2-1l-2 1l0 2l-2 1l0-2l-2 0l-2-1l-2-2l-2-1l-2 0l1-2l-2-2l-2-2l-2 0l-2-1l-2-1l-2 0l-4-3l-2-1l-2 0l-2 1l-2-1l-3-1l-4-1l-2-2l-3-1l-3-2l-1-2l0-2l0-2l-3-3l-2-1l-3-2l0-2l-2-1l0-2l-3-1l-1-2l-1-3l-2-1l-2-1l0 2l1 2l2 2l1 2l2 2l1 3l2 1l1 2l1 2l-2-1l-2-2l-1-2l-2-2l-2-1l-2-1l2-1l-2-3l-2-1l-1-2l-1-3l-2-2l-2-1l-3-1l-2-3l-2-3l-2-3l-1-2l0-2l0-2l-1-2l1-5l0-3l-1-2l3 0l1 2l0-2l-1-2l-4-2l-5-2l-1-3l-2-1l-3-3l-3-2l0-2l-3-1l-1-2l-2 0l-3 0l-3-1l-4-2l-2 0l-3-1l-3 0l-4-1l-2-1l-2 1l-3 2l-2 0l-2 1l0-3l2-1l-3 1l-4 2l0 3l-3 1l-2 0l-3 2l-3 2l-2 0l-3 1l-2 1l-4 0l2-1l2-1l2-1l3 0l4-2l2-1l0-2l-2-1l-2 0l-2 0l-2 1l-1-2l-4-1l-3-1l-1-2l2-2l2-1l2 0l3-1l0-2l-2 0l-2 0l-3 0l-3 0l-3-2l3-1l4-1l2 0l4 1l-2-1l-2-1l-2-1l-2-1l-3-1l2-1l3 0l3-1l2-2l2 0l4-1l2 0l3-1l3 1l2 0l4 0l3 1l2 0l4 1l4 0l4 0l3 0l2 1l4 0l3 1l2 0l2-1l2 0l3 0l3-1l3 0l2 0l2-1l4 2l3-1l3 1l3-1l3 1l5 1l3 0l2 0l2 1l-3 1l4 1l5-1l2 0l2 1l2-1l-2-1l2 0l2 0l2-1l3 2l3 0l3 1l3-1l3 0l2-1l3 1l3 0l1-2l-3-1l-2-1l0-2l3-2l2 0l2 1l3 3l-2 1l4 0zM132 34l3 0l3 1l2-1l2 1l2 2l-1-3l2 0l2 0l2 1l1 2l4 2l4 1l-3 1l-3 1l-4 0l-2 0l-4 0l-6 1l-3 0l-3-2l-2 1l-3-2l2 0l3 0l3 0l2-1l-4 0l-4 0l-3 0l4-2l-3 0l-4 0l2-2l7-2l2 1zM151 33l-2 1l-3-1l3 0l2 0zM207 34l-2 0l-2 0l-2 1l-3-2l6 0l3 1zM187 34l3-1l5-1l4 3l3 0l2-1l5 2l3 0l4 1l2 1l4 1l2 1l2 2l-4 1l5 1l3 0l3 2l3 0l0 2l-4 2l-2-1l-3-2l-3 0l0 2l2 1l3 1l2 2l-1 2l-3-1l-5-1l3 1l2 1l-5 0l-4-1l-2-1l-3-1l-3-1l-5 1l-2-1l1-2l4 0l4 0l0-2l3-2l-2-1l-3-1l-4-1l2 0l-3-2l-3 0l-5 1l-7-1l-4-1l-3 0l-2-1l2 0l-3 0l0-2l1-2l2-1l5-1l-1 2zM159 32l3 1l3-1l-1 2l3 1l0 2l-4 0l-2 0l-6-2l4 0l-2-2l2-1zM647 34l-3 0l-4-1l2-1l2 0l3 1zM174 34l-3 2l-2 0l-1-2l1-2l2 0l4 0l4 0l-3 2l-2 0zM119 37l-5 1l-6-2l2-2l2-1l-2-2l7 0l3 1l5 0l2 0l2 1l-3 1l-4 1l-3 1zM661 30l-2 1l-3-1l-4 0l4-1l5 1zM173 30l-4 1l-3-1l4-1l2 0zM650 29l-9 1l-3 1l-4-2l4-1l5 0l7 1zM163 27l2 0l0 2l-5 1l-2 0l-3-1l0-2l2 0l3 0l3 0zM144 28l2 0l2 0l-1 2l-6 0l-5 1l-3 0l3-1l-9 0l-2 0l2-2l2-1l6 1l3 1l4 0l-3-2l2-1l2 1zM475 39l-8-1l-4-1l2-1l0-2l4-1l-2-1l5-1l4-2l6-2l7 0l3-1l4 0l2 1l-2 1l-7 1l-6 0l-6 2l-3 2l-3 2l0 2l4 2zM171 26l2 0l4 0l2 1l3 2l2 0l3 0l3 0l4-1l4 1l2 0l-1 2l-3 0l-2 0l-6 0l-4 0l-4 0l-5-1l-1-2l-2-1l-4 0l-2-1l5 0zM128 25l-2 2l-2 0l-4 1l-3 0l-3 0l4-2l4-1l3 0l3 0zM172 25l-4 0l3-1l2 1zM140 25l-4 0l-3 0l2-1l2 0l3 0zM409 24l-4 1l-4 0l2-1l3-1l3 1zM141 23l-3 0l-3 0l2-1l4 1zM168 24l-3 0l-2-1l2-1l4 1zM160 23l-3 1l-3-1l-4 0l2 0l-3-1l4 0l5 0l2 1zM570 23l-11 1l4-2l3-1l5 2zM397 21l6 1l-5 1l-3 2l-3 1l-4-1l-2-1l-4-2l4-2l4 1l4-1l3 1zM411 19l4 1l-3 1l-6 0l-6 0l-3-1l-2-1l6 0l3 0l2 0l5 0zM462 19l-2 0l-2 0l-3 1l-2 0l-3-1l4-1l3 0l3 0l3 1zM560 22l-4 0l-6 0l-3-1l-2-1l-3-1l6-1l4-1l4 2l4 1l0 2zM186 21l2 0l-2 1l-4 1l-4 1l-4-1l-2-1l2-1l-4 0l-2 0l0-2l3-1l4-1l3 2l3 0l3 0l2 2zM223 14l5 0l5 0l3 1l-5 1l-5 1l3 0l-5 1l-3 1l-3 1l-4 1l-2 0l-6 0l3 1l-2 2l-3 0l-4 2l4 0l-5 2l-5-1l-6 0l-3 0l-4 0l3-1l-1-2l2 0l5 1l-3-1l-3-1l2-1l3 0l-2-1l-1-2l6 1l4-1l-4 0l-7 0l-4-1l-4-1l3-1l2 0l4-1l3 0l2 0l3 0l4-1l3 0l6 0l2 0l5 0l5 0l4 0zM306 13l12 2l-3 0l-8 0l-11 1l8 0l6 0l4 0l2 1l-2 1l5-1l9-1l6 1l2 0l-9 2l-7 1l5 0l-3 1l-1 4l2 1l-3 0l-3 1l3 1l1 2l-2 0l2 1l-4 1l2 0l-3 1l-3 0l2 2l-4 0l2 1l3 1l0 2l-3 0l-2-1l-2-1l-2 3l6 0l2 0l-5 1l-5 2l-6 1l-3 0l-2 1l-2 2l-5 1l-4 1l-3 0l-1 3l-5 3l0 3l-1 2l-3 0l-3-2l-4 0l-3-3l-3-2l-1-2l-3-3l0-2l1-3l3 0l1-3l-2 1l-3 0l-2 0l-1-2l3-1l4 1l-3-1l-2-1l-2 0l-2 0l3-2l-2-1l-4-3l-2-1l-6-2l-4 0l-5 0l-5 0l-2-1l-4-1l5-1l4 0l-8 0l-5-1l8-2l8-1l-5-1l2-1l7-1l3-1l3-1l7 0l6 0l2 0l5-1l5 1l3 0l4 1l-5-1l7-2l7 0l3-1l7 0l16 0z"/><path id="mnight" fill="rgba(0,0,40,.45)" stroke="#f5c542" stroke-width=".6" stroke-opacity=".5" d=""></path><g id="mstn"></g></svg>
 <div class="lg"><span><i style="background:#06D7A0"></i>Heard well</span><span><i style="background:#f5c542"></i>Heard weakly</span><span><i style="background:#5b6b72"></i>Not heard</span><span><i style="background:transparent;border:1.5px solid #dce6ea"></i>Not checked yet</span></div>
 <p class="hint" id="bhint">Pulsing rings show the five beacons on the air now, one per frequency, each for 10 seconds; while the radio is on a beacon frequency, only the beacon on that frequency pulses. Tap a frequency to tune there in CW: the radio then checks every beacon slot and colours what it hears. To follow one beacon across the bands, choose it at the top and press <b>Start</b> (or tap it on the map): the radio goes to that beacon in CW at once. It changes band by itself every 10 seconds while the beacon is on the air and waits on 14.100 MHz while it is silent (130 of every 180 seconds), until you press <b>Stop</b>, which takes the radio back to where it was before, or tune away or choose another band, which ends it where you are. The line beside the buttons counts down to its next turn. The radio's clock must be set.</p></div><div class="card"><h2 style="display:flex;justify-content:space-between;align-items:baseline;gap:12px">Propagation <button class="pop" onclick="popOut('bcn')" title="Open in its own window">&#x2197;</button><span id="pst" style="color:var(--muted);font-weight:600"></span></h2>
 <div id="pfig" style="font-size:14px"></div>
 <div id="psun" style="font-size:13px;color:var(--muted);margin-top:4px"></div>
 <table id="pbt" style="width:100%;font-size:13px;margin-top:8px;border-collapse:collapse"></table>
 <h2 style="font-size:14px;margin:12px 0 4px">Best bands now from your locator</h2>
 <table id="pbest" style="width:100%;font-size:13px;border-collapse:collapse"></table>
 <svg id="pkp" viewBox="0 0 360 80" style="width:100%;margin-top:10px"></svg>
 <p style="color:var(--muted);font-size:12px;margin:6px 0 0">Band conditions: hamqsl.com (N0NBH). Kp forecast: NOAA SWPC. The shaded part of the map is night; the line is the grey line. "Best bands" is an estimate from the day or night along each path.</p></div>
</section>
<section data-tab="oa"><div class="card"><h2 style="display:flex;flex-wrap:wrap;justify-content:space-between;align-items:baseline;gap:6px 12px">EiBi <button class="pop" onclick="popOut('oa')" title="Open in its own window">&#x2197;</button><span class="eseg"><button id="ev0" class="on" type="button">On air now</button><button id="ev1" type="button">Full schedule</button></span><span style="display:flex;align-items:baseline;gap:10px;margin-left:auto"><span id="oast" style="color:var(--muted);font-weight:600"></span><button id="oare" type="button" title="Read the list from the radio again" style="flex:0 0 auto;padding:5px 10px;font-size:13px;border:1px solid var(--line);border-radius:8px;background:#06171e;color:var(--text);cursor:pointer">&#x21bb;</button><button id="oaload" type="button" title="Download the season's EiBi schedule to the radio over its Wi-Fi (about half a minute; the radio shows the progress). The same as Menu → Ham &amp; SWL → Load EiBi" style="flex:0 0 auto;padding:5px 12px;font-size:13px;border:1px solid var(--line);border-radius:8px;background:#06171e;color:var(--text);cursor:pointer">&#11015; Load EiBi</button></span></h2>
 <div class="eset"><span class="esp">Refresh <select id="erf"><option value="0">When opened</option><option value="1">Quarter hour</option><option value="2">At schedule changes</option><option value="3">Every minute</option></select></span><span class="esp">Times <select id="etm"><option value="0">Local (radio's time zone)</option><option value="1">UTC</option></select></span><span class="esp">Range <select id="erg"><option value="0">All LW-SW</option><option value="1">Current band</option></select></span><span id="ern"></span></div>
 <div id="oav">
 <div class="row" style="flex-wrap:wrap;gap:6px"><select id="oab" style="flex:1;min-width:90px"></select><select id="oal" style="flex:1;min-width:90px"></select><select id="oac" style="flex:1;min-width:110px"></select><select id="oas" style="flex:1;min-width:110px"><option value="f">By frequency</option><option value="d">By distance</option><option value="h">Likely heard now</option></select><input id="oaq" placeholder="Station, country, language, target, kHz or time (18:30)" style="flex:2;min-width:120px;padding:9px 8px;border-radius:8px;border:1px solid var(--line);background:#06171e;color:var(--text);font:600 14px system-ui,sans-serif"></div>
 <div class="oaw"><table id="oatab"><thead><tr><th>kHz</th><th>Station</th><th>Lang</th><th>Country</th><th title="From your locator to the broadcaster's country (its capital: the transmitter can be elsewhere)">km &middot; dir</th><th>To</th><th id="oatz">Local</th></tr></thead><tbody></tbody></table></div>
 </div>
 <div id="eav" style="display:none">
 <div class="esum" id="easum"></div>
 <div class="row" style="flex-wrap:wrap;gap:6px"><select id="eab" style="flex:1;min-width:90px"></select><select id="eal" style="flex:1;min-width:90px"></select><select id="eac" style="flex:1;min-width:110px"></select><select id="ead" style="flex:1;min-width:90px"><option value="">Any day</option><option value="0">Monday</option><option value="1">Tuesday</option><option value="2">Wednesday</option><option value="3">Thursday</option><option value="4">Friday</option><option value="5">Saturday</option><option value="6">Sunday</option></select><select id="eah" style="flex:1;min-width:90px"></select><select id="eas" style="flex:1;min-width:110px"><option value="f">By frequency</option><option value="n">By station</option><option value="c">By country</option><option value="d">By distance</option></select><label style="display:flex;align-items:center;gap:4px;color:var(--muted);font-size:13px"><input type="checkbox" id="eao"> On air now only</label><input id="eaq" placeholder="Station, country, language, target, kHz or time (18:30)" style="flex:2;min-width:140px;padding:9px 8px;border-radius:8px;border:1px solid var(--line);background:#06171e;color:var(--text);font:600 14px system-ui,sans-serif"></div>
 <div class="oaw"><table id="eatab"><thead><tr><th>kHz</th><th>Station</th><th>Lang</th><th>Country</th><th>To</th><th id="eatz">Local</th><th>Days</th><th>km &middot; dir</th></tr></thead><tbody></tbody></table></div>
 <div id="eamore" style="color:var(--muted);font-size:12px;margin:8px 0 0"></div>
 </div>
 <p style="color:var(--muted);font-size:12px;margin:8px 0 0">From the EiBi schedule on the radio. Click a station to tune there. <b>On air now</b>: the stations broadcasting now; the dot is an estimate of whether a station can be heard here now (green likely, yellow perhaps, grey unlikely); <b>Likely heard now</b> lists only those. <b>Full schedule</b>: every line of the schedule, on air or not (green dot: on air now). <b>Refresh</b>, <b>Times</b> and <b>Range</b> are the same settings as on the radio (Menu &rarr; Ham &amp; SWL &rarr; EiBi). <b>Load EiBi</b> downloads the season's schedule to the radio over its Wi-Fi: at each new season (end of March and October).</p></div></section>
<section data-tab="dec"><div class="card"><h2 style="display:flex;flex-wrap:wrap;justify-content:space-between;align-items:baseline;gap:2px 12px">Decodes <button class="pop" onclick="popOut('dec')" title="Open in its own window">&#x2197;</button><span id="dmode" style="color:var(--muted);font-weight:600">Choose a decoder and press Start</span></h2>
<div class="bfw"><div class="bfh"><b>Decoder on the radio</b><span id="dpst"></span></div>
 <div class="dpr"><select id="dpsel" aria-label="Decoder"></select><select id="dpch" aria-label="Band"></select><button id="dpgo">Start</button><button id="dpstop">Stop</button></div>
 <div id="dtune" class="dtr" style="display:none"><button class="big" data-hold="r" title="As the radio's knob">&#9664;</button><span id="dtf"></span><button class="big" data-hold="R" title="As the radio's knob">&#9654;</button><input id="dtin" inputmode="decimal" placeholder="kHz, e.g. 10099.3" aria-label="Frequency in kHz"><button id="dtgo">Tune</button></div>
 <p class="hint"><b>Start</b> opens the decoder on the radio, as its menu does. FT8 and FT4 go to the band you choose, NAVTEX to the channel you choose. RTTY, RTTY DWD, PSK31, WEFAX and SSTV go to the frequency you choose, or stay where the radio is tuned (<b>As tuned</b>); each keeps its own frequency, and none works on FM. CW decodes where the radio is (from FM or AM it goes to CW on its last CW frequency). While one runs, <b>&#9664; &#9654;</b> turn the radio's knob (the next frequency of the mode's list, or the next NAVTEX channel) and <b>Tune</b> goes to the frequency you type, staying in USB. <b>Stop</b> closes it and the radio goes back to where it was.</p>
 <div id="nvb" style="display:none"><div class="bfh"><b>NAVTEX timetable</b><span id="nvst"></span></div>
  <p id="nvsw" class="hint" style="display:none;margin:0">No timetable for this channel. It is one of the eight short-wave channels for safety information on the high seas, beyond the reach of NAVTEX: the same kind of signal and the same decoder, from far away when the band is open. Few stations send there, each at its own times. The timetable covers 518, 490 and 4209.5 kHz.</p>
  <div id="nvin"><div class="nvc"><label>Order<select id="nvord"><option value="t">Next on the air</option><option value="d">Nearest first</option></select></label>
  <label>Range<select id="nvrng"><option value="0">All stations</option><option value="1500">Within 1500 km</option><option value="3000">Within 3000 km</option><option value="6000">Within 6000 km</option></select></label></div>
  <div style="overflow-x:auto"><table id="nvtab"><thead><tr><th>UTC</th><th>When</th><th>ID</th><th>Station</th><th>Country</th><th>km</th></tr></thead><tbody></tbody></table></div>
  <p class="dbtn" style="margin:8px 0 0"><button id="nvmore">Show all</button></p>
  <p class="hint">Every NAVTEX station sends for ten minutes every four hours, at the turn its letter (ID) gives it; the same letter opens each of its messages, as in ZCZC <b>F</b>A12. <b>now</b> marks who is on the air; a click on a line starts NAVTEX on this channel. 518 kHz is in English, 490 kHz in the country's language, 4209.5 kHz carries far on short wave. Night is best on 518 and 490. From public station lists, checked on 22 Nov 2026; stations change. Not for navigation.</p></div></div></div>
<canvas id="dwf" width="600" height="110" style="width:100%;height:110px;background:#041F29;border-radius:8px 8px 0 0;display:block"></canvas><div id="dwfx" style="position:relative;height:16px;font-size:10px;color:var(--muted);background:#06171e;border-radius:0 0 8px 8px;margin-bottom:8px"></div>
<div id="dsv" style="display:none;margin-top:8px"><div style="display:flex;justify-content:space-between;color:var(--muted);font-size:13px;margin-bottom:4px"><span id="dsvm">SSTV</span><span id="dsvl"></span></div><canvas id="dsvc" width="320" height="256" style="width:100%;max-width:640px;image-rendering:pixelated;background:#000;border-radius:8px"></canvas><p class="dbtn" style="margin:8px 0 0"><button onclick="(()=>{const a=document.createElement('a');a.href=$('dsvc').toDataURL('image/png');a.download='resonik-sstv-'+new Date().toISOString().replace(/[:.]/g,'-').slice(0,19)+'.png';a.click();})()">Save picture</button></p></div>
<canvas id="dfax" width="600" height="400" style="width:100%;display:none;background:#fff;border-radius:8px;margin-top:8px"></canvas>
<p id="dfaxsave" class="dbtn" style="display:none;margin:8px 0 0"><button onclick="(()=>{const a=document.createElement('a');a.href=$('dfax').toDataURL('image/png');a.download='resonik-wefax.png';a.click();})()">Save picture</button></p>
<div id="dtxt" style="font-family:monospace;white-space:pre-wrap;word-break:break-all;min-height:1.2em;margin:8px 0"></div>
<div id="dlog"></div>
<p id="dlogb" class="dbtn" style="display:none;margin:8px 0 0"><button id="dtsave">Save text</button><button id="dtclr">Clear text</button></p>
<p id="daud" class="dbtn" style="display:none;margin:8px 0 0"><button id="dasave">Save audio (WAV)</button></p>
<svg id="dmap" viewBox="0 0 720 300" role="img" aria-label="Map of the stations heard" style="width:100%;margin-top:8px"></svg>
<div class="dctl"><label>My locator<input id="dqth" maxlength="6" placeholder="LL58"></label>
<label>DX alarm<input id="dalarm" placeholder="call or country"></label>
<label>Decoder audio<select id="daud" onchange="setv(19712,this.value)"><option value="0">3 kHz (fast)</option><option value="1">6 kHz (full)</option></select></label>
<div class="dbtn"><button id="dsave">Save log</button><button id="dclr">Clear</button></div></div>
<p class="hint"><b>Decoder audio.</b> <b>3 kHz</b> holds everything FT8, FT4, RTTY, NAVTEX, PSK31 and WEFAX use, and keeps the radio and this page quick: leave it there. <b>6 kHz</b> takes in twice as much of the radio's sound, as versions before R5 did; the radio works twice as hard and this page gets slower, so choose it only if you get fewer decodes than you expect, and compare. The change applies at once and the waterfall starts again. On the radio: Menu &rarr; Ham &amp; SWL &rarr; Dec. Audio.</p>
<div style="overflow-x:auto"><table id="dtab"><thead><tr><th>UTC</th><th>Mode</th><th>dB</th><th>Call</th><th>Country</th><th title="Distance and direction from My locator to the locator in the message">km</th><th>Message</th></tr></thead><tbody></tbody></table></div>
</div></section>
<section data-tab="set"><div id="sets"></div></section>
<section data-tab="more">
<details class="card" id="scr"><summary>Radio screen</summary>
 <p class="hint" style="margin-top:0">The radio's own screen, for its menus and the FT8 and CW pages. Only sent while this is open.</p>
 <div class="screen"><canvas id="c" width="320" height="170"></canvas></div>
 <div class="row">
  <button class="big" data-hold="r">&#9664;</button><button class="big acc" data-cmd="e" title="Enter">Click</button><button class="big" data-hold="R">&#9654;</button>
 </div>
 <div class="row"><button data-cmd="E" title="Space">Press</button></div>
</details>
<details class="card audio" id="aud"><summary>Listen (experimental)</summary><button id="au" style="width:100%;margin-bottom:8px">&#128266; Listen</button>
 <label style="display:block;margin-bottom:6px;color:var(--text)">Radio speaker while listening
  <select id="sil" style="margin-left:6px;padding:4px 6px;border-radius:6px;background:#06171e;color:var(--text);border:1px solid var(--line)">
   <option value="0" selected>Normal (best web sound)</option><option value="4">Quieter</option><option value="8">Quietest</option></select></label>
 <label style="display:block;margin-bottom:6px;color:var(--text)">Hiss filter
  <select id="hf" style="margin-left:6px;padding:4px 6px;border-radius:6px;background:#06171e;color:var(--text);border:1px solid var(--line)">
   <option value="0">Off</option><option value="3400">Light (3.4 kHz)</option><option value="2800" selected>Medium (2.8 kHz)</option><option value="2200">Strong (2.2 kHz)</option></select></label>
 <span id="ai">Audio needs a V4B board (speaker line on GPIO11). Wi-Fi and the receiver share the processor's
 ADC, so the sound is phone quality and can drop out. Headphones in the radio cut it.</span></details>
</section>
<p class="hint">Keyboard: &larr; &rarr; tune, + &minus; volume. Settings change on the radio at once and are saved as from its own menu.
Bluetooth, USB and Wi-Fi modes and firmware updates stay on the radio. <a href="/">Status</a></p>
</main>
{{{frame_foot}}}<script>
const cv=document.getElementById('c'),cx=cv.getContext('2d'),img=cx.createImageData(320,170),px=img.data;
for(let i=3;i<px.length;i+=4)px[i]=255;
const st=document.getElementById('st'),ai=document.getElementById('ai');
let ws=null,dirty=false;
// R5: the radio sends its status every second; silence for 8 s means the
// connection is stuck (it can stay open while nothing gets through), so the
// page closes it and connects again instead of freezing
let lastMsg=Date.now();
setInterval(()=>{if(ws&&ws.readyState===1&&Date.now()-lastMsg>8000){st.textContent='reconnecting';st.className='';const old=ws;old.onclose=null;old.onmessage=null;try{old.close();}catch(e){}setTimeout(connect,500);}},2000);
function connect(){
 lastMsg=Date.now();
 ws=new WebSocket((location.protocol==='https:'?'wss://':'ws://')+location.host+'/ws');
 ws.binaryType='arraybuffer';
 ws.onopen=()=>{st.textContent='live';st.className='on';if(scrOpen)ws.send('!screen1');if(document.querySelector('section[data-tab="dec"].on')){ws.send('!dec1');ws.send('!dtext '+DT.n);}if(listening){ws.send('!audio1');ws.send('!mute'+document.getElementById('sil').value);}if(document.querySelector('section[data-tab="oa"].on')){if(EV)eaAsk();else oaAsk();}if(document.querySelector('section[data-tab="bcn"].on'))prAsk();};
 ws.onclose=()=>{st.textContent='offline';st.className='';setTimeout(connect,2000);};
 ws.onmessage=e=>{lastMsg=Date.now();
  if(typeof e.data==='string'){const j=JSON.parse(e.data);
   if(j.rc!==undefined){RCS.push(j.rc-Date.now());if(RCS.length>6)RCS.shift();RCO=Math.max(...RCS);drawBeacons();}
   else if(j.dec||j.dg||j.sp){if(j.dec)dDecodes(j.dec);if(j.dg)dText(j.dg);if(j.sp){if(j.tn)DGC={c:j.tn,h:0};dSpec(j.sp);}if(j.fx)dFax(j.fx);if(j.sv)dSstv(j.sv);}else if(j.dgt)dtMore(j.dgt);else if(j.oa)oaPart(j);else if(j.ea)eaPart(j);else if(j.prop){PR=j.prop;prDraw();}else if(j.p){panel(j);oaMark();if(j.dp===1&&typeof dLayout==='function')dLayout('FT8');}else if(j.bcn)beaconReport(j);else if(j.bv)bview(j.bv);else if(j.seekf)seekShow(j.seekf);else if(j.note)note(j.note);else if(j.scope)scope(j);else if(j.def){if(j.dl)dLists(j.dl);buildSets(j.def);}else if(j.v)vals(j);else if(j.mem)mems(j.mem);else status(j);return;}
  const b=new Uint8Array(e.data);
  if(b[0]===1){const y=b[1],n=b[2];let o=3,p=y*320*4;
   for(let i=0;i<n*320;i++,o+=2,p+=4){const v=(b[o]<<8)|b[o+1];
    px[p]=((v>>11)&31)*255/31;px[p+1]=((v>>5)&63)*255/63;px[p+2]=(v&31)*255/31;}
   dirty=true;}
  else if(b[0]===3){const y=b[1];let o=3,p=y*320*4;
   while(o+2<b.length){const c=b[o],v=(b[o+1]<<8)|b[o+2];o+=3;
    const r=((v>>11)&31)*255/31,g=((v>>5)&63)*255/63,bl=(v&31)*255/31;
    for(let i=0;i<c;i++,p+=4){px[p]=r;px[p+1]=g;px[p+2]=bl;}}
   dirty=true;}
  else if(b[0]===2)play(new Int16Array(e.data,2,(e.data.byteLength-2)>>1));
  else if(b[0]===4){const m=new Int16Array(b.length-2);for(let i=2;i<b.length;i++)m[i-2]=ulaw[b[i]];play(m);}
 };
}
function draw(){if(dirty){cx.putImageData(img,0,0);dirty=false;}requestAnimationFrame(draw);}
requestAnimationFrame(draw);
function send(c){if(ws&&ws.readyState===1)ws.send(c);}
// Buttons: one command per tap; hold buttons repeat
document.querySelectorAll('[data-cmd]').forEach(b=>b.addEventListener('click',()=>send(b.dataset.cmd)));
document.querySelectorAll('[data-hold]').forEach(b=>{let t=null,d=null;const c=b.dataset.hold;
 const stop=()=>{clearTimeout(d);clearInterval(t);t=d=null;};
 b.addEventListener('pointerdown',e=>{e.preventDefault();send(c);d=setTimeout(()=>{t=setInterval(()=>send(c),90);},400);});
 ['pointerup','pointerleave','pointercancel'].forEach(x=>b.addEventListener(x,stop));});
document.addEventListener('keydown',e=>{if(e.target.tagName==='INPUT')return;
 const k={ArrowLeft:'r',ArrowRight:'R',Enter:'e',' ':'E','+':'V','=':'V','-':'v'}[e.key];
 if(k){e.preventDefault();send(k);}});
document.querySelectorAll('[data-seek]').forEach(b=>b.addEventListener('click',()=>send('!seek'+b.dataset.seek)));
// Panel: drawn here from the radio's numbers
const $=id=>document.getElementById(id);const POP=new URLSearchParams(location.search).get('pop');let P=null;
// Modes as in Common.h: 0 FM, 1 LSB, 2 USB, 3 AM, 4 CW
function fmtF(f,m){if(m===0)return (f/1e6).toFixed(2)+'<small>MHz</small>';
 if(m===3)return Math.round(f/1000)+'<small>kHz</small>';return (f/1000).toFixed(2)+'<small>kHz</small>';}
function esc(t){return t.replace(/[&<>]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;'}[c]));}
// FM: stereo shown in the FM button (mono when the pilot is not received)
function stereo(){const b=$('stb');if(!b||!P)return;b.className=P.st?'st on':'st';b.textContent=P.st?'Stereo':'Mono';}
function panel(j){P=j;sgAdd(j);dpDraw();bvUi();clk(j);qthSync(j);stereo();$('pfq').innerHTML=fmtF(j.f,j.m);
 $('tags').innerHTML=(j.band!==j.mode?'<span>'+esc(j.band)+'</span>':'')+'<span class="m">'+esc(j.mode)+'</span><span>Step '+esc(j.step)+
  '</span><span>BW '+esc(j.bw)+'</span>'+(j.mem?'<span class="m" title="Tuned to a saved memory">Memory '+j.mem+'</span>':'')+
  '<span'+(j.chg?' class="m" title="On USB power"':' title="'+(j.bmin>0?'About '+Math.floor(j.bmin/60)+' h '+(j.bmin%60)+' min left':'')+'"')+'>'+(j.chg?'USB power':j.bat.toFixed(2)+' V &middot; '+j.batp+'%')+'</span>';
 if(j.lo!==undefined){const fm=j.m===0,u=fm?1e6:1e3,d=fm?1:0;$('f').placeholder=(fm?'MHz':'kHz')+' '+(j.lo/u).toFixed(d)+'\u2013'+(j.hi/u).toFixed(d);}
 // S-meter: S9 = 34 dBuV (50 ohm), 6 dB per S unit; FM in dBuV
 let lab;if(j.m===0)lab=j.rssi+' dB&micro;V';else{const s=(j.rssi-34)/6+9;
  lab=s<=9?'S'+Math.max(0,Math.round(s)):'S9+'+Math.round(j.rssi-34);}
 $('sv').innerHTML=lab;$('sb').style.width=Math.min(100,j.rssi/80*100)+'%';$('sn').textContent='SNR '+j.snr+' dB';
 $('ps').textContent=j.ps.trim();$('rt').textContent=j.rt.trim();drawScope();}
// Band scope
let S=null;const sc=$('sc'),sx=sc.getContext('2d');
$('scb').onclick=()=>{$('scb').textContent='Sweeping…';send('!scope');};
function scope(j){S=j;$('scb').textContent='Sweep';drawScope();
 if(j.seek){$('scl').textContent='Last Seek: signal strength at each kHz it checked ('+(j.f0/1e3).toFixed(0)+'\u2013'+((j.f0+j.st*(j.r.length-1))/1e3).toFixed(0)+
  ' kHz). It stops at the first bar above the yellow line. Click a bar to tune there.';return;}
 const u=j.fm?1e6:1e3,d=j.fm?2:(j.st%1000?1:0);
 $('scl').textContent=(j.f0/u).toFixed(d)+' – '+((j.f0+j.st*(j.r.length-1))/u).toFixed(d)+(j.fm?' MHz':' kHz')+
  ', step '+(j.st/1000)+' kHz. Click a peak to tune to it.';}
function drawScope(){if(!S||!S.r.length)return;const W=sc.width,H=sc.height,n=S.r.length,mx=Math.max(30,...S.r,S.thr||0);
 sx.clearRect(0,0,W,H);sx.strokeStyle='#1d4a5c';sx.lineWidth=1;
 for(let i=1;i<4;i++){sx.beginPath();sx.moveTo(0,H*i/4);sx.lineTo(W,H*i/4);sx.stroke();}
 const bw=W/n;
 for(let i=0;i<n;i++){const h=S.r[i]/mx*(H-14),q=Math.min(1,S.s[i]/20);
  sx.fillStyle='rgb('+Math.round(16+q*(6-16))+','+Math.round(138+q*(215-138))+','+Math.round(177+q*(160-177))+')';
  sx.fillRect(i*bw+1,H-h,bw-2,h);}
 if(hov>=0&&hov<n){sx.fillStyle='rgba(255,255,255,.15)';sx.fillRect(hov*bw,0,bw,H);
  const u=S.fm?1e6:1e3,d=S.fm?2:(S.st%1000?1:0),t=((S.f0+hov*S.st)/u).toFixed(d)+(S.fm?' MHz':' kHz');
  sx.font='bold 22px system-ui,sans-serif';const tw=sx.measureText(t).width+16;let x=hov*bw+bw/2-tw/2;
  x=Math.max(2,Math.min(W-tw-2,x));sx.fillStyle='rgba(6,23,30,.9)';sx.fillRect(x,4,tw,30);
  sx.fillStyle='#fff';sx.fillText(t,x+8,27);}
 if(S.thr){const ty=H-S.thr/mx*(H-14);sx.strokeStyle='#f5c542';sx.setLineDash([6,4]);sx.lineWidth=1.5;
  sx.beginPath();sx.moveTo(0,ty);sx.lineTo(W,ty);sx.stroke();sx.setLineDash([]);}
 if(P){const k=(P.f-S.f0)/S.st;if(k>=-0.5&&k<=n-0.5){const x=(k+0.5)*bw;sx.strokeStyle='#ff6b6b';sx.lineWidth=2;
  sx.beginPath();sx.moveTo(x,0);sx.lineTo(x,H);sx.stroke();}}}
sc.addEventListener('click',e=>{if(!S)return;const r=sc.getBoundingClientRect(),n=S.r.length;
 // Exactly the bar under the pointer (test 10 snapped to a stronger
 // neighbour, which picked the wrong bar)
 const b=Math.floor((e.clientX-r.left)/r.width*n);
 if(b>=0&&b<n)send('F'+(S.f0+b*S.st)+'\n');});
// Hover: highlight the bar and show its frequency
let hov=-1;
sc.addEventListener('mousemove',e=>{if(!S)return;const r=sc.getBoundingClientRect(),n=S.r.length;
 const b=Math.floor((e.clientX-r.left)/r.width*n);if(b!==hov){hov=b;drawScope();}});
sc.addEventListener('mouseleave',()=>{hov=-1;drawScope();});
// Settings: built from the radio's own list, values kept up to date
let DEF=[],V=null,scrOpen=false;const GROUPS=['Tuning','Audio','Receiver','Display','Power and time'];
const QUICK={4096:1,5376:1,5120:1,4864:1,4608:1,4352:1};
function opt(sel,list,cur){const k=list.join('|');if(sel.dataset.k!==k){sel.innerHTML=list.map((o,i)=>'<option value="'+i+'">'+esc(o)+'</option>').join('');sel.dataset.k=k;}
 if(document.activeElement!==sel)sel.value=cur;}
function agcList(m){const a=['AGC on','AGC off'];for(let i=2;i<=m;i++)a.push('Att '+(i-1));return a;}
function stepLbl(s){return /^\d+$/.test(s)?s+' Hz':s;}
function setv(c,v){send('!set '+c+' '+v);}
function buildSets(def){DEF=def;const box=$('sets');box.innerHTML='';
 const by={};def.forEach(d=>{if(QUICK[d.c])return;(by[d.g]=by[d.g]||[]).push(d);});
 GROUPS.concat(Object.keys(by).filter(g=>!GROUPS.includes(g))).forEach(g=>{if(!by[g])return;
  const det=document.createElement('details');det.className='card';det.innerHTML='<summary>'+esc(g)+'</summary><div class="set"></div>';
  const grid=det.querySelector('.set');
  by[g].forEach(d=>{const it=document.createElement('div');it.className='it';it.id='it'+d.c;
   if(d.t==='b'){it.innerHTML='<label class="tg"><input type="checkbox" id="s'+d.c+'"> '+esc(d.n)+'</label>';
    it.querySelector('input').onchange=e=>setv(d.c,e.target.checked?1:0);}
   else if(d.t==='n'){it.innerHTML=esc(d.n)+'<div class="rv"><input type="range" id="s'+d.c+'" min="'+d.min+'" max="'+d.max+'" step="'+d.s+'"><b id="s'+d.c+'v"></b></div>';
    const r=it.querySelector('input'),out=it.querySelector('b');let t=0;
    r.oninput=()=>{out.textContent=fmtN(d,+r.value);clearTimeout(t);t=setTimeout(()=>setv(d.c,r.value),120);};}
   else{it.innerHTML=esc(d.n)+'<select id="s'+d.c+'"></select>';const sel=it.querySelector('select');
    if(d.o)opt(sel,d.o,0);sel.onchange=()=>setv(d.c,sel.value);}
   if(d.h){const h=document.createElement('small');h.className='ih';h.textContent=d.h;it.appendChild(h);}
   grid.appendChild(it);});
  box.appendChild(det);});
 // Quick controls
 const b=def.find(d=>d.c===4096);if(b){$('bands').innerHTML=b.o.map((o,i)=>'<button data-b="'+i+'">'+esc(o)+'</button>').join('');
  $('bands').querySelectorAll('button').forEach(x=>x.onclick=()=>setv(4096,x.dataset.b));opt($('q4096'),b.o,0);}
 if(V)vals(V);}
function fmtN(d,v){if(d.c===8704&&v>0)return '+'+v+' Hz';if((d.c===10752||d.c===13824)&&!v)return 'Off';if(d.c===7168&&!v)return 'Off';return v+(d.u?' '+d.u:'');}
['q4096','q5120','q4864','q4608'].forEach(id=>{$(id).onchange=e=>setv(+id.slice(1),e.target.value);});
{let t=0;const r=$('q4352');r.oninput=()=>{$('q4352v').textContent=r.value;clearTimeout(t);t=setTimeout(()=>setv(4352,r.value),100);};}
function vals(j){const wasFol=V&&V.v&&V.v[15360]>=2;V=j;const v=j.v,x=j.x||[];if(v[15360]>=2)bOk=true;if(wasFol&&!(v[15360]>=2))note('Beacon follow off');if($('daud')&&v[19712]!==undefined&&document.activeElement!==$('daud'))$('daud').value=v[19712];
 // Quick
 opt($('q4096'),$('q4096').dataset.k?$('q4096').dataset.k.split('|'):[],v[4096]);
 $('bands').querySelectorAll('button').forEach(b=>b.classList.toggle('on',+b.dataset.b===v[4096]));
 const ml=j.d[5376]||[];$('modes').innerHTML=ml.map((m,i)=>'<button data-m="'+i+'"'+(i===v[5376]?' class="on"':'')+'>'+esc(m)+(m==='FM'?'<span id="stb"></span>':'')+'</button>').join('');stereo();
 $('modes').querySelectorAll('button').forEach(b=>b.onclick=()=>setv(5376,b.dataset.m));
 opt($('q5120'),(j.d[5120]||[]).map(stepLbl),v[5120]);opt($('q4864'),j.d[4864]||[],v[4864]);opt($('q4608'),agcList(j.amax),v[4608]);
 const r=$('q4352');if(document.activeElement!==r){r.value=v[4352];$('q4352v').textContent=v[4352];}
 // Settings
 DEF.forEach(d=>{if(QUICK[d.c])return;const el=$('s'+d.c);if(!el)return;const it=$('it'+d.c);
  const off=x.includes(d.c);it.classList.toggle('off',off);el.disabled=off;
  if(document.activeElement===el)return;
  if(d.t==='b')el.checked=!!v[d.c];
  else if(d.t==='n'){el.value=v[d.c];$('s'+d.c+'v').textContent=fmtN(d,v[d.c]);}
  else if(d.o)opt(el,d.o,v[d.c]);});}
function mems(list){$('mems').innerHTML=list.length?list.map(m=>'<div class="mem"><button class="t" data-i="'+m.i+'"><b>'+(m.i+1)+'</b> &nbsp;'+
  fmtF(m.f,['FM','LSB','USB','AM','CW'].indexOf(m.m)).replace(/<\/?small>/g,' ')+' '+esc(m.m)+(m.n?' &middot; '+esc(m.n):'')+'</button><button class="x" data-i="'+m.i+'" title="Delete">&times;</button></div>').join(''):
  '<p class="hint" style="margin:0">No memories yet.</p>';
 $('mems').querySelectorAll('.t').forEach(b=>b.onclick=()=>send('!mem t '+b.dataset.i));
 $('mems').querySelectorAll('.x').forEach(b=>b.onclick=()=>{if(confirm('Delete memory '+(+b.dataset.i+1)+'?'))send('!mem d '+b.dataset.i);});}
$('msave').onclick=()=>send('!mem s');
$('scr').addEventListener('toggle',e=>{scrOpen=$('scr').open;send(scrOpen?'!screen1':'!screen0');});
// Tabs (remembered in this browser)
function showTab(t){document.querySelectorAll('#tabs button').forEach(b=>b.classList.toggle('on',b.dataset.t===t));
 document.querySelectorAll('section[data-tab]').forEach(x=>x.classList.toggle('on',x.dataset.tab===t));
 if(!POP)try{localStorage.setItem('rtab',t);}catch(e){}if(t==='bcn')drawBeacons();if(t==='oa'){if(EV)eaAsk();else oaAsk();}if(t==='bcn'){prAsk();prDraw();}try{if(ws&&ws.readyState===1)ws.send(t==='dec'?'!dec1':'!dec0');if(t==='dec'){dtAsk();nvDraw();}}catch(e){}}
document.querySelectorAll('#tabs button').forEach(b=>b.onclick=()=>showTab(b.dataset.t));
try{const t=localStorage.getItem('rtab');if(t&&!POP&&document.querySelector('section[data-tab="'+t+'"]'))showTab(t);}catch(e){}
if(POP&&document.querySelector('section[data-tab="'+POP+'"]')){document.body.classList.add('pop');showTab(POP);[...document.querySelector('main').children].forEach(el=>{if(!el.matches('section[data-tab="'+POP+'"]'))el.style.display='none';});const b=document.querySelector('.rk-brand');if(b)b.style.display='none';document.title=({dec:'Decodes',oa:'EiBi',bcn:'Beacons and propagation'})[POP]+' \u00b7 RESONIK';}
// Beacons: schedule from the clock, as on the radio
const BC=[['4U1UN','New York',40.75,-73.97],['VE8AT','Eureka, Canada',79.99,-85.9],['W6WX','California',37.16,-121.9],['KH6RS','Hawaii',20.75,-156.4],
 ['ZL6B','New Zealand',-41.06,175.6],['VK6RBP','Australia',-32.1,116.0],['JA2IGY','Japan',34.46,136.78],['RR9O','Siberia',54.98,82.9],['VR2B','Hong Kong',22.27,114.15],
 ['4S7B','Sri Lanka',6.9,79.87],['ZS6DN','South Africa',-25.9,28.3],['5Z4B','Kenya',-1.25,36.67],['4X6TU','Israel',32.06,34.77],['OH2B','Finland',60.32,24.83],
 ['CS3B','Madeira',32.83,-16.9],['LU4AA','Argentina',-34.6,-58.4],['OA4B','Peru',-12.07,-77.0],['YV5B','Venezuela',10.4,-66.9]];
const BF=[14100,18110,21150,24930,28200],BCOL=['#4dabf7','#06D7A0','#f5c542','#ff8c42','#ff6b6b'];
// Follow a beacon: the radio's answer is shown beside the buttons (and as a note)
let bOk=false,bMsg='',bMsgT=0,bWait=0;function bSay(t){bMsg=t;bMsgT=Date.now();drawBeacons();}
function bStart(i){bOk=false;bMsg='';bWait=Date.now();setv(15360,i+2);drawBeacons();
 setTimeout(()=>{if(!bOk&&!bMsg)bSay(ws&&ws.readyState===1?'No answer from the radio: press Start again':'Not connected to the radio: wait for "live" at the top, then Start');else drawBeacons();},2500);}
let bSel=0;const heard=[{},{},{},{},{}];   // band -> beacon -> {q,r,t}
function bOn(b,utc){return((Math.floor((utc%180)/10)-b+18)%18);}
(function(){let g='';for(let x=0;x<=720;x+=60)g+='<line x1="'+x+'" y1="0" x2="'+x+'" y2="300"/>';for(let y=0;y<=300;y+=60)g+='<line x1="0" y1="'+y+'" x2="720" y2="'+y+'"/>';$('mgrid').innerHTML=g;
 $('mstn').innerHTML=BC.map((c,i)=>{const x=(c[3]+180)*2,y=(90-c[2])*2,ly=y<20?y+16:y-8;
  return '<g class="stn" data-i="'+i+'"><title></title><circle class="pulse" cx="'+x+'" cy="'+y+'" r="7" style="display:none"/><circle cx="'+x+'" cy="'+y+'" r="13" fill="transparent"/><circle class="dot" cx="'+x+'" cy="'+y+'" r="5"/><text class="lbl" x="'+(x+7)+'" y="'+ly+'">'+c[0]+'</text></g>';}).join('');
 $('mstn').querySelectorAll('.stn').forEach(g=>g.onclick=()=>{const i=+g.dataset.i;if(confirm('Follow '+BC[i][0]+' ('+BC[i][1]+') across the bands?\nThe radio changes band by itself until you press Stop (back to where it is now), tune away or choose another band.'))bStart(i);});
 $('bsel').innerHTML=BC.map((c,i)=>'<option value="'+i+'">'+c[0]+' \u00b7 '+c[1]+'</option>').join('');$('bgo').onclick=()=>bStart(+$('bsel').value);$('bstop').onclick=()=>setv(15360,-1);
 $('bnds').innerHTML=BF.map((f,b)=>'<button data-b="'+b+'" style="color:'+BCOL[b]+'"><b></b><span></span></button>').join('');
 $('bnds').querySelectorAll('button').forEach(x=>x.onclick=()=>{bSel=+x.dataset.b;send('F'+BF[bSel]*1000+'\n');setTimeout(()=>{const m=V&&V.d&&V.d[5376];if(m&&m.indexOf('CW')>=0)setv(5376,m.indexOf('CW'));},600);drawBeacons();});})();
// The radio's clock: UTC and, when its time zone is not UTC, local time
let qthR=null;function qthSync(j){if(j.qth===undefined||j.qth===qthR)return;qthR=j.qth;const e=$('dqth');if(e&&!j.qth&&/^[A-Ra-r]{2}[0-9]{2}([A-Xa-x]{2})?$/.test(e.value)){send('!qth '+e.value);return;}if(e&&document.activeElement!==e&&e.value.toUpperCase()!==j.qth.toUpperCase()){e.value=j.qth;try{localStorage.setItem('dqth',j.qth);}catch(x){}if(typeof dDraw==='function')dDraw();if(typeof nvDraw==='function')nvDraw();}}
// R6: On air now, from the radio's EiBi schedule
const OAB=[['LW',148,283],['MW',520,1710],['120m',2300,2495],['90m',3200,3400],['75m',3900,4000],['60m',4750,5060],['49m',5900,6200],['41m',7200,7450],['31m',9400,9900],['25m',11600,12100],['22m',13570,13870],['19m',15100,15800],['16m',17480,17900],['15m',18900,19020],['13m',21450,21850],['11m',25670,26100]];
const ITU={AFG:'AF',ALB:'AL',ALG:'DZ',AND:'AD',AGL:'AO',ARG:'AR',ARM:'AM',ARS:'SA',AUS:'AU',AUT:'AT',AZE:'AZ',B:'BR',BEL:'BE',BLR:'BY',BGD:'BD',BHR:'BH',BIH:'BA',BOL:'BO',BOT:'BW',BUL:'BG',BTN:'BT',BFA:'BF',CAN:'CA',CHL:'CL',CHN:'CN',CLM:'CO',CME:'CM',CTI:'CI',CUB:'CU',CVA:'VA',CYP:'CY',CZE:'CZ',D:'DE',DNK:'DK',DJI:'DJ',E:'ES',EGY:'EG',EQA:'EC',ERI:'ER',EST:'EE',ETH:'ET',F:'FR',FIN:'FI',G:'GB',GAB:'GA',GEO:'GE',GHA:'GH',GRC:'GR',GUF:'GF',GUM:'GU',GUY:'GY',HKG:'HK',HNG:'HU',HOL:'NL',HRV:'HR',I:'IT',IND:'IN',INS:'ID',IRL:'IE',IRN:'IR',IRQ:'IQ',ISL:'IS',ISR:'IL',J:'JP',JOR:'JO',KAZ:'KZ',KEN:'KE',KGZ:'KG',KOR:'KR',KRE:'KP',KWT:'KW',LAO:'LA',LBN:'LB',LBR:'LR',LBY:'LY',LTU:'LT',LUX:'LU',LVA:'LV',MAU:'MU',MDA:'MD',MDG:'MG',MEX:'MX',MLA:'MY',MLI:'ML',MLT:'MT',MNG:'MN',MRC:'MA',MOZ:'MZ',MTN:'MR',MRA:'MP',NOR:'NO',NPL:'NP',NZL:'NZ',NIG:'NG',NMB:'NA',OMA:'OM',PAK:'PK',PHL:'PH',PNG:'PG',POL:'PL',POR:'PT',PRU:'PE',PRG:'PY',QAT:'QA',ROU:'RO',RRW:'RW',RUS:'RU',S:'SE',SDN:'SD',SNG:'SG',SEN:'SN',SRB:'RS',SRL:'SL',SOM:'SO',STP:'ST',SUI:'CH',SVK:'SK',SVN:'SI',SWZ:'SZ',SYR:'SY',TCD:'TD',THA:'TH',TJK:'TJ',TKM:'TM',TUN:'TN',TUR:'TR',TWN:'TW',TZA:'TZ',UAE:'AE',UGA:'UG',UKR:'UA',URG:'UY',USA:'US',UZB:'UZ',VEN:'VE',VTN:'VN',YEM:'YE',ZMB:'ZM',ZWE:'ZW',ASC:'SH',ALS:'US',HWA:'US',REU:'RE',SEY:'SC',MDR:'PT',CNR:'ES',AZR:'PT',GUI:'GN',SSD:'SS',TGO:'TG',BEN:'BJ',NCL:'NC',ATN:'BQ',CHR:'CX',PTR:'PR',AFS:'ZA',AIA:'AI',ATG:'AG',BAH:'BS',BDI:'BI',BER:'BM',BLZ:'BZ',BRB:'BB',BRM:'MM',BRU:'BN',CAF:'CF',CBG:'KH',CLN:'LK',COD:'CD',COG:'CG',CPV:'CV',CTR:'CR',CYM:'KY',DMA:'DM',DOM:'DO',FJI:'FJ',FLK:'FK',FRO:'FO',GIB:'GI',GMB:'GM',GNB:'GW',GNE:'GQ',GRD:'GD',GRL:'GL',GTM:'GT',HND:'HN',HTI:'HT',IOB:'IO',JMC:'JM',KIR:'KI',KNA:'KN',LCA:'LC',LIE:'LI',LSO:'LS',MAC:'MO',MCO:'MC',MKD:'MK',MLD:'MV',MNE:'ME',MWI:'MW',MYT:'YT',NCG:'NI',NGR:'NE',NRU:'NR',OCE:'PF',PAQ:'CL',PLW:'PW',PNR:'PA',PSE:'PS',SLM:'SB',SLV:'SV',SMA:'AS',SMO:'WS',SMR:'SM',SPM:'PM',SUR:'SR',TCA:'TC',TON:'TO',TRD:'TT',TUV:'TV',VCT:'VC',VRG:'VG',VIR:'VI',VUT:'VU',WAL:'WF',ABW:'AW',KAL:'RU',CKH:'CK',MSR:'MS',NFK:'NF',NIU:'NU',PTC:'PN',SHN:'SH',TKL:'TK',EUR:'FR',BES:'BQ',CUW:'CW',SXM:'SX',MYA:'MM'};
const ITUGEO={AFG:[34.5,69.2],ALB:[41.3,19.8],ALG:[36.8,3.1],AND:[42.5,1.5],AGL:[-8.8,13.2],ARG:[-34.6,-58.4],ARM:[40.2,44.5],ARS:[24.7,46.7],AUS:[-25,134],AUT:[48.2,16.4],AZE:[40.4,49.9],B:[-15.8,-47.9],BEL:[50.8,4.4],BLR:[53.9,27.6],BGD:[23.8,90.4],BHR:[26.2,50.6],BIH:[43.9,18.4],BOL:[-16.5,-68.1],BOT:[-24.7,25.9],BUL:[42.7,23.3],BTN:[27.5,89.6],BFA:[12.4,-1.5],CAN:[45.4,-75.7],CHL:[-33.5,-70.7],CHN:[39.9,116.4],CLM:[4.7,-74.1],CME:[3.9,11.5],CTI:[5.3,-4],CUB:[23.1,-82.4],CVA:[41.9,12.5],CYP:[35.2,33.4],CZE:[50.1,14.4],D:[51,10],DNK:[55.7,12.6],DJI:[11.6,43.1],E:[40.4,-3.7],EGY:[30,31.2],EQA:[-0.2,-78.5],ERI:[15.3,38.9],EST:[59.4,24.7],ETH:[9,38.7],F:[47,2],FIN:[60.2,24.9],G:[52,-1],GAB:[0.4,9.5],GEO:[41.7,44.8],GHA:[5.6,-0.2],GRC:[38,23.7],GUF:[5,-52.3],GUM:[13.4,144.8],GUY:[6.8,-58.2],HKG:[22.3,114.2],HNG:[47.5,19],HOL:[52.4,4.9],HRV:[45.8,16],I:[42,12.5],IND:[28.6,77.2],INS:[-6.2,106.8],IRL:[53.3,-6.3],IRN:[35.7,51.4],IRQ:[33.3,44.4],ISL:[64.1,-21.9],ISR:[31.8,35.2],J:[35.7,139.7],JOR:[32,35.9],KAZ:[51.2,71.4],KEN:[-1.3,36.8],KGZ:[42.9,74.6],KOR:[37.6,127],KRE:[39,125.8],KWT:[29.4,48],LAO:[18,102.6],LBN:[33.9,35.5],LBR:[6.3,-10.8],LBY:[32.9,13.2],LTU:[54.7,25.3],LUX:[49.6,6.1],LVA:[56.9,24.1],MAU:[-20.2,57.5],MDA:[47,28.9],MDG:[-18.9,47.5],MEX:[19.4,-99.1],MLA:[3.1,101.7],MLI:[12.6,-8],MLT:[35.9,14.5],MNG:[47.9,106.9],MRC:[34,-6.8],MOZ:[-25.9,32.6],MTN:[18.1,-15.9],MRA:[15.2,145.7],NOR:[59.9,10.8],NPL:[27.7,85.3],NZL:[-41.3,174.8],NIG:[9.1,7.5],NMB:[-22.6,17.1],OMA:[23.6,58.4],PAK:[33.7,73.1],PHL:[14.6,121],PNG:[-9.4,147.2],POL:[52.2,21],POR:[38.7,-9.1],PRU:[-12,-77],PRG:[-25.3,-57.6],QAT:[25.3,51.5],ROU:[44.4,26.1],RRW:[-1.9,30.1],RUS:[55.8,37.6],S:[59.3,18.1],SDN:[15.6,32.5],SNG:[1.35,103.8],SEN:[14.7,-17.5],SRB:[44.8,20.5],SRL:[8.5,-13.2],SOM:[2,45.3],STP:[0.3,6.7],SUI:[46.9,7.4],SVK:[48.1,17.1],SVN:[46,14.5],SWZ:[-26.3,31.1],SYR:[33.5,36.3],TCD:[12.1,15],THA:[13.8,100.5],TJK:[38.6,68.8],TKM:[37.9,58.4],TUN:[36.8,10.2],TUR:[39.9,32.9],TWN:[25,121.5],TZA:[-6.8,39.3],UAE:[24.5,54.4],UGA:[0.3,32.6],UKR:[50.5,30.5],URG:[-34.9,-56.2],USA:[39,-98],UZB:[41.3,69.3],VEN:[10.5,-66.9],VTN:[21,105.8],YEM:[15.4,44.2],ZMB:[-15.4,28.3],ZWE:[-17.8,31],ASC:[-7.9,-14.4],ALS:[61.2,-149.9],HWA:[21.3,-157.9],REU:[-21.1,55.5],SEY:[-4.6,55.5],MDR:[32.7,-16.9],CNR:[28.1,-15.4],AZR:[37.7,-25.7],GUI:[9.5,-13.7],SSD:[4.9,31.6],TGO:[6.1,1.2],BEN:[6.4,2.4],NCL:[-22.3,166.5],ATN:[12.2,-69],PTR:[18.4,-66.1]};
function oaGeo(x){const q=grid2ll(($('dqth').value||'').toUpperCase()),p=ITUGEO[x[3]];if(!q||!p)return null;const r=Math.PI/180,dl=(p[1]-q[1])*r;
 const b=Math.atan2(Math.sin(dl)*Math.cos(p[0]*r),Math.cos(q[0]*r)*Math.sin(p[0]*r)-Math.sin(q[0]*r)*Math.cos(p[0]*r)*Math.cos(dl))/r;return{km:Math.round(gcKm(q,p)),deg:Math.round((b+360)%360)};}
let OA=[],oaT=0,oaOk=1;
// R6: propagation card, grey line and best bands
let PR=null,prT=0;
function sunPos(t){const d=t/864e5-10957.5,g=(357.529+.98560028*d)*Math.PI/180,q=280.459+.98564736*d,L=(q+1.915*Math.sin(g)+.02*Math.sin(2*g))*Math.PI/180,e=(23.439-3.6e-7*d)*Math.PI/180;
 const dec=Math.asin(Math.sin(e)*Math.sin(L)),ra=Math.atan2(Math.cos(e)*Math.sin(L),Math.cos(L)),gmst=(18.697374558+24.06570982441908*d)%24;
 let lon=(ra*180/Math.PI-gmst*15)%360;if(lon<-180)lon+=360;if(lon>180)lon-=360;return{dec:dec*180/Math.PI,lon};}
function sunElev(lat,lon,s){const r=Math.PI/180,H=(lon-s.lon)*r;return Math.asin(Math.sin(lat*r)*Math.sin(s.dec*r)+Math.cos(lat*r)*Math.cos(s.dec*r)*Math.cos(H))/r;}
function nightPath(){const s=sunPos(Date.now()),r=Math.PI/180,pts=[];let dec=s.dec;if(Math.abs(dec)<.1)dec=.1;
 for(let x=0;x<=720;x+=4){const lon=x/2-180,lat=Math.atan(-Math.cos((lon-s.lon)*r)/Math.tan(dec*r))/r;pts.push(x+' '+((90-lat)*2).toFixed(1));}
 const edge=dec>0?300:0;return'M0 '+edge+' L'+pts.join(' L')+' L720 '+edge+' Z';}
function sunTimes(lat,lon){const day=new Date();day.setUTCHours(0,0,0,0);let rise=null,set=null,prev=null;
 for(let m=0;m<=1440;m+=4){const e=sunElev(lat,lon,sunPos(day.getTime()+m*6e4))+.833;if(prev!==null){if(prev<0&&e>=0)rise=m;if(prev>=0&&e<0)set=m;}prev=e;}
 const f=m=>m===null?'-':String(Math.floor(m/60)).padStart(2,'0')+':'+String(m%60).padStart(2,'0');return[f(rise),f(set)];}
const PREG=[['Europe',50,10],['Middle East',25,45],['Africa',0,20],['South Asia',22,78],['East Asia',35,115],['Oceania',-25,135],['North America',40,-95],['South America',-15,-55]];
function gcMid(a,b){const r=Math.PI/180,la1=a[0]*r,lo1=a[1]*r,la2=b[0]*r,dl=(b[1]-a[1])*r,bx=Math.cos(la2)*Math.cos(dl),by=Math.cos(la2)*Math.sin(dl);
 return[Math.atan2(Math.sin(la1)+Math.sin(la2),Math.sqrt((Math.cos(la1)+bx)**2+by*by))/r,(lo1+Math.atan2(by,Math.cos(la1)+bx))/r];}
function gcKm(a,b){const r=Math.PI/180,x=Math.sin((b[0]-a[0])*r/2)**2+Math.cos(a[0]*r)*Math.cos(b[0]*r)*Math.sin((b[1]-a[1])*r/2)**2;return 12742*Math.asin(Math.sqrt(x));}
const PRANK={Good:3,Fair:2,Poor:1};
function prDraw(){const m=$('mnight');if(m)m.setAttribute('d',nightPath());if(!PR)return;
 $('pst').textContent=PR.ok?(PR.age<1?'just now':PR.age+' min ago'):'no data yet';
 const kc=v=>v>=6?'#ff6b6b':v>=5?'#ff8c42':v>=4?'#f5c542':'#06D7A0',cc=c=>c==='Good'?'#06D7A0':c==='Fair'?'#f5c542':c==='Poor'?'#ff6b6b':'var(--muted)';
 $('pfig').innerHTML=PR.ok?'SFI <b>'+PR.sfi+'</b> · SSN <b>'+PR.ssn+'</b> · A <b>'+PR.a+'</b> · K <b style="color:'+kc(PR.k)+'">'+PR.k+'</b> · X-ray '+esc(PR.xray)+(PR.noise?' · Noise '+esc(PR.noise):''):'The radio has no propagation data yet (needs Wi-Fi on Connect).';
 const q=grid2ll(($('dqth').value||'').toUpperCase());
 if(q){const t=sunTimes(q[0],q[1]);$('psun').textContent='At '+$('dqth').value.toUpperCase()+': sunrise '+t[0]+' UTC, sunset '+t[1]+' UTC';}else $('psun').textContent='Set your locator (Decodes tab, or Menu → Ham & SWL → Locator) for sunrise, sunset and best bands.';
 $('pbt').innerHTML=PR.ok?'<tr><th style="text-align:left;color:var(--muted)">Band</th><th style="text-align:left;color:var(--muted)">Day</th><th style="text-align:left;color:var(--muted)">Night</th></tr>'+PR.bands.map(b=>'<tr><td>'+b[0]+'</td><td style="color:'+cc(b[1])+'">● '+b[1]+'</td><td style="color:'+cc(b[2])+'">● '+b[2]+'</td></tr>').join(''):'';
 if(q&&PR.ok){const s=sunPos(Date.now());$('pbest').innerHTML=PREG.map(g=>{const to=[g[1],g[2]],km=gcKm(q,to),mid=gcMid(q,to),day=sunElev(mid[0],mid[1],s)>-6;
   let best=null;PR.bands.forEach((b,i)=>{const c=b[day?1:2],v=(PRANK[c]||0)*10+(day?i:3-i);if(km<1500)return;if(!best||v>best.v)best={v,b:b[0],c};});
   if(km<1500){const b=PR.bands[0];best={b:b[0],c:b[day?1:2]};}
   return'<tr><td>'+g[0]+'</td><td style="color:var(--muted)">'+Math.round(km).toLocaleString()+' km · '+(day?'day':'night')+' path</td><td style="color:'+cc(best.c)+'">'+best.b+' '+best.c+'</td></tr>';}).join('');}
 else $('pbest').innerHTML='';
 const g=$('pkp');if(PR.kp){const v=PR.kp.v,w=360/24;let h='';for(let i=0;i<v.length&&i<24;i++){const k=v[i]/10,bh=k/9*60;h+='<rect x="'+(i*w+1).toFixed(1)+'" y="'+(64-bh).toFixed(1)+'" width="'+(w-2).toFixed(1)+'" height="'+bh.toFixed(1)+'" fill="'+kc(k)+'"><title>Kp '+k.toFixed(1)+'</title></rect>';}
  const d0=new Date(PR.kp.d0+'T00:00:00Z'),h0=PR.kp.h0;for(let dd=0;dd<4;dd++){let slot=dd*8-h0/3;if(slot>=24)continue;if(slot<0){if(slot+8<3)continue;slot=0;}const x=slot*w;if(slot>0)h+='<line x1="'+x+'" y1="4" x2="'+x+'" y2="64" stroke="#5b6b72" stroke-dasharray="2 2"/>';
   const n=new Date(d0.getTime()+dd*864e5);h+='<text x="'+(x+3)+'" y="76" font-size="10" fill="#9fb3bb">'+n.toUTCString().substr(0,3)+'</text>';}
  h+='<line x1="0" y1="'+(64-5/9*60)+'" x2="360" y2="'+(64-5/9*60)+'" stroke="#ff8c42" stroke-dasharray="3 3" stroke-opacity=".6"/><text x="356" y="'+(60-5/9*60)+'" font-size="9" fill="#ff8c42" text-anchor="end">storm Kp 5</text>';g.innerHTML=h;}else g.innerHTML='';}
function prAsk(){if(ws&&ws.readyState===1){ws.send('!prop');prT=Date.now();}}
setInterval(()=>{if(document.querySelector('section[data-tab="bcn"].on')){if(Date.now()-prT>300000)prAsk();prDraw();}},10000);
function oaAsk(){if(ws&&ws.readyState===1){ws.send('!onair');if(!PR)ws.send('!prop');oaT=Date.now();$('oast').textContent='Loading...';}}
// R8: refresh as the EiBi Refresh setting says (shared with the radio): 0 when opened (and the refresh button),
// 1 at :00 :15 :30 :45, 2 at the next start or end of a broadcast (the radio says when), 3 every minute
let ES={tzm:0,etm:0,erf:0,erg:0,ern:'',nxt:0},oaQ=-1,EV=0;
function oaDue(){if(EV!==0)return false;const n=Date.now();if(ES.erf===3)return n-oaT>60000;if(ES.erf===1){const q=Math.floor(n/9e5);return oaQ>=0&&q!==oaQ;}if(ES.erf===2)return ES.nxt>0&&n-oaT>=ES.nxt*6e4-(new Date(oaT).getUTCSeconds()*1000)+1500;return false;}
setInterval(()=>{if(document.querySelector('section[data-tab="oa"].on')&&oaDue())oaAsk();},5000);
function oaBand(k){const b=OAB.find(x=>k>=x[1]&&k<=x[2]);return b?b[0]:'Other';}
// R6: the list comes in parts of 400; it is shown when the last one is in
let OAP=[];function oaPart(j){if(!j.oap)OAP=[];OAP=OAP.concat(j.oa);if(j.oaend===0){$('oast').textContent='Loading... '+OAP.length;return;}j.oa=OAP;OAP=[];oaGot(j);}
function oaGot(j){OA=j.oa;oaOk=j.oaok;oaQ=Math.floor(Date.now()/9e5);esGot(j);const fill=(id,vals,all)=>{const e=$(id),v=e.value;e.innerHTML='<option value="">'+all+'</option>'+vals.map(x=>'<option value="'+esc(x[0])+'">'+esc(x[1])+'</option>').join('');e.value=vals.some(x=>x[0]===v)?v:'';};
 const bands=[...new Set(OA.map(x=>oaBand(x[0])))];fill('oab',OAB.map(x=>x[0]).concat(['Other']).filter(b=>bands.includes(b)).map(b=>[b,b]),'All bands');
 langOpts('oal',OA);
 ctyOpts('oac',OA);oaDraw();}
// R6: the country's name from its ITU code (the browser knows the names), for the list and the search
const OASPEC={CLA:'Clandestine (unofficial)',XUU:'Unidentified country'};
let OADN=null;function oaName(c){if(!c)return'';if(OASPEC[c])return OASPEC[c];const i=ITU[c];if(!i)return c;try{if(!OADN)OADN=new Intl.DisplayNames(['en'],{type:'region'});return OADN.of(i.toUpperCase())||c;}catch(e){return c;}}
// R6: EiBi language codes in words (the common ones; any other code is shown as it is)
const OALANG={"AB":"Abkhaz","AC":"Aceh","ACH":"Achang","ADI":"Adi","AJ":"Adja","AD":"Adygea","AFA":"Afar","AF":"Afrikaans","AK":"Akha","AKL":"Aklanon","AL":"Albanian","ALG":"Algerian (Arabic)","AH":"Amharic","AM":"Amoy","Ang":"Angelus programme of Vaticane Radio","A":"Arabic","AR":"Armenian","ARO":"Aromanian","ASS":"Assamese","ASY":"Assyrian","ATS":"Atsi","AV":"Avar","AW":"Awadhi","AY":"Aymara","AZ":"Azeri","BAD":"Badaga","BGL":"Bagheli","BAG":"Bagri","BHN":"Bahnar","BAI":"Bai","BAJ":"Bajau","BAL":"Balinese","BLK":"Balkan Romani","BK":"Balkarian","BLT":"Balti","BC":"Baluchi","BM":"Bambara","BNG":"Bangala","BNI":"Baniua","BAN":"Banjar","BNJ":"Banjari","BNT":"Bantawa","BAO":"Baoulé","BAR":"Bari","BRB":"Bariba","BAS":"Bashkir","BTK":"Batak-Toba","BAY":"Bayash","BED":"bedawiyet","BEM":"Bemba","BE":"Bengali","BET":"Bete","BHT":"Bhatri","BH":"Bhili","BJ":"Bhojpuri","BID":"Bidayuh languages","BI":"Bilen","BIS":"Bisaya","BSL":"Bislama","BT":"Black Tai","BON":"Bondo","BNA":"Borana Oromo","BOR":"Boro","BOS":"Bosnian (derived from Serbocroat)","BRA":"Brahui","BB":"Braj Bhasa","BRU":"Bru","BUG":"Bugis","BUK":"Bukharian","BU":"Bulgarian","BUN":"Bundeli","BR":"Burmese","BUR":"Buryat","BY":"Belarusian","CA":"Cantonese","CT":"Catalan","CEB":"Cebuano","CHA":"Cha'palaa","CKM":"Chakma","CC":"Chaochow (dialect of Min-Nan)","CVC":"Chavacano","CHE":"Chechen","CW":"Chewa","CHG":"Chhattisgarhi","CH":"Chin (not further specified)","C-A":"Chin-Asho","C-D":"Chin-Daai","C-F":"Chin-Falam","C-H":"Chin-Haka","C-K":"Chin-Khumi","C-M":"Chin-Mro","C-O":"Chin-Thado","C-T":"Chin-Tidim","C-Z":"Chin-Zomin","C":"Chinese","CHI":"Chitrali","CKW":"Chokwe","CD":"Chowdary","CHR":"Chrau","CRU":"Chru","CV":"Chuvash","CHU":"Chuwabu","COF":"Cofan","COK":"Cook Islands Maori","CR":"Creole (Haitian)","HR":"Croatian","CZ":"Czech","DA":"Danish","DAO":"Dao","DAR":"Dargwa","DR":"Dari","DEC":"Deccan","DEG":"Degar","DEN":"Dendi","DEO":"Deori","DES":"Desiya","DH":"Dhivehi","DD":"Dhodiya","YUN":"Dialects","DIM":"Dimasa","DI":"Dinka","DIT":"Ditamari","DO":"Dogri-Kangri","DUN":"Dungan","DU":"Dusun","NL":"Dutch","DY":"Dyula","DZ":"Dzongkha","EC":"Eastern Cham","EGY":"Egyptian Arabic","E":"English","EO":"Esperanto","ES":"Estonian","EWE":"Ewe","FA":"Faroese","FS":"Persian (Farsi)","FJ":"Fijian","FP":"Filipino (based on Tagalog)","FI":"Finnish","FT":"Fiote","FON":"Fon","F":"French","FU":"Fulani","FUR":"Fur","FUJ":"FutaJalon","GAG":"Gagauz","GL":"Galician","GM":"Gamit","GA":"Garhwali","GAR":"Garo","GZ":"Ge'ez","GE":"Georgian","D":"German","GI":"Gilaki","GON":"Gondi","GO":"Gorontalo","GR":"Greek","GD":"Greenlandic Inuktikut","GUA":"Guaraní","GU":"Gujarati","GJ":"Gujari","GUN":"Gungbe","GUR":"Gurage","GNG":"Gurung","HAD":"Hadiya","HK":"Hakka","HN":"Hani","HAR":"Haryanvi","HAS":"Hassinya","HA":"Hausa","HZ":"Hazaragi","HB":"Hebrew","-HF":"HFDL (aircraft data)","HIM":"Himachali languages","HI":"Hindi","HD":"Hindko","HMA":"Hmar","HMQ":"Hmong, Northern Qiandong","HMB":"Hmong-Blue","HMW":"Hmong-White","HM":"Hmong","HO":"Ho","HKK":"Hokkien","HRE":"Hre","HUI":"Hui","HU":"Hungarian","IB":"Iban","IBN":"Ibanag","IS":"Icelandic","IF":"Ifè","IG":"Igbo","ILC":"Ilocano","ILG":"Ilonggo","IN":"Indonesian","INU":"Inuktikut","IRQ":"Iraqi Arabic","ISA":"Isan","I":"Italian","ITA":"Itawis","JAI":"Jaintia","J":"Japanese","JR":"Jarai","JV":"Javanese","JEH":"Jeh","JG":"Jingpho","JOR":"Jordanian Arabic","JU":"Juba Arabic","KAB":"Kabardian","KB":"Kabyle","KC":"Kachin","KAD":"Kadazan","KGU":"Kalanguya","KAL":"Kalderash Romani","KAM":"Kambaata","KNG":"Kangri","KKA":"Kankana-ey","KAN":"Kannada","KNU":"Kanuri","KAO":"Kaonde","KPK":"Karakalpak","KRY":"Karay-a","KRB":"Karbi","KAR":"Karelian","KA":"Karen (unspecified)","K-G":"Karen-Geba","K-K":"Karen-Geko","K-P":"Karen-Pao","K-W":"Karen-Pwo","K-S":"Karen-Sgaw","KS":"Kashmiri","KAT":"Katu","KAU":"Kau Bru","KYH":"Kayah","KAY":"Kayan","KZ":"Kazakh","KHA":"Kham","KND":"Khandesi","KHR":"Kharia","KHS":"Khasi","KH":"Khmer","KHM":"Khmu","KHT":"Khota","KK":"KiKongo","KMB":"Kimbundu","KIM":"Kimwani","KIN":"Kinnauri","KRW":"KinyaRwanda","KNK":"KinyaRwanda-KiRundi","KiR":"KiRundi","KT":"Kituba (simplified Kikongo)","KOH":"Koho","KBO":"Kok Borok","KOK":"Kokang Shan","KOM":"Komering","KON":"Konkani","KNY":"Konyak Naga","KOR":"Korambar","K":"Korean","KKU":"Korku","KOT":"Kotokoli","KTW":"Kotwali (dialect of Bhili)","KOI":"Koya","KOY":"Koya","KRI":"Krio","KUI":"Kui","KKN":"Kukna","KUL":"Kulina","KVI":"Kulluvi","KUM":"Kumaoni","KMY":"Kumyk","KUN":"Kunama","KUP":"Kupia","KU":"Kurdish","KuA":"Kurdish and Arabic","KuF":"Kurdish and Farsi","KUR":"Kurukh","KUT":"Kutchi","KUV":"Kuvi","KWA":"Kwanyama","KG":"Kyrgyz","LAD":"Ladakhi","LA":"Ladino","LAH":"Lahu","LAK":"Lak","LAM":"Lampung","ARU":"Languages of Arunachal, India","LAO":"Lao","L":"Latin","LV":"Latvian","LBN":"Lebanon Arabic (North Levantine)","LEP":"Lepcha","LEZ":"Lezgi","LIM":"Limba","LBO":"Limboo","LIN":"Lingala","LIS":"Lisu","LT":"Lithuanian","LOK":"Lokpa","LO":"Lomwe","D-P":"Lower German","LOZ":"Lozi","LUB":"Luba","LUC":"Luchazi","LUG":"Luganda","LB":"Lun Bawang","LU":"Lunda","LND":"Lunda Ndembo","LNG":"Lungeli Magar","LUN":"Lunyaneka","LUR":"Luri, Northern and Southern","LUV":"Luvale","MAS":"Maasai","MC":"Macedonian","MX":"Macuxi","MAD":"Madurese","MGA":"Magar (Western and Eastern)","MAG":"Maghi","MAI":"Maithili","MKS":"Makassar","MAK":"Makonde","MKU":"Makua","MSY":"Malagasy","ML":"Malay","MAL":"Malayalam","MLK":"Malinke","MA":"Maltese","MLT":"Malto","MV":"Malvi","M":"Mandarin","NAN":"Mandenkan","MNB":"Manobo","K-M":"Manumanaw Karen","MAO":"Maori","MAR":"Marathi","MRI":"Mari","MR":"Maronite","MRU":"Maru","MW":"Marwari (a Rajasthani variety)","MCH":"Mavchi","MY":"Maya (Yucatec)","MEI":"Meithei","MEN":"Mende","MEW":"Mewari","MIE":"Mien","MNA":"Mina","MKB":"Minangkabau","MIS":"Mising","MZ":"Mizo","MNO":"Mnong","MON":"Mon","MO":"Mongolian","MNE":"Montenegrin","MOO":"Moore","MOR":"Moro","MRC":"Moroccan Arabic","MUN":"Mundari","MUO":"Muong","MUR":"Murut","-MX":"Music","NAG":"Naga","NAP":"Naga Pidgin","NG":"Nagpuri","NTK":"Natakani","NDA":"Ndau","NDE":"Ndebele","NE":"Nepali","NW":"Newar","NLA":"Nga La","NJ":"Ngaju Dayak","NGA":"Ngangela","NIC":"Nicobari","NIG":"Nigerian languages","NIS":"Nishi","NIU":"Niuean","NOC":"Nocte","NO":"Norwegian","NU":"Nuer","NUN":"Nung","NP":"Nupe","NY":"Nyanja","OR":"Odia","OG":"Ogan","LTO":"Oriental Liturgy of Vatican Radio","OO":"Oromo","OW":"Oshiwambo (Ovambo, Kwanyama)","OS":"Ossetic","OH":"Otjiherero","PAL":"Palaung - Pale","Aud":"Papal Audience","PAS":"Pasemah","PS":"Pashto","AFG":"Pashto and Dari","PED":"Pedi","SLM":"Pijin","POR":"Po","PO":"Polish","P":"Portuguese","POT":"Pothwari","PU":"Pulaar","PJ":"Punjabi","QQ":"Qashqai","Q":"Quechua","RAD":"Rade","RAJ":"Rajasthani","RWG":"Rawang","REN":"Rengao","RGM":"Rengma Naga","ROG":"Roglai","ROH":"Rohingya","RO":"Romanian","RON":"Rongmei Naga","Ros":"Rosary session of Vatican Radio","R":"Russian","RU":"Rusyn","SAH":"Saho","SMP":"Sambalpuri","SM":"Samoan","SAN":"Sango","SGT":"Sangtam","SNK":"Sanskrit","SNT":"Santhali","SGM":"Sara Gambai","SAR":"Sara","SAS":"Sasak","SCA":"Scandinavian","SED":"Sedang","SEF":"Sefardi","SEN":"Sena","SFO":"Senoufo","SR":"Serbian","SC":"Serbocroat","SOT":"SeSotho","SHA":"Shan","SHk":"Shan-Khamti","SGA":"Shangaan","SHC":"Sharchogpa","SHE":"Sheena","SHP":"Sherpa","SHK":"Shiluk","SHO":"Shona","SUA":"Shuar","SHU":"Shuwa Arabic","SID":"Sidamo","SIK":"Sikkimese","SLT":"Silte","SD":"Sindhi","SI":"Sinhalese","SIR":"Siraiki","SKR":"Siraiki","SWZ":"SiSwati","SK":"Slovak","SV":"Slovenian","SO":"Somali","SON":"Songhai","SGO":"Songo","KUs":"Sorani (Central) Kurdish","SRA":"Soura","S":"Spanish","STI":"Stieng","SUS":"Sudan Service of IBRA","SUD":"Sudanese Arabic","SUM":"Sumi Naga","SUN":"Sunda","SUR":"Surgujia","SWA":"Swahili","SWE":"Swedish","TBS":"Tabasaran","TWT":"Tachawit","TAH":"Tachelhit","TGB":"Tagabawa","TKL":"Tagakaulo","TAG":"Tagalog","TL":"Tai-Lu","TN":"Tai-Nua","TW":"Taiwanese (Min Nan)","TJ":"Tajik","TAL":"Talysh","TMJ":"Tamajeq","TMG":"Tamang","TM":"Tamazight","TZ":"Tamazight","TAM":"Tamil","TGK":"Tangkhul","TGS":"Tangsa","TFT":"Tarifit","TT":"Tatar","TTB":"Tatar-Bashkir","TAU":"Tausug","TBL":"Tboli","-TY":"Teletype (RTTY","TEL":"Telugu","TEM":"Temme","T":"Thai","THA":"Tharu Buksa","TB":"Tibetan","AMD":"Tibetan Amdo","TGR":"Tigre","TIG":"Tigrinya","-TS":"Time signal","TP":"Tok Pisin","TOK":"Tokelau","TNG":"Tonga","TO":"Tongan","TOR":"Torajanese","TSA":"Tsangla","TSH":"Tshwa","TS":"Tswana","TUL":"Tulu","TUM":"Tumbuka","TUN":"Tunisian Arabic","TUR":"Turkana","TU":"Turkish","TK":"Turkmen","TV":"Tuva","TWI":"Twi","UD":"Udmurt","UI":"Uighur","UK":"Ukrainian","UM":"Umbundu","UR":"Urdu","UZ":"Uzbek","VAD":"Vadari","VAR":"Varli","VV":"Vasavi","V":"Basque","Vn":"Vernacular (local languages)","Ves":"Vespers (Vatican Radio)","VN":"Vietnamese","VX":"Vlax Romani","WA":"Wa","WAO":"Waodani","WE":"Wenzhou","W":"Wolof","WU":"Wu","XH":"Xhosa","YK":"Yakutian","YAO":"Yao","YER":"Yerukula","YZ":"Yezidi programme (Kurmanji)","YI":"Yi","YOL":"Yolngu","YO":"Yoruba","ZG":"Zaghawa","ZD":"Zande","ZA":"Zarma","ZH":"Zhuang","ZWE":"Zimbabwe languages","Z":"Zulu","-CW":"Morse","-EC":"Empty carrier"};
const OATGT={Af:'Africa',NAf:'North Africa',WAf:'West Africa',EAf:'East Africa',CAf:'Central Africa',SAf:'Southern Africa',As:'Asia',CAs:'Central Asia',SAs:'South Asia',SEA:'Southeast Asia',EAs:'East Asia',FE:'Far East',ME:'Middle East',Eu:'Europe',WEu:'West Europe',EEu:'East Europe',NAm:'North America',CAm:'Central America',SAm:'South America',Am:'Americas',Oc:'Oceania'};
function oaTo(t){return t?(OATGT[t]||t):'';}
// R8: one choice per country name: EiBi has codes for parts of a country (USA, Hawaii, Alaska; Portugal,
// Azores...), which share a name; the filter takes all of them
function ctyOpts(id,list){const e=$(id),v=e.value,by={};list.forEach(x=>{const c=x[3];if(!c)return;const n=oaName(c);if(!by[n])by[n]=c;});
 const names=Object.keys(by).sort((a,b)=>a.localeCompare(b));
 e.innerHTML='<option value="">All countries</option>'+names.map(n=>'<option value="'+esc(n)+'">'+(ITU[by[n]]?FLAG(ITU[by[n]])+' ':'')+esc(n)+'</option>').join('');e.value=names.includes(v)?v:'';}
function oaCodes(l){return(l||'').split(/[,\/]/).map(c=>c.trim()).filter(c=>c);}
function oaLang(l){return oaCodes(l).map(c=>OALANG[c]||c).join(', ');}
// R8: the language list: each language once (a broadcast in "A,F" counts for Arabic and for French), by name;
// codes with no name in the EiBi table at the end
function langOpts(id,list){const e=$(id),v=e.value,codes=[...new Set(list.flatMap(x=>oaCodes(x[2])))];
 const named=codes.filter(c=>OALANG[c]).map(c=>[c,OALANG[c]]).sort((a,b)=>a[1].localeCompare(b[1])),other=codes.filter(c=>!OALANG[c]).sort();
 e.innerHTML='<option value="">All languages</option>'+named.map(x=>'<option value="'+esc(x[0])+'">'+esc(x[1])+'</option>').join('')+(other.length?'<optgroup label="Other EiBi codes">'+other.map(c=>'<option value="'+esc(c)+'">'+esc(c)+'</option>').join('')+'</optgroup>':'');
 e.value=codes.includes(v)?v:'';}
// R8: search also in the target area and by time: "18:" = on air some time from 18:00 to 18:59, "18:30" = on air
// at 18:30 (local time or UTC, as Times says)
function qTime(q){const m=/^(\d{1,2}):(\d{0,2})$/.exec(q);if(!m||+m[1]>23)return null;const h=+m[1];return m[2].length===2?[h*60+(+m[2]),h*60+(+m[2])]:[h*60,h*60+59];}
function onIn(sh,sm,eh,em,w){if(sh<0||eh<0)return true;const off=ES.etm?0:ES.tzm;const a=(sh*60+sm+off+1440)%1440,b=(eh*60+em+off+1440)%1440;return a<=b?(a<=w[1]&&b>=w[0]):(a<=w[1]||b>=w[0]);}
function qHit(x,q,sh,sm,eh,em){if(!q)return true;const w=qTime(q);if(w&&onIn(sh,sm,eh,em,w))return true;
 return x[1].toLowerCase().split(/[\s,()'./-]+/).some(t=>t&&t.startsWith(q))||x[1].toLowerCase().includes(q)||(!w&&String(x[0]).startsWith(q))||oaHit(x[3],q)||(x[3]||'').toLowerCase()===q
  ||oaCodes(x[2]).some(c=>c.toLowerCase()===q||(OALANG[c]||'').toLowerCase().startsWith(q))||(x[4]||'').toLowerCase()===q||oaTo(x[4]).toLowerCase().split(/\s+/).some(t=>t.startsWith(q));}
// A country by the start of a word of its name ("oman" is Oman, not Romania), or a common short name
const OAAKA={uk:'G',usa:'USA',us:'USA',uae:'UAE',ksa:'ARS',saudi:'ARS',korea:'KOR',russia:'RUS',vatican:'CVA'};
function oaHit(c,q){if(!c)return false;if(OAAKA[q]===c)return true;const n=oaName(c).toLowerCase();return n.startsWith(q)||n.split(/[\s,()'-]+/).some(w=>w&&w.startsWith(q));}
// R6: can this broadcaster be heard here now? An estimate from the distance to its country, day or night at
// the middle of the path, the frequency, and the band conditions (hamqsl.com) when the page has them:
// 2 likely, 1 perhaps, 0 unlikely, -1 unknown (no locator or no place for the country)
function oaHeard(x,g){const q=grid2ll(($('dqth').value||'').toUpperCase()),p=ITUGEO[x[3]];if(!q||!p||!g)return -1;
 const km=g.km,f=x[0],s=sunPos(Date.now()),m=gcMid(q,p),day=sunElev(m[0],m[1],s)>-6;if(km<300)return 2;
 if(f<1800)return day?0:km<3000?2:km<6000?1:0;
 let h=day?(f<7000?(km<1500?1:0):f<10000?(km<3000?2:1):2):(f<=12000?2:f<=16000?1:0);
 if(PR&&PR.ok&&PR.bands){const b=PR.bands[f<8000?0:f<15000?1:f<22000?2:3];if(b&&b[day?1:2]==='Poor'&&h>0)h--;}
 if(km>15000&&h>0)h--;return h;}
function oaDraw(){const tb=$('oatab').querySelector('tbody');if(!tb)return;const b=$('oab').value,l=$('oal').value,c=$('oac').value,q=$('oaq').value.trim().toLowerCase();
 const rows=OA.filter(x=>{if(b&&oaBand(x[0])!==b||l&&!oaCodes(x[2]).includes(l)||c&&oaName(x[3])!==c)return false;if(!q)return true;const t=/^(-?\d\d)(\d\d)-(-?\d\d)(\d\d)$/.exec(x[5]||'')||[0,-1,0,-1,0];return qHit(x,q,+t[1],+t[2],+t[3],+t[4]);}).map(x=>[x,oaGeo(x)]);
 let rows2=rows;if($('oas').value==='d')rows.sort((a,b)=>(a[1]?a[1].km:1e9)-(b[1]?b[1].km:1e9));
 if($('oas').value==='h'){rows2=rows.map(r=>[r[0],r[1],oaHeard(r[0],r[1])]).filter(r=>r[2]>=1).sort((a,b)=>b[2]-a[2]||a[1].km-b[1].km);rows.length=0;rows2.forEach(r=>rows.push(r));}
 const cur=P&&P.f?Math.round(P.f/1000):0;
 tb.innerHTML=rows.map(([x,g])=>{const hd=oaHeard(x,g);return'<tr data-k="'+x[0]+'"'+(x[0]===cur?' class="on"':'')+'><td style="white-space:nowrap">'+(hd>=0?'<span title="'+['Unlikely to be heard here now','Perhaps heard here now','Likely heard here now'][hd]+' (an estimate)" style="color:'+['#5b6b72','#f5c542','#06D7A0'][hd]+'">&#9679;</span> ':'')+x[0]+'</td><td>'+esc(x[1])+'</td><td title="'+esc(x[2])+'">'+esc(oaLang(x[2]))+'</td><td title="'+esc(x[3])+'">'+(ITU[x[3]]?FLAG(ITU[x[3]])+' ':'')+esc(oaName(x[3]))+'</td><td>'+(g?'~'+g.km.toLocaleString()+' \u00b7 '+g.deg+'\u00b0':'')+'</td><td title="'+esc(x[4])+'">'+esc(oaTo(x[4]))+'</td><td>'+esc(oaHM(x[5]))+'</td></tr>';}).join('');
 $('oast').textContent=oaOk===0?'No EiBi schedule on the radio: press Load EiBi':oaOk===2?'Radio clock not set':rows.length+' of '+OA.length+' stations';}
['oab','oal','oac','oas'].forEach(i=>$(i).onchange=oaDraw);$('oaq').oninput=oaDraw;
$('oatab').addEventListener('click',e=>{const r=e.target.closest('tr[data-k]');if(r){send('F'+(+r.dataset.k*1000)+'\n');$('oatab').querySelectorAll('tr.on').forEach(t=>t.classList.remove('on'));r.classList.add('on');}});
// R6: the row of the frequency the radio is on, as the radio reports it
// R8: EiBi settings from the radio; times shown in the radio's time zone (Times: Local) or UTC
function esGot(j){['tzm','etm','erf','erg','nxt'].forEach(k=>{if(j[k]!==undefined)ES[k]=j[k];});if(j.ern!==undefined)ES.ern=j.ern;
 ['erf','etm','erg'].forEach(k=>{const e=$(k);if(e&&document.activeElement!==e)e.value=ES[k];});$('ern').textContent=ES.erg?'('+ES.ern+')':'';
 const t=ES.etm?'UTC':'Local';$('oatz').textContent=t;$('eatz').textContent=t;}
function tLoc(h,m){if(h<0)return null;let t=h*60+m;if(!ES.etm)t=((t+ES.tzm)%1440+1440)%1440;return String(Math.floor(t/60)).padStart(2,'0')+':'+String(t%60).padStart(2,'0');}
function oaHM(s){const m=/^(-1|\d\d)(\d\d)-(-1|\d\d)(\d\d)$/.exec(s||'');if(!m)return s||'';const a=tLoc(+m[1],+m[2]),b=tLoc(+m[3],+m[4]);return a&&b?a+'-'+b:'24 h';}
[['erf',21760],['etm',22016],['erg',22272]].forEach(([id,c])=>{$(id).onchange=()=>{setv(c,+$(id).value);ES[id]=+$(id).value;EA=[];EAid=0;setTimeout(()=>{EV?eaAsk():oaAsk();},300);};});
$('oare').onclick=()=>{if(EV){EA=[];EAid=0;eaAsk();}else oaAsk();};
function evShow(v){EV=v;$('ev0').classList.toggle('on',!v);$('ev1').classList.toggle('on',!!v);$('oav').style.display=v?'none':'';$('eav').style.display=v?'':'none';if(v){if(!EA.length||EAload)eaAsk();else eaDraw();}else oaAsk();}
$('ev0').onclick=()=>evShow(0);$('ev1').onclick=()=>evShow(1);
// R8: the Full schedule: every schedule line in the Range, fetched in parts of 400 (the page asks for the next
// part when one arrives) and kept until the schedule or the range changes
let EA=[],EAid=0,EAload=false,EAn=0;
const EADAY=['Mo','Tu','We','Th','Fr','Sa','Su'];
function eaAsk(){if(!(ws&&ws.readyState===1))return;EAload=true;EAn=0;$('oast').textContent='Loading...';ws.send('!eibiall 0');}
function eaPart(j){esGot(j);if(!j.eaok){EA=[];EAload=false;eaDraw();$('oast').textContent='No EiBi schedule on the radio: press Load EiBi';return;}
 if(j.eas===0){if(EAid&&j.eaid===EAid&&EA.length===j.eat){EAload=false;eaDraw();return;}EA=[];EAid=j.eaid;}
 if(j.eaid!==EAid)return;EA=EA.concat(j.ea);const nx=j.eas+j.ea.length;
 if(j.ea.length&&nx<j.eat){$('oast').textContent='Loading... '+EA.length+' of '+j.eat;ws.send('!eibiall '+nx);return;}
 EAload=false;eaFill();eaDraw();}
function eaFill(){const fill=(id,vals,all)=>{const e=$(id),v=e.value;e.innerHTML='<option value="">'+all+'</option>'+vals.map(x=>'<option value="'+esc(x[0])+'">'+esc(x[1])+'</option>').join('');e.value=vals.some(x=>x[0]===v)?v:'';};
 const bands=[...new Set(EA.map(x=>oaBand(x[0])))];fill('eab',OAB.map(x=>x[0]).concat(['Other']).filter(b=>bands.includes(b)).map(b=>[b,b]),'All bands');
 langOpts('eal',EA);
 ctyOpts('eac',EA);
 const h=$('eah'),hv=h.value;h.innerHTML='<option value="">Any time</option>'+[...Array(24).keys()].map(i=>'<option value="'+i+'">'+String(i).padStart(2,'0')+':00-'+String(i).padStart(2,'0')+':59</option>').join('');h.value=hv;
 const fr=EA.map(x=>x[0]);$('easum').innerHTML=EA.length?[['Entries',EA.length.toLocaleString()],['Stations',new Set(EA.map(x=>x[1])).size.toLocaleString()],['Frequencies',new Set(fr).size.toLocaleString()],['Range kHz',Math.min(...fr)+'-'+Math.max(...fr)],['Languages',new Set(EA.flatMap(x=>oaCodes(x[2]))).size],['Countries',new Set(EA.map(x=>x[3]).filter(x=>x).map(oaName)).size]].map(c=>'<div><span>'+c[0]+'</span><b>'+c[1]+'</b></div>').join(''):'';}
// On air now: the same rule as the radio (a broadcast past midnight belongs to the day it started)
function eaNow(x,now,dayBit){const d=x[9]&127;if(x[5]<0||x[7]<0)return(d&dayBit)!==0;const a=x[5]*60+x[6],b=x[7]*60+x[8];
 if(a<=b)return now>=a&&now<=b&&(d&dayBit)!==0;if(now>=a)return(d&dayBit)!==0;if(now<=b){const y=dayBit===1?64:dayBit>>1;return(d&y)!==0;}return false;}
// Broadcasting at some time in this local (or UTC) hour
function eaHour(x,h){if(x[5]<0||x[7]<0)return true;const off=ES.etm?0:ES.tzm;let a=(x[5]*60+x[6]+off+1440)%1440,b=(x[7]*60+x[8]+off+1440)%1440;const s=h*60,e=h*60+59;
 if(a<=b)return a<=e&&b>=s;return a<=e||b>=s;}
function eaDays(d){d&=127;if(d===127||!d)return'Daily';if(d===31)return'Mo-Fr';if(d===96)return'Sa-Su';return EADAY.filter((_,i)=>d&(1<<i)).join(' ');}
let EAR=[],EAshown=0;
function eaDraw(){const tb=$('eatab').tBodies[0];if(!tb)return;const b=$('eab').value,l=$('eal').value,c=$('eac').value,dy=$('ead').value,hr=$('eah').value,on=$('eao').checked,q=$('eaq').value.trim().toLowerCase(),srt=$('eas').value;
 const t=new Date(),now=t.getUTCHours()*60+t.getUTCMinutes(),dayBit=1<<((t.getUTCDay()+6)%7);
 EAR=EA.filter(x=>(!b||oaBand(x[0])===b)&&(!l||oaCodes(x[2]).includes(l))&&(!c||oaName(x[3])===c)&&(dy===''||(x[9]&(1<<+dy))||!(x[9]&127))&&(hr===''||eaHour(x,+hr))&&(!on||eaNow(x,now,dayBit))&&qHit(x,q,x[5],x[6],x[7],x[8])).map(x=>[x,null,eaNow(x,now,dayBit)]);
 if(srt==='n')EAR.sort((a,b)=>a[0][1].localeCompare(b[0][1])||a[0][0]-b[0][0]);
 else if(srt==='c')EAR.sort((a,b)=>oaName(a[0][3]).localeCompare(oaName(b[0][3]))||a[0][0]-b[0][0]);
 else if(srt==='d'){EAR.forEach(r=>r[1]=oaGeo(r[0]));EAR.sort((a,b)=>(a[1]?a[1].km:1e9)-(b[1]?b[1].km:1e9)||a[0][0]-b[0][0]);}
 tb.innerHTML='';EAshown=0;eaMore();
 $('oast').textContent=EAload?'Loading...':EA.length?EAR.length.toLocaleString()+' of '+EA.length.toLocaleString()+' lines':'';}
// Rows are added 300 at a time as the list scrolls into view (all of them, no limit)
function eaMore(){const tb=$('eatab').tBodies[0],cur=P&&P.f?Math.round(P.f/1000):0;const part=EAR.slice(EAshown,EAshown+300);EAshown+=part.length;
 tb.insertAdjacentHTML('beforeend',part.map(([x,g,n])=>{if(!g)g=oaGeo(x);const a=tLoc(x[5],x[6]),z=tLoc(x[7],x[8]);
  return'<tr data-k="'+x[0]+'"'+(x[0]===cur?' class="on"':'')+'><td style="white-space:nowrap">'+(n?'<span title="On air now" style="color:#06D7A0">&#9679;</span> ':'')+x[0]+'</td><td>'+esc(x[1])+'</td><td title="'+esc(x[2])+'">'+esc(oaLang(x[2]))+'</td><td title="'+esc(x[3])+'">'+(ITU[x[3]]?FLAG(ITU[x[3]])+' ':'')+esc(oaName(x[3]))+'</td><td title="'+esc(x[4])+'">'+esc(oaTo(x[4]))+'</td><td>'+(a&&z?a+'-'+z:'24 h')+'</td><td>'+eaDays(x[9])+'</td><td>'+(g?'~'+g.km.toLocaleString()+' · '+g.deg+'°':'')+'</td></tr>';}).join(''));
 $('eamore').textContent=EAshown<EAR.length?'Showing '+EAshown.toLocaleString()+' of '+EAR.length.toLocaleString()+': scroll down for more':'';}
try{new IntersectionObserver(e=>{if(e[0].isIntersecting&&EAshown<EAR.length)eaMore();}).observe($('eamore'));}catch(e){}
['eab','eal','eac','ead','eah','eas','eao'].forEach(i=>$(i).onchange=eaDraw);$('eaq').oninput=eaDraw;
$('eatab').addEventListener('click',e=>{const r=e.target.closest('tr[data-k]');if(r){send('F'+(+r.dataset.k*1000)+'\n');$('eatab').querySelectorAll('tr.on').forEach(t=>t.classList.remove('on'));r.classList.add('on');}});
let oaF=0;function oaMark(){const f=P&&P.f?Math.round(P.f/1000):0;if(f===oaF)return;oaF=f;const tb=$('oatab').tBodies[0];if(tb)[...tb.rows].forEach(t=>t.classList.toggle('on',+t.dataset.k===f));}
// R6: live signal and SNR graph, three minutes
const SG=[];let sgOn=true,sgT=0;try{sgOn=localStorage.getItem('sgr')!=='0';}catch(e){}
function sgAdd(j){const now=Date.now();if(j.rssi===undefined||now-sgT<250)return;sgT=now;SG.push([now,j.rssi,j.snr]);while(SG.length&&now-SG[0][0]>180000)SG.shift();sgDraw();}
function sgDraw(){const c=$('sgr');if(!c)return;const x=c.getContext('2d'),w=c.width,h=c.height,now=Date.now();c.style.height=sgOn?'56px':'18px';x.clearRect(0,0,w,h);
 if(!sgOn){x.fillStyle='#5b6b72';x.font='600 30px system-ui';x.fillText('Signal graph: click to show',10,40);return;}
 x.strokeStyle='#123845';x.lineWidth=1;for(let m=1;m<3;m++){const gx=w-m*60000/180000*w;x.beginPath();x.moveTo(gx,0);x.lineTo(gx,h);x.stroke();}
 const line=(k,max,col)=>{x.strokeStyle=col;x.lineWidth=2;x.beginPath();SG.forEach((p,i)=>{const px=w-(now-p[0])/180000*w,py=h-2-Math.min(p[k],max)/max*(h-4);i?x.lineTo(px,py):x.moveTo(px,py);});x.stroke();};
 line(1,70,'#06D7A0');line(2,40,'#f5c542');const l=SG[SG.length-1];if(l){x.font='600 12px system-ui';x.fillStyle='#06D7A0';x.fillText(l[1]+' dB\u00b5V',6,14);x.fillStyle='#f5c542';x.fillText('SNR '+l[2]+' dB',80,14);x.fillStyle='#5b6b72';x.fillText('3 min',w-38,h-6);}}
(()=>{const c=$('sgr');if(c){c.onclick=()=>{sgOn=!sgOn;try{localStorage.setItem('sgr',sgOn?'1':'0');}catch(e){}sgDraw();};sgDraw();}})();
(()=>{const b=$('shot');if(b)b.onclick=shot;})();;
// R6: pop-out windows: ?pop=dec (Decodes), oa (On air), bcn (map and propagation)
function popOut(t){window.open(location.pathname+'?pop='+t,'rk'+t,'width=820,height=760');}
function clk(j){const e=$('clk');if(j.ck===undefined)return;if(j.ck<0){e.textContent='Clock not set';return;}
 const hm=m=>{m=((m%1440)+1440)%1440;return ('0'+Math.floor(m/60)).slice(-2)+':'+('0'+m%60).slice(-2);};
 e.innerHTML='UTC <b>'+hm(j.ck)+'</b>'+(j.tz?' \u00b7 Local <b>'+hm(j.ck+j.tz)+'</b>':'');}
// RESONIK R5: Band View of the radio in the Band scope box: the sweep as
// bars as it goes (the sweep before it dim), finished sweeps as a waterfall
let BVD=null,bvRows=[],bvHov=-1,bvWas=false;const bvc=$('bvc'),bx=bvc.getContext('2d');
const SCL0=$('scl').innerHTML;
function bvCol(v,lo,hi,dim){let t=hi>lo?(v-lo)*255/(hi-lo):0;t=Math.max(0,Math.min(255,t));let r=t<128?0:(t-128)*2,g=t<128?t*2:255,b=t<128?160-t:0;
 if(dim){r*=.4;g*=.4;b=b*.4+24;}return 'rgb('+(r|0)+','+(g|0)+','+(b|0)+')';}
function bvF(d,i){const u=d.fm?1e6:1e3;return ((d.f0+i*d.st)/u).toFixed(d.fm?1:0)+(d.fm?' MHz':' kHz');}
function bview(d){if(d.row){bvRows.unshift(d.row);if(bvRows.length>60)bvRows.pop();}BVD=d;bvDraw();
 $('scl').textContent=bvF(d,0)+' – '+bvF(d,d.pts-1)+', step '+(d.st/1000)+' kHz. The radio is silent while it sweeps. Click a peak to tune there: that ends Band View.';}
function bvUi(){const on=!!(P&&P.dp===4),b=$('bvb');if(on===bvWas)return;bvWas=on;b.textContent=on?'Stop':'Band View';b.classList.toggle('on',on);
 bvc.style.display=on?'':'none';sc.style.display=on?'none':'';$('scb').disabled=on;
 if(on){bvRows=[];BVD=null;bx.clearRect(0,0,bvc.width,bvc.height);$('scl').textContent='Band View is starting…';}else $('scl').innerHTML=SCL0;}
// R6: bars from the band's noise floor up (the noise filled most of the
// height before), the waterfall in the Decodes colours and three times
// taller, frequency marks, the sweep in progress as a moving line and the
// previous sweep faint after it (Mohammad, 2 Dec)
function bvPal(t){const c=WFP[Math.max(0,Math.min(255,Math.round(t*255)))];return 'rgb('+c[0]+','+c[1]+','+c[2]+')';}
function bvDraw(){const d=BVD;if(!d)return;const W=bvc.width,H=bvc.height,n=d.v.length,bw=W/n;
 const k=Math.max(1,W/(bvc.clientWidth||W)),fs=Math.round(13*k),SY=fs+10,SH=Math.round(H*.34),AY=SY+SH,FY=AY+fs+8;bx.clearRect(0,0,W,H);
 // Noise floor: a low value of this sweep; top: its strongest, at least 12 dB over the floor
 const vs=d.v.slice(0,d.pts).filter(v=>v).sort((a,b)=>a-b);if(!vs.length)return;
 const fl=vs[Math.floor(vs.length*.2)],top=Math.max(fl+12,vs[vs.length-1]),sp=top-fl,lvl=v=>Math.max(0,Math.min(1,(v-fl)/sp));
 bx.fillStyle='#06171e';bx.fillRect(0,0,W,AY);
 for(let g=1;g<4;g++){bx.fillStyle='#0b2631';bx.fillRect(0,SY+SH*g/4,W,1);}
 for(let i=0;i<d.pts;i++){const v=d.v[i];if(!v)continue;const t=lvl(v),h=Math.max(1,t*SH);
  bx.globalAlpha=i<d.n?1:.3;bx.fillStyle=bvPal(.45+t*.55);bx.fillRect(i*bw,AY-h,Math.max(1,bw-.5),h);}
 bx.globalAlpha=1;
 if(d.n<d.pts){bx.fillStyle='#ffd167';bx.fillRect(d.n*bw-1,SY,2,SH);}
 // Frequency marks
 const span=d.st*(d.pts-1),u=d.fm?1e6:1e3,steps=d.fm?[1e6,2e6,5e6]:[5e3,10e3,20e3,50e3,100e3],stp=steps.find(x=>span/x<=8)||steps[steps.length-1];
 bx.font='600 '+fs+'px system-ui,sans-serif';bx.textBaseline='top';bx.fillStyle='#08202a';bx.fillRect(0,AY,W,fs+8);
 for(let f=Math.ceil(d.f0/stp)*stp;f<=d.f0+span;f+=stp){const x=(f-d.f0)/d.st*bw+bw/2;bx.fillStyle='#1d4a5c';bx.fillRect(x,SY,1,SH);
  bx.fillStyle='#8fb3c0';bx.textAlign='center';const t=(f/u).toFixed(d.fm?0:0);if(x>20*k&&x<W-20*k)bx.fillText(t,x,AY+4);}
 bx.textAlign='left';bx.fillStyle='#8fb3c0';bx.fillText(bvF(d,0),2,3);bx.textAlign='right';bx.fillText(bvF(d,d.pts-1),Math.max(d.pts*bw-2,W*.55),3);bx.textAlign='left';
 // Waterfall: finished sweeps, newest on top
 const rh=Math.max(2,(H-FY)/60);bx.fillStyle='#041f29';bx.fillRect(0,FY,W,H-FY);
 bvRows.forEach((r,y)=>{const yy=FY+y*rh;if(yy>H)return;for(let i=0;i<d.pts;i++)if(r[i]){bx.fillStyle=bvPal(lvl(r[i]));bx.fillRect(i*bw,yy,Math.ceil(bw),Math.ceil(rh));}});
 if(P){const q=(P.f-d.f0)/d.st;if(q>=0&&q<d.pts){bx.fillStyle='#ff6b6b';bx.fillRect((q+.5)*bw-1,SY,2,H-SY);}}
 if(bvHov>=0&&bvHov<d.pts){bx.fillStyle='rgba(255,255,255,.15)';bx.fillRect(bvHov*bw,SY,bw,H-SY);const v=d.v[bvHov],t=bvF(d,bvHov)+(v?'  '+(v-1)+' dBµV':''),hs=Math.round(16*k);bx.font='bold '+hs+'px system-ui,sans-serif';
  const tw=bx.measureText(t).width+16;let x=Math.max(2,Math.min(W-tw-2,bvHov*bw+bw/2-tw/2));bx.fillStyle='rgba(6,23,30,.92)';bx.fillRect(x,SY+2,tw,hs+10);bx.fillStyle='#fff';bx.fillText(t,x+8,SY+6);}}
function bvAt(e){const r=bvc.getBoundingClientRect();return BVD?Math.floor((e.clientX-r.left)/r.width*BVD.v.length):-1;}
bvc.addEventListener('mousemove',e=>{bvHov=bvAt(e);bvDraw();});bvc.addEventListener('mouseleave',()=>{bvHov=-1;bvDraw();});
bvc.addEventListener('click',e=>{const i=bvAt(e);if(BVD&&i>=0&&i<BVD.pts)send('!page 5 '+(BVD.f0+i*BVD.st));});
$('bvb').onclick=()=>send(P&&P.dp===4?'!page 0 0':'!page 4 0');
// RESONIK R5: the decoder pages of the radio, started and stopped from here.
// DL: what there is (FT8/FT4 channels, Digital modes); P.dp, P.dc: what runs
let DL=null,dpWait=0,dpMsg='',dpMsgT=0,dpLast='';
// Where each Digital mode is heard (the manual's chapter 26); the radio's own
// first frequency for each mode is the first of its list
const DFQ={'RTTY':[[14080000,'20M'],[21080000,'15M'],[28080000,'10M'],[7040000,'40M'],[3580000,'80M']],
 'RTTY DWD':[[10099300,'day'],[7644500,'night'],[4581500,'night']],
 'PSK31':[[14070000,'20M'],[7040000,'40M'],[3580000,'80M'],[10142000,'30M'],[18100000,'17M'],[21070000,'15M'],[24920000,'12M'],[28120000,'10M']],
 'WEFAX':[[8038100,'Northwood'],[4608100,'Northwood, night'],[11084600,'Northwood, 06-20 UTC'],[7878100,'DWD Hamburg'],[3853100,'DWD Hamburg, night'],[13880600,'DWD Hamburg, day']],
 'SSTV':[[14230000,'20 m calling'],[14233000,'20 m'],[21340000,'15 m'],[28680000,'10 m']]};
function dLists(l){DL=l;$('dpsel').innerHTML='<option value="f">FT8</option><option value="4">FT4</option><option value="2">FT2</option><option value="c">CW</option>'+l.dg.map((n,i)=>'<option value="d'+i+'">'+esc(n)+'</option>').join('');dpBands();dpLast='';dpDraw();}
function dpBands(){if(!DL)return;const k=$('dpsel').value,c=$('dpch');
 if(k==='f'||k==='4'||k==='2'){const ft4=k==='4'?1:k==='2'?2:0,keep=!c.disabled&&c.selectedIndex>=0?c.options[c.selectedIndex].text:'20M';
  c.innerHTML=DL.ft.map((x,i)=>x[1]===ft4?'<option value="'+i+'">'+esc(x[0])+'</option>':'').join('');c.disabled=false;
  const o=[...c.options].find(o=>o.text===keep)||[...c.options].find(o=>o.text==='20M');if(o)c.value=o.value;}
 else if(dpNav()){const keep=c.dataset.nv&&c.selectedIndex>=0?c.selectedIndex:0;c.innerHTML=DL.nv.map((x,i)=>'<option value="'+i+'">'+esc(x)+'</option>').join('');c.disabled=false;c.selectedIndex=keep;}
 else if(k[0]==='d'){const n=DL.dg[+k.slice(1)],l=DFQ[n]||[],keep=c.dataset.k===n?c.selectedIndex:0;
  c.innerHTML='<option value="0">As tuned</option>'+l.map(x=>'<option value="'+x[0]+'">'+(x[0]/1000).toFixed(2)+' kHz \u00b7 '+esc(x[1])+'</option>').join('');
  c.disabled=false;c.selectedIndex=keep>=0&&keep<c.options.length?keep:0;}
 else{c.innerHTML="<option>radio's frequency</option>";c.disabled=true;}
 c.dataset.nv=dpNav()?'1':'';c.dataset.k=k[0]==='d'&&!dpNav()?DL.dg[+k.slice(1)]:'';nvDraw();}
function dpNav(){const k=$('dpsel').value;return !!(DL&&DL.nv&&k[0]==='d'&&DL.dg[+k.slice(1)]==='NAVTEX');}
function dpStart(){const k=$('dpsel').value;if(!k)return;WFK='';dpMsg='';dpWait=Date.now();
 send(k==='f'||k==='4'||k==='2'?'!page 1 '+$('dpch').value:k==='c'?'!page 2 0':'!page 3 '+(+k.slice(1)+256*(dpNav()?(+$('dpch').value||0):Math.round((+$('dpch').value||0)/10))));dpDraw();
 setTimeout(()=>{if(!(P&&P.dp)&&!dpMsg){dpMsg=ws&&ws.readyState===1?'No answer from the radio: press Start again':'Not connected to the radio';dpMsgT=Date.now();}dpDraw();},3000);}
function dpDraw(){const e=$('dpst');if(!e)return;const p=P&&P.dp||0,c=P&&P.dp?P.dc:-1,now=Date.now();let t='Not running',hot=false;
 if(p===1)t=c>=0&&DL&&DL.ft[c]?(['FT8','FT4','FT2','WSPR'][DL.ft[c][1]]||'FT8')+' on '+DL.ft[c][0]+' is running':'FT8 is starting\u2026';
 else if(p===2)t='CW is running';
 else if(p===3)t=c>=0&&DL&&DL.dg[c&255]?DL.dg[c&255]+(DL.nv&&DL.dg[c&255]==='NAVTEX'?' '+DL.nv[c>>8]:' on '+(P.f/1000).toFixed(2)+' kHz')+' is running':'Digital is starting\u2026';
 else if(p===4)t='Band View is running';
 else if(dpMsg&&now-dpMsgT<8000){t=dpMsg;hot=true;}
 else if(dpWait&&now-dpWait<3000)t='Starting\u2026';
 e.textContent=t;e.style.color=hot?'var(--accent)':'';$('dpstop').disabled=!p;
 // The radio's knob and frequency, as on its page: CW and Digital
 {const nav=p===3&&c>=0&&DL&&DL.nv&&DL.dg[c&255]==='NAVTEX',on=p===2||p===3;$('dtune').style.display=on?'':'none';$('daud').style.display=p===3?'':'none';
  if(on)$('dtf').textContent=nav?'NAVTEX '+DL.nv[c>>8]:(P.f/1000).toFixed(2)+' kHz '+(['FM','LSB','USB','AM','CW'][P.m]||'');
  const box=p===3&&!nav;$('dtin').style.display=$('dtgo').style.display=box?'':'none';}
 // The two lists follow the radio when what runs there changes, not while you choose
 const key=p+':'+c;if(key===dpLast||!DL||p===4||(p&&p!==2&&c<0))return;dpLast=key;
 if(p===1){$('dpsel').value=['f','4','2'][DL.ft[c][1]]||'f';dpBands();$('dpch').value=c;}
 else if(p===2){$('dpsel').value='c';dpBands();}
 else if(p===3){$('dpsel').value='d'+(c&255);dpBands();if(dpNav()){$('dpch').value=c>>8;nvDraw();}}
 else $('dmode').textContent='Choose a decoder and press Start';}
$('dpsel').onchange=dpBands;$('dpch').onchange=()=>nvDraw();$('dpgo').onclick=dpStart;$('dpstop').onclick=()=>{dpWait=0;send('!page 0 0');};setInterval(dpDraw,1000);
// RESONIK R5: Decodes tab: FT8/FT4 decodes with country and map, CW and
// digital text, a waterfall from the radio's decoder page, DX alarm, log
const PFX=[['EP','Iran','IR'],['EQ','Iran','IR'],['A6','UAE','AE'],['A4','Oman','OM'],['A7','Qatar','QA'],['A9','Bahrain','BH'],['9K','Kuwait','KW'],['HZ','Saudi Arabia','SA'],['7Z','Saudi Arabia','SA'],['YI','Iraq','IQ'],['4X','Israel','IL'],['4Z','Israel','IL'],['JY','Jordan','JO'],['OD','Lebanon','LB'],['YK','Syria','SY'],['TA','Turkey','TR'],['TC','Turkey','TR'],['YM','Turkey','TR'],['SU','Egypt','EG'],['AP','Pakistan','PK'],['VU','India','IN'],['4S','Sri Lanka','LK'],['YA','Afghanistan','AF'],['EX','Kyrgyzstan','KG'],['EY','Tajikistan','TJ'],['EZ','Turkmenistan','TM'],['UK','Uzbekistan','UZ'],['UN','Kazakhstan','KZ'],['4L','Georgia','GE'],['EK','Armenia','AM'],['4J','Azerbaijan','AZ'],['4K','Azerbaijan','AZ'],
['UA9','Asiatic Russia','RU'],['UA0','Asiatic Russia','RU'],['RA9','Asiatic Russia','RU'],['RA0','Asiatic Russia','RU'],['R9','Asiatic Russia','RU'],['R0','Asiatic Russia','RU'],['UA','Russia','RU'],['RA','Russia','RU'],['RU','Russia','RU'],['RV','Russia','RU'],['RW','Russia','RU'],['RX','Russia','RU'],['RZ','Russia','RU'],['R','Russia','RU'],['UR','Ukraine','UA'],['UT','Ukraine','UA'],['US','Ukraine','UA'],['UX','Ukraine','UA'],['UY','Ukraine','UA'],['UZ','Ukraine','UA'],['EU','Belarus','BY'],['EW','Belarus','BY'],['ER','Moldova','MD'],
['SP','Poland','PL'],['SQ','Poland','PL'],['SN','Poland','PL'],['OK','Czechia','CZ'],['OL','Czechia','CZ'],['OM','Slovakia','SK'],['HA','Hungary','HU'],['HG','Hungary','HU'],['YO','Romania','RO'],['YP','Romania','RO'],['LZ','Bulgaria','BG'],['SV','Greece','GR'],['SX','Greece','GR'],['5B','Cyprus','CY'],['C4','Cyprus','CY'],['9A','Croatia','HR'],['S5','Slovenia','SI'],['E7','Bosnia','BA'],['YU','Serbia','RS'],['YT','Serbia','RS'],['4O','Montenegro','ME'],['Z3','North Macedonia','MK'],['ZA','Albania','AL'],
['I','Italy','IT'],['IS0','Sardinia','IT'],['IT9','Sicily','IT'],['9H','Malta','MT'],['HB0','Liechtenstein','LI'],['HB','Switzerland','CH'],['OE','Austria','AT'],['DL','Germany','DE'],['DK','Germany','DE'],['DJ','Germany','DE'],['DF','Germany','DE'],['DG','Germany','DE'],['DH','Germany','DE'],['DB','Germany','DE'],['DC','Germany','DE'],['DD','Germany','DE'],['DM','Germany','DE'],['DO','Germany','DE'],['DA','Germany','DE'],['F','France','FR'],['TM','France','FR'],['ON','Belgium','BE'],['OO','Belgium','BE'],['OT','Belgium','BE'],['PA','Netherlands','NL'],['PB','Netherlands','NL'],['PD','Netherlands','NL'],['PE','Netherlands','NL'],['PH','Netherlands','NL'],['LX','Luxembourg','LU'],
['G','England','GB'],['M','England','GB'],['2E','England','GB'],['GW','Wales','GB'],['MW','Wales','GB'],['GM','Scotland','GB'],['MM','Scotland','GB'],['GI','Northern Ireland','GB'],['MI','Northern Ireland','GB'],['EI','Ireland','IE'],['EJ','Ireland','IE'],['EA8','Canary Islands','ES'],['EA6','Balearic Islands','ES'],['EA','Spain','ES'],['EB','Spain','ES'],['EC','Spain','ES'],['ED','Spain','ES'],['EE','Spain','ES'],['CT3','Madeira','PT'],['CU','Azores','PT'],['CT','Portugal','PT'],['CS','Portugal','PT'],
['OH','Finland','FI'],['OG','Finland','FI'],['SM','Sweden','SE'],['SA','Sweden','SE'],['SE','Sweden','SE'],['SK','Sweden','SE'],['LA','Norway','NO'],['LB','Norway','NO'],['OZ','Denmark','DK'],['OU','Denmark','DK'],['OX','Greenland','GL'],['TF','Iceland','IS'],['ES','Estonia','EE'],['YL','Latvia','LV'],['LY','Lithuania','LT'],
['K','USA','US'],['W','USA','US'],['N','USA','US'],['AA','USA','US'],['AB','USA','US'],['AC','USA','US'],['AD','USA','US'],['AE','USA','US'],['AF','USA','US'],['AG','USA','US'],['AI','USA','US'],['AJ','USA','US'],['AK','USA','US'],['KH6','Hawaii','US'],['KL','Alaska','US'],['KP4','Puerto Rico','PR'],['VE','Canada','CA'],['VA','Canada','CA'],['VO','Canada','CA'],['VY','Canada','CA'],['XE','Mexico','MX'],['XF','Mexico','MX'],
['PY','Brazil','BR'],['PP','Brazil','BR'],['PQ','Brazil','BR'],['PR','Brazil','BR'],['PS','Brazil','BR'],['PT','Brazil','BR'],['PU','Brazil','BR'],['LU','Argentina','AR'],['LW','Argentina','AR'],['CE','Chile','CL'],['CX','Uruguay','UY'],['ZP','Paraguay','PY'],['OA','Peru','PE'],['HK','Colombia','CO'],['YV','Venezuela','VE'],['HC','Ecuador','EC'],['CP','Bolivia','BO'],['TI','Costa Rica','CR'],['HP','Panama','PA'],['CO','Cuba','CU'],['CM','Cuba','CU'],['HI','Dominican Rep.','DO'],
['JA','Japan','JP'],['JE','Japan','JP'],['JF','Japan','JP'],['JG','Japan','JP'],['JH','Japan','JP'],['JI','Japan','JP'],['JJ','Japan','JP'],['JK','Japan','JP'],['JL','Japan','JP'],['JM','Japan','JP'],['JN','Japan','JP'],['JO','Japan','JP'],['JP','Japan','JP'],['JQ','Japan','JP'],['JR','Japan','JP'],['JS','Japan','JP'],['7J','Japan','JP'],['7K','Japan','JP'],['7L','Japan','JP'],['7M','Japan','JP'],['7N','Japan','JP'],['8J','Japan','JP'],['HL','South Korea','KR'],['DS','South Korea','KR'],['6K','South Korea','KR'],['BV','Taiwan','TW'],['BY','China','CN'],['BG','China','CN'],['BH','China','CN'],['BD','China','CN'],['BA','China','CN'],['BI','China','CN'],['VR','Hong Kong','HK'],['XX9','Macao','MO'],['HS','Thailand','TH'],['E2','Thailand','TH'],['9M','Malaysia','MY'],['9V','Singapore','SG'],['YB','Indonesia','ID'],['YC','Indonesia','ID'],['YD','Indonesia','ID'],['YE','Indonesia','ID'],['YF','Indonesia','ID'],['YG','Indonesia','ID'],['YH','Indonesia','ID'],['PK','Indonesia','ID'],['PL','Indonesia','ID'],['PM','Indonesia','ID'],['PN','Indonesia','ID'],['PO','Indonesia','ID'],['7A','Indonesia','ID'],['7B','Indonesia','ID'],['7C','Indonesia','ID'],['7D','Indonesia','ID'],['7E','Indonesia','ID'],['7F','Indonesia','ID'],['7G','Indonesia','ID'],['7H','Indonesia','ID'],['7I','Indonesia','ID'],['8A','Indonesia','ID'],['8B','Indonesia','ID'],['8C','Indonesia','ID'],['8D','Indonesia','ID'],['8E','Indonesia','ID'],['8F','Indonesia','ID'],['8G','Indonesia','ID'],['8H','Indonesia','ID'],['8I','Indonesia','ID'],['DU','Philippines','PH'],['DV','Philippines','PH'],['DW','Philippines','PH'],['XV','Vietnam','VN'],['3W','Vietnam','VN'],['XU','Cambodia','KH'],['S2','Bangladesh','BD'],['9N','Nepal','NP'],
['VK','Australia','AU'],['ZL','New Zealand','NZ'],['ZS','South Africa','ZA'],['ZR','South Africa','ZA'],['ZU','South Africa','ZA'],['5Z','Kenya','KE'],['5H','Tanzania','TZ'],['5X','Uganda','UG'],['9J','Zambia','ZM'],['Z2','Zimbabwe','ZW'],['V5','Namibia','NA'],['A2','Botswana','BW'],['7Q','Malawi','MW'],['C9','Mozambique','MZ'],['5R','Madagascar','MG'],['3B8','Mauritius','MU'],['FR','Reunion','RE'],['ET','Ethiopia','ET'],['ST','Sudan','SD'],['5A','Libya','LY'],['3V','Tunisia','TN'],['7X','Algeria','DZ'],['CN','Morocco','MA'],['6W','Senegal','SN'],['9G','Ghana','GH'],['5N','Nigeria','NG'],['TJ','Cameroon','CM'],['D2','Angola','AO'],['9Q','DR Congo','CD']];
const FLAG=c=>c?String.fromCodePoint(...[...c].map(x=>127397+x.charCodeAt(0))):'';
function country(call){if(!call)return null;call=call.replace(/[<>]/g,'');let base=call;const p=call.split('/');
 if(p.length>1){const longest=p.reduce((x,y)=>x.length>=y.length?x:y);const pre=p.find(x=>x!==longest&&x.length<=4&&!/^(P|M|MM|AM|QRP|A|\d)$/.test(x));base=pre||longest;}
 let best=null;for(const e of PFX)if(base.startsWith(e[0])&&(!best||e[0].length>best[0].length))best=e;return best;}
function grid2ll(g){if(!/^[A-R]{2}\d{2}/i.test(g))return null;g=g.toUpperCase();let lon=(g.charCodeAt(0)-65)*20-180+(+g[2])*2+1,lat=(g.charCodeAt(1)-65)*10-90+(+g[3])+0.5;return[lat,lon];}
function parseMsg(t){const w=t.trim().split(/\s+/);let grid=null,call=null;const last=w[w.length-1];if(/^[A-R]{2}\d{2}$/.test(last)&&last!=='RR73')grid=last;
 if(w[0]==='CQ'){call=grid?w[w.length-2]:w[w.length-1];if(/^(DX|POTA|SOTA|NA|EU|AS|AF|OC|SA|TEST)$/.test(call))call=null;}else if(w.length>=2)call=w[1];
 return{call,grid};}
const DLOG=[];let dmapReady=false,dSlot=0;
// R6: the decodes survive a reload of the page (a screenshot, the Status page) for this browser tab
// R6: where to put a station on the map: the locator it sent (now or earlier), or else its country (approximate)
const GRIDS={};let ISO2ITU=null;
// Capitals of countries the broadcasters' table does not have
const XGEO={KH:[11.6,104.9],CR:[9.9,-84.1],CD:[-4.3,15.3],DO:[18.5,-69.9],GL:[64.2,-51.7],LI:[47.1,9.5],MO:[22.2,113.5],MW:[-14,33.8],ME:[42.4,19.3],MK:[42,21.4],PA:[9,-79.5],ZA:[-25.7,28.2],LK:[6.9,79.9]};
function dWhere(tr){const call=tr.cells[3].textContent,gr=tr.dataset.g||GRIDS[call];if(gr){const ll=grid2ll(gr);if(ll)return{ll,gr,ex:true};}
 if(!ISO2ITU){ISO2ITU={};for(const k in ITU)if(!ISO2ITU[ITU[k]])ISO2ITU[ITU[k]]=k;}const it=ISO2ITU[tr.dataset.c],ll=it&&ITUGEO[it]||XGEO[tr.dataset.c];return ll?{ll,gr:'',ex:false}:null;}
function dRow(row,grid,al){const tr=document.createElement('tr');if(al)tr.style.background='#5b1d2b';const c=country(row[3]);if(grid&&row[3])GRIDS[row[3]]=grid;if(c)tr.dataset.c=c[2];
 tr.innerHTML='<td>'+row[0]+'</td><td>'+row[1]+'</td><td>'+row[2]+'</td><td><b>'+row[3]+'</b></td><td>'+(c?FLAG(c[2])+' '+c[1]:row[4])+'</td><td class="km" style="white-space:nowrap;color:var(--muted)"></td><td>'+String(row[5]).replace(/</g,'&lt;')+'</td>';
 if(grid)tr.dataset.g=grid;return tr;}
// R6: distance and direction from My locator to the locator a station sends
function dKm(){const q=grid2ll(($('dqth').value||'').toUpperCase());const tb=$('dtab').tBodies[0];
 for(const tr of tb.rows){const c=tr.querySelector('.km');if(!c)continue;const w=dWhere(tr),p=w&&w.ll;
  if(!q||!p){c.textContent='';continue;}c.title=w.ex?'From the locator '+w.gr:'Approximate: to the capital of the country';const r=Math.PI/180,dl=(p[1]-q[1])*r;
  const b=Math.atan2(Math.sin(dl)*Math.cos(p[0]*r),Math.cos(q[0]*r)*Math.sin(p[0]*r)-Math.sin(q[0]*r)*Math.cos(p[0]*r)*Math.cos(dl))/r;
  c.textContent=(w.ex?'':'~')+Math.round(gcKm(q,p)).toLocaleString('en-US')+' km '+Math.round((b+360)%360)+'\u00b0';}}
function dKeep(){try{sessionStorage.setItem('dlog',JSON.stringify(DLOG.slice(0,200)));}catch(e){}}
function dRestore(){try{const a=JSON.parse(sessionStorage.getItem('dlog')||'[]');const tb=$('dtab').tBodies[0];
 a.forEach(r=>{DLOG.push(r);tb.appendChild(dRow(r,parseMsg(String(r[5])).grid,false));});}catch(e){}}
function dInit(){if(dmapReady)return;dmapReady=true;const src=$('map');if(src){const cl=src.cloneNode(true);const st=cl.querySelector('#mstn');if(st)st.remove();const gr=cl.querySelector('#mgrid');if(gr){gr.removeAttribute('id');gr.setAttribute('stroke','#0e3a48');}
  const land=cl.querySelector('.land');if(land)land.setAttribute('fill','#1d4a5c');$('dmap').innerHTML=cl.innerHTML;}
 const g=document.createElementNS('http://www.w3.org/2000/svg','g');g.id='dpts';$('dmap').appendChild(g);
 try{$('dqth').value=localStorage.getItem('dqth')||'';$('dalarm').value=localStorage.getItem('dalarm')||'';}catch(e){}
 $('dqth').onchange=()=>{const v=$('dqth').value.trim();try{localStorage.setItem('dqth',v.toUpperCase());}catch(e){}if(!v||/^[A-Ra-r]{2}[0-9]{2}([A-Xa-x]{2})?$/.test(v))send('!qth '+v);dDraw();};
 $('dalarm').onchange=()=>{try{localStorage.setItem('dalarm',$('dalarm').value);}catch(e){}};
 $('dsave').onclick=()=>{const t=DLOG.map(r=>r.join('\t')).join('\n');const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([t],{type:'text/plain'}));a.download='resonik-decodes-'+new Date().toISOString().slice(0,10)+'.txt';a.click();};
 $('dclr').onclick=()=>{DLOG.length=0;dKeep();$('dtab').tBodies[0].innerHTML='';dDraw();};
 $('dasave').onclick=()=>{const a=document.createElement('a');a.href='/digi.wav';a.download='resonik-digital.wav';a.click();};
 $('dtsave').onclick=()=>{const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([DT.t.replace(/\n/g,'\r\n')],{type:'text/plain'}));a.download='resonik-text-'+new Date().toISOString().slice(0,10)+'.txt';a.click();};
 $('dtclr').onclick=()=>{DT.t='';dtShow();};
 try{$('nvord').value=localStorage.getItem('nvord')||'t';$('nvrng').value=localStorage.getItem('nvrng')||($('dqth').value?'3000':'0');}catch(e){}
 $('nvord').onchange=()=>{try{localStorage.setItem('nvord',$('nvord').value);}catch(e){}nvDraw();};
 $('nvrng').onchange=()=>{try{localStorage.setItem('nvrng',$('nvrng').value);}catch(e){}nvDraw();};
 $('nvmore').onclick=()=>{nvAll=!nvAll;nvDraw();};$('nvtab').tBodies[0].onclick=()=>dpStart();
 $('dqth').addEventListener('change',nvDraw);setInterval(nvDraw,20000);nvDraw();dRestore();dDraw();}
function dBeep(){try{const c=new (window.AudioContext||window.webkitAudioContext)(),o=c.createOscillator(),g=c.createGain();o.frequency.value=880;o.connect(g);g.connect(c.destination);g.gain.value=0.2;o.start();o.stop(c.currentTime+0.4);}catch(e){}}
function dAlarm(call,ctry){const a=($('dalarm').value||'').trim().toUpperCase();if(!a)return false;return a.split(/[ ,]+/).some(x=>x&&((call&&call.toUpperCase().startsWith(x))||(ctry&&ctry.toUpperCase()===x)));}
// R6: each decoder shows what it needs: FT8/FT4/FT2 the map and the list of stations, SSTV its picture
// (with a note while it waits), the text modes their text (Mohammad, 2 Dec: SSTV showed FT8's map)
let DLAY='';function dLayout(m){m=m||'';const k=/^FT/.test(m)?'ft':/SSTV/.test(m)?'sstv':/WEFAX/.test(m)?'fax':'txt';if(k===DLAY)return;DLAY=k;
 const show=(id,on)=>{const e=$(id);if(e)e.style.display=on?'':'none';};const tb=$('dtab');
 show('dmap',k==='ft');show('dtxt',k==='txt');   // R6: CW text gone on FT8 (Mohammad, 2 Dec)
 if(tb&&tb.parentElement)tb.parentElement.style.display=k==='ft'?'':'none';
 if(k==='sstv'){show('dsv',true);if(svLast<0){$('dsvm').textContent='SSTV: waiting for a picture';$('dsvl').textContent='the sender\u2019s VIS code starts it';}}else show('dsv',false);
 if(k!=='fax'){show('dfax',false);show('dfaxsave',false);}}
function dDecodes(d){dInit();dLayout(d.m||'FT8');DGC=null;$('dmode').textContent=d.m+' · '+d.r.length+' decoded'+(d.k?' · '+d.k+' kHz audio':'');const utc=new Date().toISOString().substr(11,8);let ring=false;const tb=$('dtab').tBodies[0];
 d.r.forEach(r=>{const p=parseMsg(r[2]),c=country(p.call);const row=[utc,d.m,r[0],p.call||'',c?c[1]:'',r[2]];DLOG.unshift(row);if(DLOG.length>500)DLOG.pop();
  const al=dAlarm(p.call,c&&c[1]);if(al)ring=true;tb.insertBefore(dRow(row,p.grid,al),tb.firstChild);});
 while(tb.rows.length>200)tb.deleteRow(-1);dKeep();if(ring)dBeep();dDraw();}
function dDraw(){const g=$('dpts');if(!g)return;dKm();const q=grid2ll(($('dqth').value||'').toUpperCase());let h='',seen={};
 const P=([la,lo])=>[(lo+180)*2,(90-la)*2];
 // The newest station on top in yellow; stations without a locator at their country's capital, hollow and dashed
 const rows=[...$('dtab').tBodies[0].rows].slice(0,60);let top='';
 rows.forEach((tr,i)=>{const call=tr.cells[3].textContent;if(!call||seen[call])return;seen[call]=1;const w=dWhere(tr);if(!w)return;const [x,y]=P(w.ll),nw=i===0;
  if(q){const [qx,qy]=P(q);h+='<line x1="'+qx+'" y1="'+qy+'" x2="'+x+'" y2="'+y+'" stroke="'+(nw?'#FFD167':'#108AB1')+'" stroke-width="'+(nw?1.6:1)+'" opacity="'+(nw?.95:.55)+'"'+(w.ex?'':' stroke-dasharray="3 3"')+'/>';}
  const dot='<circle cx="'+x+'" cy="'+y+'" r="'+(nw?5:4)+'" '+(w.ex?'fill="'+(nw?'#FFD167':'#06D7A0')+'"':'fill="none" stroke="'+(nw?'#FFD167':'#06D7A0')+'" stroke-width="1.5"')+'><title>'+call+(w.ex?' '+w.gr:' (country, approximate)')+'</title></circle>';
  if(nw)top=dot;else h+=dot;});
 h+=top;
 if(q){const [qx,qy]=P(q);h+='<circle cx="'+qx+'" cy="'+qy+'" r="5" fill="#F04770"/>';}g.innerHTML=h;}
// The whole decoded text (RTTY, NAVTEX, PSK31): the radio keeps it with its
// line breaks, and the page asks for what it has not got yet
let DT={n:0,t:'',ask:0},DGC=null;
function dtAsk(){DT.ask=Date.now();send('!dtext '+DT.n);}
function dtMore(g){if(g.n<DT.n)DT.n=0;
 if(g.e>DT.n){if(g.o>DT.n&&DT.t)DT.t+='\n[...]\n';DT.t+=g.t.slice(g.o<DT.n?DT.n-g.o:0);DT.n=g.e;if(DT.t.length>200000)DT.t=DT.t.slice(-150000);dtShow();}
 if(g.n>DT.n)dtAsk();else DT.ask=0;}
function dtShow(){const e=$('dlog');if(!e)return;const stick=!e.dataset.s||e.scrollTop+e.clientHeight>=e.scrollHeight-8;e.style.display=DT.t?'block':'none';$('dlogb').style.display=DT.t?'':'none';e.textContent=DT.t;
 if(stick){e.scrollTop=e.scrollHeight;e.dataset.s='1';}if(DT.t)$('dtxt').textContent='';}
// NAVTEX timetable. A station's turn comes from its letter: A at 00:00 UTC,
// B at 00:10 ... X at 03:50, ten minutes, every four hours.
// The table is written by tools/navtex_table.py from tools/navtex-stations.txt
const NVD='0,1,D,Torshavn,Faroe Islands,620,-68;0,1,E,Niton,England,506,-12;0,1,F,Tallinn,Estonia,594,244;0,1,G,Cullercoats,England,551,-14;0,1,H,Bjuroklubb,Sweden,644,216;0,1,I,Grimeton,Sweden,571,124;0,1,J,Gislovshammar,Sweden,555,143;0,1,K,Niton,England,506,-12;0,1,L,Rogaland,Norway,586,56;0,1,M,Jeloya,Norway,594,106;0,1,N,Orlandet,Norway,636,95;0,1,O,Portpatrick,Scotland,548,-51;0,1,P,Den Helder,Netherlands,529,47;0,1,Q,Malin Head,Ireland,554,-73;0,1,R,Saudanes,Iceland,662,-190;0,1,S,Pinneberg,Germany,537,98;0,1,T,Oostende,Belgium,512,28;0,1,V,Oostende,Belgium,512,28;0,1,W,Valentia,Ireland,519,-104;0,1,X,Grindavik,Iceland,638,-224;1,1,A,Malin Head,Ireland,554,-73;1,1,B,Oostende,Belgium,512,28;1,1,C,Portpatrick,Scotland,548,-51;1,1,E,Saudanes,Iceland,662,-190;1,1,I,Niton,England,506,-12;1,1,K,Grindavik,Iceland,638,-224;1,1,L,Pinneberg,Germany,537,98;1,1,T,Niton,England,506,-12;1,1,U,Cullercoats,England,551,-14;0,2,A,Corsen,France,485,-50;0,2,D,Coruna,Spain,434,-84;0,2,F,Sao Miguel,Azores,378,-256;0,2,G,Tarifa,Spain,360,-56;0,2,I,Las Palmas,Canary Islands,284,-163;0,2,P,Porto Santo,Madeira,331,-163;0,2,R,Penalva,Portugal,386,-90;1,2,A,Las Palmas,Canary Islands,284,-163;1,2,E,Corsen,France,485,-50;1,2,G,Penalva,Portugal,386,-90;1,2,J,Sao Miguel,Azores,378,-256;1,2,M,Porto Santo,Madeira,331,-163;1,2,P,Sao Vicente,Cape Verde,168,-250;1,2,T,Tarifa,Spain,360,-56;1,2,W,Coruna,Spain,434,-84;0,3,A,Novorossiysk,Russia,446,380;0,3,B,Ain Taya,Algeria,368,32;0,3,C,Odesa,Ukraine,464,307;0,3,D,Istanbul,Turkey,411,290;0,3,E,Samsun,Turkey,414,362;0,3,F,Antalya,Turkey,362,304;0,3,G,Berdiansk,Ukraine,466,368;0,3,G,Fereydoon Kenar,Iran,367,526;0,3,H,Iraklio,Greece,353,257;0,3,I,Izmir,Turkey,383,263;0,3,J,Varna,Bulgaria,431,278;0,3,K,Kerkyra,Greece,396,199;0,3,L,Limnos,Greece,399,252;0,3,M,Cyprus,Cyprus,347,326;0,3,N,Alexandria,Egypt,312,299;0,3,O,Malta,Malta,358,145;0,3,P,Haifa,Israel,329,351;0,3,Q,Split,Croatia,432,164;0,3,R,La Maddalena,Italy,412,94;0,3,R,Baku,Azerbaijan,403,506;0,3,U,Mondolfo,Italy,437,131;0,3,V,Sellia Marina,Italy,389,167;0,3,W,La Garde,France,431,60;0,3,W,Astrakhan,Russia,458,476;0,3,X,Cabo de la Nao,Spain,387,2;1,3,A,Samsun,Turkey,414,362;1,3,B,Istanbul,Turkey,411,290;1,3,C,Izmir,Turkey,383,263;1,3,D,Antalya,Turkey,362,304;1,3,E,Mondolfo,Italy,437,131;1,3,F,Split,Croatia,432,164;1,3,G,Poti,Georgia,421,417;1,3,I,La Maddalena,Italy,412,94;1,3,J,Fereydoon Kenar,Iran,367,526;1,3,K,Ain Taya,Algeria,368,32;1,3,L,Constanta,Romania,441,286;1,3,M,Cabo de la Nao,Spain,387,2;1,3,M,Baku,Azerbaijan,403,506;1,3,N,Piombino,Italy,429,105;1,3,O,Taganrog,Russia,471,383;1,3,P,Kerkyra,Greece,396,199;1,3,Q,Iraklio,Greece,353,257;1,3,R,Limnos,Greece,399,252;1,3,S,La Garde,France,431,60;1,3,U,Berdiansk,Ukraine,466,368;1,3,W,Sellia Marina,Italy,389,167;1,3,X,Odesa,Ukraine,464,307;2,3,M,Istanbul,Turkey,411,290;2,3,S,Iraklio,Greece,353,257;0,4,A,Miami,USA,256,-804;0,4,B,Bermuda,Bermuda,324,-646;0,4,C,Moisie,Canada,502,-661;0,4,C,Santa Marta,Colombia,110,-742;0,4,E,Charleston,USA,328,-800;0,4,F,Boston,USA,417,-705;0,4,G,New Orleans,USA,299,-899;0,4,H,Curacao,Curacao,122,-688;0,4,M,Simiutaq,Greenland,607,-466;0,4,N,Portsmouth,USA,367,-760;0,4,O,Robin Hood Bay,Canada,476,-527;0,4,Q,Port Caledonia,Canada,462,-599;0,4,R,San Juan,Puerto Rico,185,-671;0,4,T,Iqaluit,Canada,637,-685,nMay to December;0,4,U,Chebogue,Canada,437,-661;0,4,W,Nuuk,Greenland,641,-520;0,4,X,Cartwright,Canada,537,-570;1,4,D,Moisie,Canada,502,-661;1,4,J,Port Caledonia,Canada,462,-599;1,4,K,Santa Marta,Colombia,110,-742;1,4,S,Iqaluit,Canada,637,-685,nMay to December;1,4,V,Chebogue,Canada,437,-661,f0335;0,6,M,Ushuaia,Argentina,-548,-683;0,6,N,Rio Gallegos,Argentina,-516,-692;0,6,O,Comodoro Rivadavia,Argentina,-458,-675;0,6,P,Bahia Blanca,Argentina,-389,-621;0,6,Q,Mar del Plata,Argentina,-380,-575;0,6,R,Buenos Aires,Argentina,-355,-582;1,6,A,Ushuaia,Argentina,-548,-683;1,6,B,Rio Gallegos,Argentina,-516,-692;1,6,C,Comodoro Rivadavia,Argentina,-458,-675;1,6,D,Bahia Blanca,Argentina,-389,-621;1,6,E,Mar del Plata,Argentina,-380,-575;1,6,F,Buenos Aires,Argentina,-355,-582;0,7,C,Cape Town,South Africa,-337,187;0,7,I,Port Elizabeth,South Africa,-340,256;0,7,O,Durban,South Africa,-298,308;0,7,U,Cape Columbine,South Africa,-328,178;0,8,C,Mauritius,Mauritius,-202,575;0,8,G,Myeik,Myanmar,124,986;0,8,H,Veraval,India,209,704;0,8,I,Kyaukpyu,Myanmar,193,935;0,8,J,Vengurla,India,158,736;0,8,L,Muttam Point,India,81,773;0,8,O,Porto Novo,India,115,798;0,8,Q,Vakalpudi,India,170,823;0,8,S,Balasore,India,215,869;0,8,T,Mahe,Seychelles,-46,555;0,8,V,Keating Point,India,92,928;1,8,M,Mahe,Seychelles,-46,555;1,8,Q,Yangon,Myanmar,167,963;1,8,R,Myeik,Myanmar,124,986;0,9,A,Bushehr,Iran,290,508;0,9,B,Hamala,Bahrain,262,505;0,9,F,Bandar Abbas,Iran,271,560;0,9,H,Jeddah,Saudi Arabia,206,395;0,9,V,Quseir,Egypt,261,343;0,9,X,Ismailia,Egypt,305,324;1,9,D,Bushehr,Iran,290,508;1,9,I,Bandar Abbas,Iran,271,560;1,9,W,Umm Qasr,Iraq,300,479;2,9,X,Ismailia,Egypt,305,324,t0750/1150;0,11,A,Jayapura,Indonesia,-25,1407;0,11,B,Ambon,Indonesia,-37,1282;0,11,C,Singapore,Singapore,13,1040;0,11,D,Makassar,Indonesia,-51,1195;0,11,D,Pyongyang,North Korea,390,1257;0,11,E,Jakarta,Indonesia,-61,1068;0,11,E,Hamhung,North Korea,398,1277;0,11,F,Phetchaburi,Thailand,130,1000;0,11,G,Naha,Japan,261,1277;0,11,H,Moji,Japan,340,1309;0,11,I,Puerto Princesa,Philippines,97,1187;0,11,I,Yokohama,Japan,352,1399;0,11,J,Manila,Philippines,146,1210;0,11,J,Otaru,Japan,433,1404;0,11,K,Da Nang,Vietnam,160,1082;0,11,K,Kushiro,Japan,430,1444;0,11,L,Hong Kong,Hong Kong,222,1142;0,11,M,Sanya,China,183,1094;0,11,N,Guangzhou,China,232,1135;0,11,O,Fuzhou,China,260,1194;0,11,P,Keelung,Taiwan,251,1217,t0630/1430/2230;0,11,P,Linyuan,Taiwan,225,1204,t0230/1030/1830;0,11,Q,Shanghai,China,311,1215;0,11,R,Dalian,China,388,1215;0,11,S,Sandakan,Malaysia,59,1180;0,11,S,Tianjin,China,390,1174;0,11,T,Miri,Malaysia,44,1140;0,11,U,Penang,Malaysia,54,1004;0,11,V,Jukbyeon,South Korea,370,1294;0,11,W,Byeonsan,South Korea,356,1265;0,11,W,Donsak,Thailand,93,997;0,11,X,Ho Chi Minh City,Vietnam,104,1071;1,11,A,Pyongyang,North Korea,390,1257;1,11,B,Hamhung,North Korea,398,1277;1,11,F,Da Nang,Vietnam,160,1082;1,11,J,Jukbyeon,South Korea,370,1294;1,11,K,Byeonsan,South Korea,356,1265;1,11,M,Hai Phong,Vietnam,208,1067;1,11,O,Donsak,Thailand,93,997;1,11,S,Phetchaburi,Thailand,130,1000;1,11,V,Vung Tau,Vietnam,104,1071;1,11,X,Yenliaoken,Taiwan,239,1216;2,11,C,Nha Trang,Vietnam,122,1092;2,11,G,Guangzhou,China,232,1135;2,11,M,Hai Phong,Vietnam,208,1067;2,11,Q,Shanghai,China,311,1215;2,11,S,Tianjin,China,390,1174;2,11,V,Guam,Guam,135,1448;0,12,C,San Francisco,USA,379,-1227;0,12,D,Prince Rupert,Canada,543,-1304;0,12,H,Tofino,Canada,489,-1255;0,12,J,Kodiak,Alaska,578,-1525;0,12,O,Buenaventura,Colombia,39,-770;0,12,Q,Cambria,USA,355,-1210;0,12,W,Astoria,USA,462,-1240;0,12,X,Kodiak,Alaska,578,-1525;1,12,C,Buenaventura,Colombia,39,-770;0,13,A,Vladivostok,Russia,434,1319;0,13,B,Kholmsk,Russia,470,1420;0,13,C,Petropavlovsk,Russia,532,1584;0,13,D,Magadan,Russia,597,1502;0,13,G,Okhotsk,Russia,594,1432;0,15,A,Antofagasta,Chile,-235,-704;0,15,B,Valparaiso,Chile,-328,-715;0,15,C,Talcahuano,Chile,-366,-731;0,15,D,Puerto Montt,Chile,-418,-729;0,15,E,Punta Arenas,Chile,-529,-709;1,15,G,Antofagasta,Chile,-235,-704;1,15,H,Valparaiso,Chile,-328,-715;1,15,I,Talcahuano,Chile,-366,-731;1,15,J,Puerto Montt,Chile,-418,-729;1,15,K,Punta Arenas,Chile,-529,-709;0,16,S,Paita,Peru,-51,-811;0,16,U,Callao,Peru,-120,-771;0,16,W,Mollendo,Peru,-170,-720;0,18,I,Upernavik,Greenland,728,-562;0,19,A,Svalbard,Norway,780,136;0,19,B,Bodo,Norway,673,144;0,19,C,Vardo,Norway,704,311;0,20,K,Murmansk,Russia,688,330;0,20,L,Arkhangelsk,Russia,648,403;0,20,M,Sabetta,Russia,713,720;0,21,Q,Tiksi,Russia,716,1288,nJuly to October';
const NV=NVD?NVD.split(';').map(r=>{const p=r.split(','),x=p[7]||'',f={c:+p[0],id:p[2],nm:p[3],co:p[4],la:p[5]/10,lo:p[6]/10};
 if(x[0]==='t')f.t=x.slice(1).split('/').map(h=>(+h.slice(0,2))*60+(+h.slice(2)));
 else{const s=x[0]==='f'?(+x.slice(1,3))*60+(+x.slice(3,5)):(p[2].charCodeAt(0)-65)*10;f.t=[0,1,2,3,4,5].map(k=>s+k*240);}
 if(x[0]==='n')f.n=x.slice(1);return f;}):[];
let nvAll=false;
function nvKm(f,q){if(!q)return -1;const R=Math.PI/180,a=Math.sin((f.la-q[0])*R/2)**2+Math.cos(q[0]*R)*Math.cos(f.la*R)*Math.sin((f.lo-q[1])*R/2)**2;return Math.round(12742*Math.asin(Math.sqrt(a)));}
function nvIn(w){w=Math.ceil(w);return w<60?'in '+w+' min':'in '+Math.floor(w/60)+' h '+('0'+w%60).slice(-2);}
function nvDraw(){const b=$('nvb');if(!b||!$('nvord'))return;const on=dpNav();b.style.display=on?'':'none';if(!on)return;
 const sw=(+$('dpch').value||0)>2;$('nvsw').style.display=sw?'':'none';$('nvin').style.display=sw?'none':'';if(sw){$('nvst').textContent='';return;}
 const ch=+$('dpch').value||0,d=new Date(),now=d.getUTCHours()*60+d.getUTCMinutes()+d.getUTCSeconds()/60,q=grid2ll($('dqth').value||''),rng=+$('nvrng').value,near=$('nvord').value==='d'&&q;
 let rows=NV.filter(f=>f.c===ch).map(f=>{let left=0,wait=1e9,at=0;f.t.forEach(s=>{const p=(now-s+1440)%1440;if(p<10)left=10-p;const w=(s-now+1440)%1440;if(w<wait){wait=w;at=s;}});return{f,left,wait,at,km:nvKm(f,q)};});
 $('nvrng').disabled=!q;if(q&&rng)rows=rows.filter(r=>r.km<=rng);
 rows.sort((a,b)=>near?a.km-b.km:((b.left>0)-(a.left>0))||(a.left>0?0:a.wait-b.wait)||a.km-b.km);
 const n=rows.length,hm=m=>('0'+Math.floor(m/60)%24).slice(-2)+':'+('0'+m%60).slice(-2);
 $('nvtab').tBodies[0].innerHTML=(nvAll?rows:rows.slice(0,8)).map(r=>'<tr'+(r.left>0?' class="on"':'')+'><td>'+(r.left>0?'now':hm(r.at))+'</td><td>'+(r.left>0?Math.ceil(r.left)+' min left':nvIn(r.wait))+'</td><td>'+r.f.id+'</td><td>'+esc(r.f.nm)+(r.f.n?' <small>'+esc(r.f.n)+'</small>':'')+'</td><td>'+esc(r.f.co)+'</td><td>'+(r.km>=0?r.km:'')+'</td></tr>').join('')||'<tr><td colspan="6">No station in this range</td></tr>';
 $('nvmore').style.display=n>8?'':'none';$('nvmore').textContent=nvAll?'Show fewer':'Show all '+n;
 $('nvst').textContent=q?n+' station'+(n===1?'':'s'):'Enter My locator below for distances';}
function dText(d){dInit();dLayout(d.m);const cw=d.m==='CW';$('dmode').textContent=d.m+(cw?(d.c?' · '+d.c+' WPM':'')+(d.tn?' · tone '+d.tn+' Hz':''):(d.c?' · '+d.c+' Hz':' · no signal'))+(d.s?' · sync':'')+(d.k?' · '+d.k+' kHz audio':'');
 DGC=cw?(d.tn?{c:d.tn,h:0}:null):!d.c||/WEFAX|SSTV/.test(d.m)?null:{c:d.c,h:/DWD/.test(d.m)?225:/PSK/.test(d.m)?0:85};
 if(d.n!==undefined&&d.n!==DT.n&&Date.now()-DT.ask>1500)dtAsk();
 $('dtxt').textContent=cw||!DT.t?d.t:'';
 const a=($('dalarm').value||'').trim().toUpperCase();if(a&&a.split(/[ ,]+/).some(x=>x&&d.t.toUpperCase().endsWith(x))&&!dText.rang){dText.rang=1;dBeep();setTimeout(()=>dText.rang=0,10000);}}
let SPL=null;
// R6: click or drag on the waterfall to place the tone (CW) or the centre of the tones (RTTY, NAVTEX, PSK31)
// R6: on the CW page a click retunes the radio, once, when the button is let go
function dCw(){return !!(P&&(P.dp===2||(!P.dp&&P.mode==='CW')));}
function dPlace(e){if(!SPL)return;const c=$('dwf'),r=c.getBoundingClientRect(),hz=Math.round(SPL.lo+(e.clientX-r.left)/r.width*(SPL.hi-SPL.lo));
 // R6: with no decoder running the last CW waterfall still tunes: from the frequency it was made on (Mohammad, 2 Dec)
 if(P&&!P.dp){if(P.mode==='CW'&&SPL.f)send('F'+Math.round(SPL.f+hz-SPL.p)+'\n');return;}
 send('!dctr '+hz);if(DGC)DGC.c=hz;}
(()=>{const c=$('dwf');if(!c)return;let down=false;c.style.cursor='crosshair';c.title='Click a signal: CW tunes the radio onto it; RTTY, NAVTEX and PSK31 place the centre of the tones';c.addEventListener('pointerdown',e=>{down=true;c.setPointerCapture(e.pointerId);if(!dCw())dPlace(e);});c.addEventListener('pointermove',e=>{if(down&&!dCw()&&!(e.timeStamp%3))dPlace(e);});c.addEventListener('pointerup',e=>{if(down){down=false;dPlace(e);}});})();
// R6: the waterfall follows the noise: the noise floor is dark, signals bright, in the RESONIK colours,
// with the bins blended across the width and a Hz scale under it (Mohammad, 2 Dec: too grainy)
const WFP=(()=>{const st=[[0,[4,31,41]],[.35,[7,58,75]],[.6,[16,138,177]],[.75,[6,215,160]],[.9,[255,209,103]],[1,[255,255,255]]],L=[];
 for(let k=0;k<256;k++){const t=k/255;let a=0;while(a<st.length-2&&t>st[a+1][0])a++;const [t0,c0]=st[a],[t1,c1]=st[a+1],f=(t-t0)/(t1-t0);L.push(c0.map((c,m)=>Math.round(c+(c1[m]-c)*f)));}return L;})();
let WFL=null,WFX='',WFP0=null;
function dAxis(lo,hi){const k=lo+'-'+hi;if(k===WFX||hi<=lo)return;WFX=k;const step=hi-lo>2500?500:hi-lo>1200?250:100;let h='';
 for(let f=Math.ceil(lo/step)*step;f<=hi;f+=step){const x=(f-lo)/(hi-lo)*100;if(x<3||x>97)continue;h+='<span style="position:absolute;left:'+x+'%;transform:translateX(-50%);top:1px">'+f+'</span>';}$('dwfx').innerHTML=h;}
let WFK='';
function dSpec(s){const c=$('dwf');if(!c)return;SPL={lo:s.lo,hi:s.hi,f:P?P.f:0,p:P&&P.bw==='0.5k'?500:P&&P.bw==='1.0k'?1000:700};if(s.hi>s.lo)dAxis(s.lo,s.hi);const x=c.getContext('2d'),w=c.width,h=c.height;
 // R6: a new decoder (or a new span) starts on a clean waterfall, without the last one's marks (Mohammad, 2 Dec: CW's red line stayed under FT8)
 const k=s.lo+'|'+s.hi;if(k!==WFK){WFK=k;x.clearRect(0,0,w,h);WFL=null;WFP0=null;DGC=null;}const im=x.getImageData(0,0,w,h-1);x.putImageData(im,0,1);
 let v=s.v;const n=v.length;if(!n)return;if(WFP0&&WFP0.length===n)v=v.map((a,i)=>a*.65+WFP0[i]*.35);WFP0=v;   // a little smoothing in time: less speckle
 const so=[...v].sort((a,b)=>a-b),fl=so[Math.floor(n*.5)],tp=so[Math.floor(n*.98)];
 if(!WFL||WFL.n!==n)WFL={f:fl,s:Math.max(12,tp-fl),n};else{WFL.f+=(fl-WFL.f)*.08;WFL.s+=(Math.max(12,(tp-fl)*1.2)-WFL.s)*.05;}
 const row=x.createImageData(w,1),d=row.data;
 for(let p=0;p<w;p++){const q=p*(n-1)/(w-1),a=Math.floor(q),b=Math.min(n-1,a+1),val=v[a]+(v[b]-v[a])*(q-a);
  let t=(val-WFL.f)/WFL.s;t=t<0?0:t>1?1:Math.pow(t,.85);const col=WFP[t*255|0];d[p*4]=col[0];d[p*4+1]=col[1];d[p*4+2]=col[2];d[p*4+3]=255;}
 x.putImageData(row,0,0);
 // The tones the decoder listens to, as on the radio's page
 if(DGC&&s.hi>s.lo){x.fillStyle='#F04770';(DGC.h?[DGC.c-DGC.h,DGC.c+DGC.h]:[DGC.c]).forEach(f=>x.fillRect(Math.round((f-s.lo)/(s.hi-s.lo)*w)-1,0,2,1));}}
// R6: SSTV pictures, a line at a time as hex RGB565
let svImg=null,svLast=-1;
function dSstv(v){const box=$('dsv'),c=$('dsvc');box.style.display='';const x=c.getContext('2d');if(c.height!==v.h){c.height=v.h;svImg=null;}if(!svImg)svImg=x.createImageData(320,1);
 $('dsvm').textContent=(v.r?'Receiving ':'')+v.m;
 v.l.forEach(l=>{const y=l[0],h=l[1];if(y===0&&svLast>0)x.clearRect(0,0,320,c.height);svLast=y;for(let i=0;i<320;i++){const p=parseInt(h.substr(i*4,4),16);svImg.data[i*4]=(p>>11)<<3;svImg.data[i*4+1]=((p>>5)&63)<<2;svImg.data[i*4+2]=(p&31)<<3;svImg.data[i*4+3]=255;}x.putImageData(svImg,0,y);});
 $('dsvl').textContent=(svLast+1)+' / '+v.h+' lines';}
function dFax(rows){const c=$('dfax');c.style.display='';$('dfaxsave').style.display='';const x=c.getContext('2d'),w=c.width,h=c.height,lh=2;
 rows.forEach(r=>{const im=x.getImageData(0,lh,w,h-lh);x.putImageData(im,0,0);const n=r.length;for(let i=0;i<n;i++){const v=r[i];x.fillStyle='rgb('+v+','+v+','+v+')';x.fillRect(Math.floor(i*w/n),h-lh,Math.ceil(w/n),lh);}});}
// R6: the radio's clock, as the radio reports it every 3 seconds (the
// largest of the last few differences: the network only ever delays them).
// The countdown runs on it, so it ends when the radio moves; a clock more
// than 0.7 s off this computer's is shown, with a button to set it
let RCS=[],RCO=0,RCW='';function rnow(){return Date.now()+RCO;}
function rcSet(){send('!clock '+(Date.now()+30));RCS=[];RCO=0;}
function drawBeacons(){if(!document.querySelector('section[data-tab="bcn"].on'))return;
 {const d=RCS.length>=2&&Math.abs(RCO)>=700?(RCO/1000):0,w=d?'The radio\'s clock is '+Math.abs(d).toFixed(1)+' s '+(d<0?'behind':'ahead of')+' this computer, so it reaches each beacon '+(d<0?'late':'early')+'. <button onclick="rcSet()">Set the radio\'s clock from this computer</button>':'';
  if(w!==RCW){RCW=w;const e=$('bckw');e.innerHTML=w;e.style.display=w?'':'none';}}
 {const fi=V&&V.v?V.v[15360]-2:-1,on=fi>=0&&!!BC[fi],e=$('bfolt'),now=Date.now();let t='Not following',hot=false;
  if(on){const u=Math.floor(rnow()/1000),k=(Math.floor((u%180)/10)-fi+18)%18;   // k: which of its five bands, 5.. = silent
   t='Following '+BC[fi][0]+' ('+BC[fi][1]+') \u00b7 '+(k<5?'on '+(BF[k]/1000).toFixed(3)+' MHz now':'back in '+((18-k)*10-u%10)+' s, waiting on 14.100 MHz');}
  else if(bMsg&&now-bMsgT<8000){t=bMsg;hot=true;}
  else if(bWait&&now-bWait<2500)t='Starting\u2026';
  e.textContent=t;e.style.color=hot?'var(--accent)':'';
  $('bstop').disabled=!on;if(on&&document.activeElement!==$('bsel'))$('bsel').value=fi;}
 const utc=Math.floor(rnow()/1000),left=10-utc%10;
 $('bclk').textContent=new Date(utc*1000).toISOString().substr(11,8)+' UTC';
 // Which band is the radio on? Its heard colours are shown
 let onB=false;if(P){const k=BF.findIndex(f=>Math.abs(P.f-f*1000)<=1000);if(k>=0){bSel=k;onB=true;}}
 const onAir={};BF.forEach((f,b)=>onAir[bOn(b,utc)]=b);
 $('bnds').querySelectorAll('button').forEach(x=>{const b=+x.dataset.b,i=bOn(b,utc);x.classList.toggle('on',b===bSel);
  x.querySelector('b').textContent=(BF[b]/1000).toFixed(2)+' MHz';x.querySelector('span').textContent=BC[i][0]+' \u00b7 '+left+' s';});
 $('mstn').querySelectorAll('.stn').forEach(g=>{const i=+g.dataset.i,dot=g.querySelector('.dot'),pl=g.querySelector('.pulse'),h=heard[bSel][i];
  // R6: on a beacon frequency only the beacon heard there now blinks (Mohammad, 2 Dec)
  const b=onAir[i];if(b!==undefined&&(!onB||b===bSel)){pl.style.display='';pl.style.stroke=BCOL[b];}else pl.style.display='none';
  const lv=bLevel(bSel,h);dot.style.fill=!h?'transparent':lv===2?'#06D7A0':lv===1?'#f5c542':'#5b6b72';dot.style.stroke=h?'#06171e':'#dce6ea';
  g.querySelector('title').textContent=BC[i][0]+' '+BC[i][1]+(b!==undefined?' \u2014 on air now, '+(BF[b]/1000).toFixed(2)+' MHz':'')+
   (h?'\nLast slot on '+(BF[bSel]/1000).toFixed(2)+' MHz: SNR '+h.q+' dB, '+h.r+' dB\u00b5V'+(()=>{const r=Object.values(heard[bSel]).map(x=>x.r).sort((a,c)=>a-c);return r.length>=5?' ('+(h.r-r[1])+' dB over the noise)':'';})()+', '+new Date(h.t*1000).toISOString().substr(11,5)+' UTC':'');});}
setInterval(drawBeacons,1000);
// R6: heard well (2), weakly (1) or not (0). The chip's SNR alone missed a
// beacon heard clearly by ear (Mohammad, 2 Dec: 4X6TU on 14.100 not green),
// so the signal over the band's noise also counts: the noise is the quietest
// of the slots heard on that band (with five or more, some beacons are off)
function bLevel(b,h){if(!h)return -1;const r=Object.values(heard[b]).map(x=>x.r).sort((a,c)=>a-c),fl=r.length>=5?r[1]:null,up=fl===null?0:h.r-fl;
 return h.q>=10||up>=10?2:h.q>=3||up>=4?1:0;}
function beaconReport(j){heard[j.b][j.i]={q:j.q,r:j.r,t:j.t};drawBeacons();}
// kHz; on FM a value under 200 is MHz (102.6), as the hint says
// Seek in SSB/CW: the frequency moves on the panel while it searches
function seekShow(f){$('pfq').innerHTML=fmtF(f,P?P.m:1);$('pfq').style.opacity=.6;note('Seeking\u2026');}
// R6: a picture of the radio's screen from any tab, saved as PNG without leaving the page
async function shot(){const b=$('shot');b.disabled=true;try{const r=await fetch('/screenshot.bmp',{cache:'no-store'});
 if(!r.ok)throw new Error((await r.text())||r.status);const bm=await createImageBitmap(await r.blob());const c=document.createElement('canvas');c.width=bm.width*2;c.height=bm.height*2;
 const x=c.getContext('2d');x.imageSmoothingEnabled=false;x.drawImage(bm,0,0,c.width,c.height);const png=await new Promise(f=>c.toBlob(f,'image/png'));
 const a=document.createElement('a');a.href=URL.createObjectURL(png);a.download='resonik-screen-'+new Date().toISOString().slice(0,19).replace(/[T:]/g,'-')+'.png';a.click();note('Screenshot saved');}
 catch(e){note('Screenshot failed: '+(e.message||e));}b.disabled=false;}
(()=>{const b=$('oaload');if(b)b.onclick=()=>{b.disabled=true;send('!eibiload');setTimeout(()=>b.disabled=false,60000);};})();
let noteT=0;function note(t){if(/^EiBi: schedule loaded/.test(t)){const b=$('oaload');if(b)b.disabled=false;setTimeout(oaAsk,500);}if(/^EiBi: loading failed|^EiBi: the radio|^EiBi: close/.test(t)){const b=$('oaload');if(b)b.disabled=false;}const n=$('note');n.textContent=t;n.style.display='block';clearTimeout(noteT);if(/eacon/.test(t))bSay(t);if(/^Decoder:/.test(t)){dpMsg=t.slice(9);dpMsgT=Date.now();dpDraw();}
 if(!/Seeking/.test(t)){$('pfq').style.opacity='';if(P)$('pfq').innerHTML=fmtF(P.f,P.m);noteT=setTimeout(()=>n.style.display='none',5000);}}
function tune(){const v=parseFloat(document.getElementById('f').value.replace(',','.'));
 if(v>0)send('F'+Math.round(P&&P.m===0&&v<200?v*1e6:v*1000)+'\n');}
document.getElementById('go').onclick=tune;
function dTune(){const v=parseFloat($('dtin').value.replace(',','.'));if(v>0)send('F'+Math.round(v*1000)+'\n');}
$('dtgo').onclick=dTune;$('dtin').addEventListener('keydown',e=>{if(e.key==='Enter')dTune();});
document.getElementById('f').addEventListener('keydown',e=>{if(e.key==='Enter')tune();});
// Audio: 8 kHz samples scheduled with a small buffer
let ac=null,next=0,listening=false,gain=null,gaps=0,gapMs=0,reserve=0.35,lastS=0;
// mu-law to 16-bit
const ulaw=new Int16Array(256);for(let i=0;i<256;i++){const u=~i&255,s=u&128,e=(u>>4)&7,m=u&15;
 let v=((m<<3)+0x84)<<e;v-=0x84;ulaw[i]=s?-v:v;}
document.getElementById('au').onclick=function(){
 listening=!listening;this.textContent=listening?'\u{1F507} Stop listening':'\u{1F50A} Listen (experimental)';
 if(listening&&!ac){ac=new(window.AudioContext||window.webkitAudioContext)();gain=ac.createGain();gain.gain.value=1;
  // Filters before the level: a low cut for hum and rumble, and a steep
  // high cut (two stages) for the ADC hiss above the voice band
  hp=ac.createBiquadFilter();hp.type='highpass';hp.frequency.value=180;
  lp1=ac.createBiquadFilter();lp1.type='lowpass';lp2=ac.createBiquadFilter();lp2.type='lowpass';
  hp.connect(lp1);lp1.connect(lp2);lp2.connect(gain);gain.connect(ac.destination);setHiss();}
 if(ac)ac.resume();send(listening?'!audio1':'!audio0');send('!mute'+(listening?document.getElementById('sil').value:'0'));next=0;};
document.getElementById('sil').onchange=function(){if(listening)send('!mute'+this.value);};
function play(s){if(!listening||!ac)return;
 // Safari does not accept 8 kHz buffers: resample to the device rate
 // (linear, carrying the last sample over so packets join smoothly)
 const r=ac.sampleRate/8000,len=Math.floor(s.length*r),buf=ac.createBuffer(1,len,ac.sampleRate),ch=buf.getChannelData(0);
 let peak=0;
 for(let i=0;i<len;i++){const x=i/r,k=Math.floor(x),f=x-k,a=k?s[k-1]:lastS,b=s[Math.min(k,s.length-1)];
  const v=(a+(b-a)*f)/32768;ch[i]=v;const m=Math.abs(v);if(m>peak)peak=m;}
 lastS=s[s.length-1];
 if(quiet)gain.gain.value=0;
 else if(gain.gain.value===0)gain.gain.value=1;
 // Boost at most 10 times: more only made the hiss louder
 if(!quiet&&peak>0.003)gain.gain.value=Math.min(10,Math.max(0.5,gain.gain.value*0.9+0.1*(0.5/peak)));
 const src=ac.createBufferSource();src.buffer=buf;src.connect(hp);
 const t=ac.currentTime;
 // Ran dry: the sound stopped until this packet (a gap you hear)
 // After a gap keep a bigger reserve (up to 1 s)
 if(next<t+0.02){if(next>0){gaps++;gapMs+=Math.round((t+reserve-next)*1000);reserve=Math.min(1,reserve+0.15);}next=t+reserve;}
 else if(next>t+2)next=t+reserve;
 src.start(next);next+=buf.duration;}
let hp=null,lp1=null,lp2=null;
function setHiss(){if(!lp1)return;const f=+document.getElementById('hf').value||3990;
 lp1.frequency.value=f;lp2.frequency.value=f;}
document.getElementById('hf').onchange=setHiss;
let quiet=false,emptyS=0;
function status(j){
 // No input on GPIO11 (V4B with headphones plugged in: the speaker line is
 // cut): play silence instead of the ADC noise turned up 40 times. Not
 // while the radio tests switching its amplifier off (silent for 2 s on
 // purpose, test 10c mistook that for headphones), and only after 3 s
 emptyS=(j.audio&&j.level<2&&j.spk!=='testing')?emptyS+1:0;
 quiet=emptyS>=3;
 if(quiet&&gain)gain.gain.value=0;
 if(quiet){ai.innerHTML='<b>No audio on GPIO11</b> (level '+j.level+') &middot; headphones plugged into the radio? On the V4B they cut the line the web audio comes from. '+
  'Unplug them; to keep the radio quieter use &ldquo;Radio speaker while listening&rdquo;.';return;}
 if(!j.audio){ai.innerHTML='Audio off'+(j.level<2?' &middot; <b>no audio on GPIO11 (V4B board needed)</b>':'');return;}
 ai.innerHTML='<b>Streaming</b> 8 kHz &middot; level '+j.level+' &middot; '+j.cpu+' MHz &middot; speaker '+
  ({on:'on',testing:'testing\u2026',off:'off',quiet:'quieter'}[j.spk]||j.spk)+'<br>'+
  'Radio: ADC failed '+j.adcErrors+', dropped '+j.late+', filled in '+j.caughtUp+', ring overrun '+j.overrun+
  ', read '+j.readUs+'/'+j.readMax+' &micro;s<br>'+
  'Network: busy '+j.waits+'<br>Browser: gaps '+gaps+' ('+gapMs+' ms)';}
// R5: the Decodes map and its fields are set up with the page. They were
// set up by the first decode, so the tab had an empty space where the map
// belongs until a decoder had heard something (Mohammad, 21 Nov: no map).
try{dInit();}catch(e){}
connect();
</script></body></html>)HTML";


#endif // PAGE_CONTROL_H
