// Webinterface (stored in flash, served as is; data comes from /api/...)
// Design follows Apple's Human Interface Guidelines: system font, inset grouped
// lists, system colors, automatic light/dark mode.
// Station search uses the public directory radio-browser.info - the request is
// made by the browser (phone/PC), not by the radio.
const char SENDER_page[] PROGMEM = R"=====(<!DOCTYPE html>
<html lang="de">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="color-scheme" content="light dark">
<meta name="apple-mobile-web-app-capable" content="yes">
<title>Webradio</title>
<style>
:root{--bg:#f2f2f7;--card:#fff;--fill:rgba(118,118,128,.12);--label:#000;--sec:rgba(60,60,67,.6);--sep:rgba(60,60,67,.29);--tint:#007aff;--red:#ff3b30}
@media(prefers-color-scheme:dark){:root{--bg:#000;--card:#1c1c1e;--fill:rgba(118,118,128,.24);--label:#fff;--sec:rgba(235,235,245,.6);--sep:rgba(84,84,88,.65);--tint:#0a84ff;--red:#ff453a}}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
body{margin:0;background:var(--bg);color:var(--label);font:17px/1.29 -apple-system,BlinkMacSystemFont,"SF Pro Text","Helvetica Neue",Helvetica,Arial,sans-serif;-webkit-font-smoothing:antialiased}
main{max-width:640px;margin:0 auto;padding:max(8px,env(safe-area-inset-top)) 16px 40px}
.nav{display:flex;justify-content:flex-end;gap:18px;min-height:44px;align-items:center}
.tb{border:0;background:none;color:var(--tint);font:inherit;padding:8px 0;cursor:pointer;display:flex;align-items:center}
.tb svg{width:24px;height:24px}
.tb.b{font-weight:600}
h1{font-size:34px;line-height:41px;font-weight:700;letter-spacing:.01em;margin:4px 4px 12px}
.now{background:var(--card);border-radius:12px;padding:16px;display:flex;gap:14px;align-items:center}
.art{flex:none;width:60px;height:60px;border-radius:10px;background:linear-gradient(145deg,var(--tint),#5e5ce6);display:flex;align-items:flex-end;justify-content:center;gap:4px;padding-bottom:16px}
.art i{width:5px;border-radius:3px;background:#fff;height:12px;animation:eq 1s ease-in-out infinite alternate}
.art i:nth-child(2){animation-delay:-.4s}.art i:nth-child(3){animation-delay:-.7s}.art i:nth-child(4){animation-delay:-.2s}
.now.err .art{background:var(--sec)}.now.err .art i{animation:none;height:6px}
@keyframes eq{to{height:28px}}
@media(prefers-reduced-motion:reduce){.art i{animation:none;height:20px}}
.now b{display:block;font-size:20px;line-height:25px;font-weight:600}
.now span{color:var(--sec);font-size:15px;line-height:20px;margin-top:2px;overflow:hidden;display:-webkit-box;-webkit-line-clamp:2;-webkit-box-orient:vertical}
.now.err span{color:var(--red)}
h2{font-size:13px;line-height:18px;font-weight:400;color:var(--sec);margin:28px 16px 7px}
ul{list-style:none;margin:0;padding:0;background:var(--card);border-radius:12px}
ul>li:first-child{border-radius:12px 12px 0 0}ul>li:last-child{border-radius:0 0 12px 12px}
li{display:flex;align-items:center;min-height:44px;padding-left:16px;background:var(--card);position:relative}
li+li .row{border-top:.5px solid var(--sep)}
.row{flex:1;display:flex;align-items:center;min-height:44px;padding:11px 8px 11px 0;gap:12px;cursor:pointer;min-width:0}
.nr{width:22px;flex:none;color:var(--sec);font-variant-numeric:tabular-nums;text-align:right;font-size:15px}
.nm{flex:1;min-width:0;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.on .nm{color:var(--tint);font-weight:600}
.empty .nm{color:var(--sec)}
.spk{flex:none;width:20px;height:20px;fill:var(--tint);visibility:hidden}
.on .spk{visibility:visible}
.info,.grip{flex:none;width:44px;height:44px;border:0;background:none;color:var(--tint);cursor:pointer;display:flex;align-items:center;justify-content:center;padding:0}
.info svg{width:22px;height:22px}
.grip{display:none;color:var(--sec);touch-action:none;cursor:grab}
.grip svg{width:22px;height:16px}
.editing .grip{display:flex}.editing .info,.editing .spk{display:none}
.lift{z-index:3;box-shadow:0 8px 24px rgba(0,0,0,.22);border-radius:10px!important;transition:box-shadow .15s}
.lift .row,.lift+li .row{border-top-color:transparent}
button:focus-visible,.row:focus-visible,input:focus-visible{outline:2px solid var(--tint);outline-offset:-2px;border-radius:8px}
.hint{color:var(--sec);font-size:13px;line-height:18px;margin:7px 16px 0}
.err{color:var(--red)}
dialog{border:0;padding:0;width:min(100% - 24px,520px);max-height:min(88vh,720px);border-radius:14px;background:var(--bg);color:var(--label)}
dialog::backdrop{background:rgba(0,0,0,.4)}
.bar{display:flex;align-items:center;justify-content:space-between;padding:14px 16px 4px;gap:8px}
.bar strong{font-size:17px;font-weight:600}
.bar .tb{min-width:80px}.bar .tb:last-child{justify-content:flex-end}
.pad{padding:0 16px 20px}
.grp{background:var(--card);border-radius:12px;overflow:hidden;margin-top:18px}
.grp>*+*{border-top:.5px solid var(--sep)}
.lbl{position:absolute;left:-9999px}
input{width:100%;border:0;background:none;color:var(--label);font:inherit;padding:12px 16px;min-height:44px}
input::placeholder{color:var(--sec)}
.act{display:flex;align-items:center;gap:10px;width:100%;border:0;background:none;font:inherit;color:var(--tint);padding:12px 16px;min-height:44px;cursor:pointer;text-align:left}
.act svg{width:20px;height:20px;flex:none}
.act.del{color:var(--red);justify-content:center}
.search{display:flex;align-items:center;gap:6px;background:var(--fill);border-radius:10px;padding:0 10px;margin-top:10px}
.search svg{width:18px;height:18px;flex:none;color:var(--sec)}
.search input{padding:8px 0;min-height:36px}
.res{max-height:min(60vh,520px);overflow:auto;margin-top:14px;border-radius:12px}
.res:empty{display:none}
.res button{display:block;width:100%;text-align:left;border:0;background:var(--card);color:var(--label);font:inherit;padding:10px 16px;cursor:pointer}
.res button+button{border-top:.5px solid var(--sep)}
.rn{display:-webkit-box;-webkit-line-clamp:2;-webkit-box-orient:vertical;overflow:hidden}
.search:focus-within{outline:2px solid var(--tint)}
.search input:focus-visible{outline:none}
.res small{display:block;color:var(--sec);font-size:13px;line-height:18px;margin-top:1px}
.toast{position:fixed;left:50%;bottom:max(24px,env(safe-area-inset-bottom));transform:translate(-50%,20px);opacity:0;background:var(--card);color:var(--label);padding:10px 18px;border-radius:20px;box-shadow:0 4px 20px rgba(0,0,0,.18);font-size:15px;transition:.25s;pointer-events:none}
.toast.show{opacity:1;transform:translate(-50%,0)}
</style>
</head>
<body>
<main>
<div class="nav">
  <button class="tb" id="add" aria-label="Sender hinzufügen"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M12 5v14M5 12h14" stroke="currentColor" stroke-width="2" stroke-linecap="round"/></svg></button>
  <button class="tb" id="edt">Bearbeiten</button>
</div>
<h1>Webradio</h1>
<section class="now" id="now" aria-live="polite">
  <div class="art" aria-hidden="true"><i></i><i></i><i></i><i></i></div>
  <div style="min-width:0"><b id="sn">Verbinde …</b><span id="ti"></span></div>
</section>
<h2>Sender</h2>
<ul id="list"></ul>
<p class="hint" id="lh"></p>
</main>

<dialog id="dlg">
  <div class="bar"><button type="button" class="tb" data-close>Abbrechen</button><strong id="dt">Platz</strong><button type="submit" form="fm" class="tb b">Speichern</button></div>
  <form id="fm" class="pad">
    <div class="grp"><button type="button" class="act" id="fs"><svg viewBox="0 0 24 24" aria-hidden="true"><circle cx="10.5" cy="10.5" r="6.5" fill="none" stroke="currentColor" stroke-width="2"/><path d="M15.5 15.5 21 21" stroke="currentColor" stroke-width="2" stroke-linecap="round"/></svg>Im Senderverzeichnis suchen</button></div>
    <div class="grp">
      <label><span class="lbl">Name</span><input id="fn" maxlength="99" placeholder="Name" autocomplete="off"></label>
      <label><span class="lbl">Stream-Adresse</span><input id="fu" maxlength="99" placeholder="http://…" inputmode="url" autocapitalize="off" autocomplete="off" spellcheck="false"></label>
    </div>
    <p class="hint" id="fh"></p>
    <div class="grp" id="fdg"><button type="button" class="act del" id="fd">Sender entfernen</button></div>
  </form>
</dialog>

<dialog id="sdl">
  <div class="bar"><button type="button" class="tb" data-close>Abbrechen</button><strong>Sender suchen</strong><span class="tb"></span></div>
  <div class="pad">
    <label class="search"><svg viewBox="0 0 24 24" aria-hidden="true"><circle cx="10.5" cy="10.5" r="6.5" fill="none" stroke="currentColor" stroke-width="2"/><path d="M15.5 15.5 21 21" stroke="currentColor" stroke-width="2" stroke-linecap="round"/></svg><span class="lbl">Suchbegriff</span><input id="sq" type="search" placeholder="Name, z. B. SWR3 oder Jazz" autocomplete="off" enterkeyhint="search"></label>
    <p class="hint" id="sh">Gesucht wird im freien Verzeichnis radio-browser.info. Angezeigt werden nur MP3-Sender, die das Radio abspielen kann.</p>
    <div class="res" id="sr"></div>
  </div>
</dialog>
<div class="toast" id="toast" role="status"></div>

<script>
const $=id=>document.getElementById(id);
const API=['https://de1.api.radio-browser.info','https://de2.api.radio-browser.info','https://all.api.radio-browser.info'];
const HINT='Nur MP3-Streams mit http:// werden unterstützt.';
let S={a:0,s:[]},cur=-1,editing=false,drag=null;
const SPK='<svg class="spk" viewBox="0 0 24 24" aria-hidden="true"><path d="M3 9v6h4l5 5V4L7 9H3zm13.5 3A4.5 4.5 0 0 0 14 8v8a4.5 4.5 0 0 0 2.5-4zM14 3.2v2.1a7 7 0 0 1 0 13.4v2.1a9 9 0 0 0 0-17.6z"/></svg>';
const INF='<svg viewBox="0 0 24 24" aria-hidden="true"><circle cx="12" cy="12" r="10" fill="none" stroke="currentColor" stroke-width="1.6"/><path d="M12 10.5v6.5M12 7v.5" stroke="currentColor" stroke-width="2" stroke-linecap="round"/></svg>';
const GRIP='<svg viewBox="0 0 22 16" aria-hidden="true"><path d="M2 3h18M2 8h18M2 13h18" stroke="currentColor" stroke-width="2" stroke-linecap="round"/></svg>';
function toast(t){const e=$('toast');e.textContent=t;e.classList.add('show');clearTimeout(e._t);e._t=setTimeout(()=>e.classList.remove('show'),1800)}
function now(){const st=S.s[S.a];$('sn').textContent=st?st.n:'';$('ti').textContent=S.t||'';$('now').classList.toggle('err',!!S.e)}
function hint(){$('lh').textContent=editing?'Ziehe einen Sender am Griff an die gewünschte Stelle. Tippe auf einen Sender, um ihn zu ändern.':'Tippe auf einen Sender, um ihn zu spielen. Mit ⓘ änderst du Name und Adresse, mit + suchst du neue Sender.'}
function render(){
  const ul=$('list');ul.textContent='';ul.classList.toggle('editing',editing);
  S.s.forEach((st,i)=>{
    const li=document.createElement('li');li.dataset.i=i;
    if(i==S.a)li.className='on';if(!st.u)li.classList.add('empty');
    li.innerHTML='<div class="row" tabindex="0" role="button"><span class="nr">'+(i+1)+'</span><span class="nm"></span>'+SPK+'</div><button class="info" aria-label="Sender '+(i+1)+' bearbeiten">'+INF+'</button><button class="grip" aria-label="Sender '+(i+1)+' verschieben (Pfeiltasten)">'+GRIP+'</button>';
    li.querySelector('.nm').textContent=st.n||'Leer';
    const row=li.querySelector('.row');
    row.onclick=()=>editing?edit(+li.dataset.i):play(i);
    row.onkeydown=e=>{if(e.key=='Enter'||e.key==' '){e.preventDefault();row.onclick()}};
    li.querySelector('.info').onclick=()=>edit(i);
    grip(li);
    ul.appendChild(li);
  });
  now();hint();
}
async function load(){try{S=await (await fetch('/api/state')).json();render()}catch(e){$('sn').textContent='Radio nicht erreichbar'}}
async function poll(){if(editing||drag)return;try{const n=await (await fetch('/api/now')).json();const ch=n.a!=S.a;S.a=n.a;S.t=n.t;S.e=n.e;ch?render():now()}catch(e){}}
async function play(i){if(!S.s[i].u){edit(i);return}S.a=i;S.t='';S.e=0;render();await fetch('/api/play?i='+i,{method:'POST'})}
function openD(d){d.showModal()}
document.querySelectorAll('[data-close]').forEach(b=>b.onclick=()=>b.closest('dialog').close());

/* ---------- edit one station ---------- */
function edit(i,n,u,h){
  cur=i;$('dt').textContent='Platz '+(i+1);
  $('fn').value=n!=null?n:S.s[i].n;$('fu').value=u!=null?u:S.s[i].u;
  $('fh').textContent=h||HINT;$('fh').className='hint';
  $('fdg').style.display=S.s[i].u?'':'none';
  openD($('dlg'));
}
async function save(i,n,u,msg){
  const r=await fetch('/api/save',{method:'POST',body:new URLSearchParams({i:i,n:n,u:u})});
  if(!r.ok){$('fh').textContent=await r.text();$('fh').className='hint err';return false}
  S.s[i]={n:n,u:u};render();toast(msg);return true;
}
$('fm').onsubmit=async e=>{
  e.preventDefault();
  const n=$('fn').value.trim(),u=$('fu').value.trim();
  if(u&&!/^http:\/\//i.test(u)){$('fh').textContent='Die Adresse muss mit http:// beginnen. https:// kann das Radio nicht abspielen.';$('fh').className='hint err';return}
  if(u&&!n){$('fh').textContent='Bitte gib dem Sender einen Namen.';$('fh').className='hint err';return}
  if(await save(cur,n,u,'Gespeichert'))$('dlg').close();
};
$('fd').onclick=async()=>{if(await save(cur,'','','Sender entfernt'))$('dlg').close()};
$('fs').onclick=()=>{$('dlg').close();search(cur,$('fn').value.trim())};

/* ---------- search in radio-browser.info ---------- */
let target=-1,timer=0,seq=0;
function search(i,q){target=i;$('sq').value=q||'';$('sr').textContent='';openD($('sdl'));if(q)find(q);setTimeout(()=>$('sq').focus(),50)}
$('add').onclick=()=>{const i=S.s.findIndex(s=>!s.u);if(i<0){toast('Alle 20 Plätze belegt. Ersetze einen Sender über ⓘ.');return}search(i,'')};
$('sq').oninput=()=>{clearTimeout(timer);const q=$('sq').value.trim();if(q.length<2){$('sr').textContent='';sh('');return}timer=setTimeout(()=>find(q),400)};
function sh(t,err){$('sh').textContent=t||'Gesucht wird im freien Verzeichnis radio-browser.info. Angezeigt werden nur MP3-Sender, die das Radio abspielen kann.';$('sh').className=err?'hint err':'hint'}
async function find(q){
  const my=++seq;sh('Suche …');
  const p='/json/stations/search?codec=MP3&hidebroken=true&order=clickcount&reverse=true&limit=60&name='+encodeURIComponent(q);
  let d=null;
  for(const h of API){try{const r=await fetch(h+p);if(r.ok){d=await r.json();break}}catch(e){}}
  if(my!=seq)return;
  if(!d){sh('Das Senderverzeichnis ist nicht erreichbar. Ist das Gerät mit dem Internet verbunden?',1);return}
  const seen=new Set(),out=[];
  for(const s of d){
    let u=(s.url_resolved||s.url||'').trim();
    if(!/^https?:\/\//i.test(u))continue;
    const conv=/^https:/i.test(u);u=u.replace(/^https:/i,'http:');
    if(u.length>99||seen.has(u))continue;seen.add(u);
    out.push({n:s.name.trim().slice(0,99),u:u,conv:conv,meta:[s.countrycode,s.bitrate?s.bitrate+' kbit/s':'',s.tags?s.tags.split(',').slice(0,2).join(', '):''].filter(Boolean).join(', ')});
    if(out.length>=30)break;
  }
  const sr=$('sr');sr.textContent='';
  if(!out.length){sh('Keine abspielbaren Sender gefunden. Versuche einen anderen Namen.');return}
  sh(out.length+' Sender gefunden. Tippe auf einen Sender, um ihn auf Platz '+(target+1)+' zu übernehmen.');
  out.forEach(o=>{const b=document.createElement('button');b.type='button';const rn=document.createElement('span');rn.className='rn';rn.textContent=o.n;b.appendChild(rn);const m=document.createElement('small');m.textContent=o.meta;b.appendChild(m);
    b.onclick=()=>{$('sdl').close();edit(target,o.n,o.u,o.conv?'Die Adresse wurde von https:// auf http:// umgestellt. Spielt der Sender danach nicht, unterstützt er kein http.':'Aus dem Senderverzeichnis übernommen.')};sr.appendChild(b)});
}

/* ---------- reorder (edit mode, drag & drop) ---------- */
$('edt').onclick=async()=>{
  if(!editing){editing=true;$('edt').textContent='Fertig';$('edt').classList.add('b');render();return}
  const ord=[...$('list').children].map(li=>+li.dataset.i);
  editing=false;$('edt').textContent='Bearbeiten';$('edt').classList.remove('b');
  if(ord.some((v,k)=>v!=k)){
    const r=await fetch('/api/order',{method:'POST',body:new URLSearchParams({o:ord.join(',')})});
    toast(r.ok?'Reihenfolge gespeichert':'Reihenfolge konnte nicht gespeichert werden');
    await load();
  }else render();
};
function renumber(){[...$('list').children].forEach((li,k)=>li.querySelector('.nr').textContent=k+1)}
function grip(li){
  const g=li.querySelector('.grip'),ul=$('list');
  g.onpointerdown=e=>{e.preventDefault();g.setPointerCapture(e.pointerId);drag={li:li,y0:e.pageY};li.classList.add('lift')};
  g.onpointermove=e=>{
    if(!drag)return;
    const y=e.pageY;li.style.transform='translateY('+(y-drag.y0)+'px)';
    const r=li.getBoundingClientRect(),mid=r.top+r.height/2,nx=li.nextElementSibling,pv=li.previousElementSibling;
    if(nx){const q=nx.getBoundingClientRect();if(mid>q.top+q.height/2){ul.insertBefore(nx,li);drag.y0+=q.height;li.style.transform='translateY('+(y-drag.y0)+'px)';renumber()}}
    if(pv){const q=pv.getBoundingClientRect();if(mid<q.top+q.height/2){ul.insertBefore(li,pv);drag.y0-=q.height;li.style.transform='translateY('+(y-drag.y0)+'px)';renumber()}}
    if(e.clientY<70)scrollBy(0,-10);else if(e.clientY>innerHeight-70)scrollBy(0,10);
  };
  g.onpointerup=g.onpointercancel=()=>{if(!drag)return;li.style.transform='';li.classList.remove('lift');drag=null};
  g.onkeydown=e=>{
    if(e.key=='ArrowUp'&&li.previousElementSibling){ul.insertBefore(li,li.previousElementSibling)}
    else if(e.key=='ArrowDown'&&li.nextElementSibling){ul.insertBefore(li.nextElementSibling,li)}
    else return;
    e.preventDefault();renumber();g.focus();
  };
}
load();setInterval(poll,5000);
</script>
</body>
</html>
)=====";
