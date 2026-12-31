// 「說明」書本（使用者指示，2026-12-31；設計文件：docs/WEB_HELP_BOOK.md）。
//   - 視窗本身透明沒有底色，看得到的只有書；拉上下左右與四個角落調整大小，拖書皮、封面移動位置。
//   - 書的順序：封面 → 首頁（目錄）→ 各主題 → 封底。寬度夠時攤開兩頁，不夠時一次一頁。
//   - 每一頁右上角都有凸出來的書籤「回首頁」。
//   - 開關、位置、大小與翻到的地方存在 sessionStorage：重新整理還在，關閉網頁就清掉。
// 內容由 /api/help 提供（server/help_book.js 讀遊戲裡同一份說明檔），第一次打開才載入。
import {bringToFront,makeResizable} from './float_window.js';

const COLS=80;                       // 說明檔最寬 76 格，少數指令說明到 79 格
const CATALOG='@catalog';            // 首頁（目錄）的代號
const MIN_FONT=9,MAX_FONT=17,SPREAD_MIN_FONT=11.5,LINE=1.62,FLIP_MS=520;
const esc=s=>String(s).replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
const cellWidth=c=>c>'\u007f'?2:1;
const textWidth=s=>{let n=0;for(const c of s)n+=cellWidth(c);return n;};
const stripAnsi=s=>s.replace(/\x1b\[[\d;]*m/g,'');

// ---------- 內容 ----------
// 說明檔的一行 → {text,title}；超過頁寬的硬切成幾行。
export function textRows(text,cols=COLS){
  const rows=[];
  for(const raw of String(text).replace(/\s+$/,'').replace(/^(?:[ \t]*\n)+/,'').split('\n')){
    const title=/\x1b\[1;33m/.test(raw);
    let line='',w=0;
    for(const c of stripAnsi(raw).replace(/\t/g,'        ').trimEnd()){
      const cw=cellWidth(c);
      if(w+cw>cols){rows.push({text:line,title});line='';w=0;}
      line+=c;w+=cw;
    }
    rows.push({text:line,title});
  }
  return rows;
}
// 「  代碼   名稱   代碼   名稱」這種清單行裡的成對項目。
export function listPairs(text,known){
  const out=[];
  for(const line of stripAnsi(text).split('\n')){
    if(!/^ {2}/.test(line))continue;
    for(const m of line.matchAll(/([a-z][\w.\-]*) +(\S*[^\x00-\x7f]\S*)/g))if(known(m[1]))out.push({id:m[1],name:m[2]});
  }
  return out;
}
function firstTitle(text){
  const line=stripAnsi(text).split('\n').find(x=>x.trim())||'';
  return line.trim().replace(/^[○◎]\s*/,'').replace(/^【\s*(.*?)\s*】.*$/,'$1').replace(/（[^）]*）\s*$/,'').replace(/資料$/,'').trim();
}

// 把伺服器給的說明整理成書：chapters 是翻頁順序，catalog 是首頁的分類目錄。
export function buildBook({topics=[],commands=[]}){
  const byId=new Map(topics.map(t=>[t.id,t]));
  const knownTopic=id=>byId.has(id);
  const text=id=>byId.get(id)?.text||'';
  const names=new Map(),catalog=[],placed=new Set(['topics']);
  const section=(title,items)=>{
    const fresh=[];
    for(const it of items){if(placed.has(it.id))continue;placed.add(it.id);if(it.name)names.set(it.id,it.name);fresh.push(it.id);}
    if(fresh.length)catalog.push({title,ids:fresh,kind:'topic'});
  };
  // topics.txt 的分類就是首頁的前幾段。
  let head='';const groups=[];
  for(const line of stripAnsi(text('topics')).split('\n')){
    const h=/^【\s*(.+?)\s*】/.exec(line);
    if(h){head=h[1];groups.push({title:head,items:[]});continue;}
    if(head)groups.at(-1).items.push(...listPairs(line,knownTopic));
  }
  for(const g of groups)section(g.title,g.items);
  section('職業門派',listPairs(text('classes'),knownTopic));
  section('種族',listPairs(text('race'),knownTopic));
  section('共通技能',listPairs(text('skill'),knownTopic));
  const rest=topics.filter(t=>!placed.has(t.id)).map(t=>({id:t.id,name:firstTitle(t.text)||t.id,skill:/^\s*(?:\x1b\[[\d;]*m)*◎/.test(t.text)}));
  section('門派武功與法術',rest.filter(t=>t.skill));
  section('其他',rest);
  const chapters=catalog.flatMap(s=>s.ids).map(id=>({id,name:names.get(id)||id,text:text(id)}));
  const extra=commands.filter(c=>!byId.has(c.id));
  if(extra.length)catalog.push({title:'指令',ids:extra.map(c=>c.id),kind:'command'});
  for(const c of extra)chapters.push({id:c.id,name:'指令',text:c.text});
  for(const c of commands){                       // 說明檔與指令同名（例如 berserk）：指令用法接在後面
    const ch=byId.has(c.id)&&chapters.find(x=>x.id===c.id);
    if(ch)ch.text=ch.text.trimEnd()+'\n\n'+c.text;
  }
  return {catalog,names,chapters,ids:new Set(chapters.map(c=>c.id))};
}

// 目錄的每一行（分類標題、項目、空行），和內文一樣按行數分頁。
function catalogRows(book){
  const rows=[];
  for(const s of book.catalog){
    if(rows.length)rows.push({text:''});
    rows.push({head:s.title});
    const per=s.kind==='command'?5:2;
    for(let i=0;i<s.ids.length;i+=per)rows.push({items:s.ids.slice(i,i+per),per});
  }
  return rows;
}

// 分頁：每頁 n 行；盡量在空行斷開，標題行不留在頁尾。
export function paginate(rows,n){
  const pages=[];let i=0;
  while(i<rows.length){
    while(i<rows.length&&rows[i].text===''&&pages.length)i++;
    if(i>=rows.length)break;
    let end=Math.min(rows.length,i+n);
    if(end<rows.length){
      for(let k=end;k>i+Math.floor(n*.6);k--)if(rows[k].text===''){end=k;break;}
      while(end>i+1&&(rows[end-1].title||rows[end-1].head||rows[end-1].text===''))end--;
    }
    pages.push({start:i,rows:rows.slice(i,end)});
    i=end;
  }
  return pages.length?pages:[{start:0,rows:[]}];
}

// 「help xxx」與清單行的代碼變成可以點的連結。
export function linkify(line,ids){
  const marks=[];
  const resolve=raw=>{
    const words=raw.split(' ');
    for(let n=words.length;n>0;n--){
      const shown=words.slice(0,n).join(' ').replace(/[.\-]+$/,''),id=shown.replace(/ /g,'_');
      if(ids.has(id))return {shown,id};
    }
    return null;
  };
  for(const m of line.matchAll(/\bhelp ([a-z][\w.\-]*(?: [a-z][\w.\-]*)*)/g)){
    const r=resolve(m[1]);if(r)marks.push({at:m.index+5,len:r.shown.length,id:r.id});
  }
  if(/^ {2}/.test(line))for(const m of line.matchAll(/(^| )([a-z][\w.\-]*)(?= +\S*[^\x00-\x7f])/g)){
    if(ids.has(m[2]))marks.push({at:m.index+m[1].length,len:m[2].length,id:m[2]});
  }
  marks.sort((a,b)=>a.at-b.at);
  let out='',pos=0;
  // 中文字型裡沒有保證全形寬的符號（●、×、框線…），固定成兩格寬，表格與縮排才會對齊。
  const plain=s=>esc(s).replace(/[\u0080-\u2dff]/g,c=>`<i class="hb-w2">${c}</i>`);
  for(const k of marks){
    if(k.at<pos)continue;
    out+=plain(line.slice(pos,k.at))+`<a href="#" data-hb-go="${esc(k.id)}">${esc(line.substr(k.at,k.len))}</a>`;
    pos=k.at+k.len;
  }
  return out+plain(line.slice(pos));
}

// ---------- 視窗 ----------
export function setupHelpBook({root,openButton,storageKey,load=()=>fetch('/api/help').then(r=>{if(!r.ok)throw new Error(r.status);return r.json();})}){
  if(!root)return {open(){},close(){}};
  const stage=document.createElement('div');
  stage.className='hb-stage';
  root.append(stage);
  let book=null,failed=false,loading=false;
  let geometry=null,isOpen=false;
  let place={at:'cover',row:0};      // 翻到哪裡：cover／back，或章節代號＋那一頁的第一行
  let sheets=[],spread=true,view=0,font=14,flipping=null;

  try{
    const s=JSON.parse(sessionStorage.getItem(storageKey)||'null');
    if(s){isOpen=!!s.open;geometry=s.geometry||null;if(s.place?.at)place=s.place;}
  }catch(_){}
  const persist=()=>{try{sessionStorage.setItem(storageKey,JSON.stringify({open:!root.hidden,geometry,place}));}catch(_){}};

  // ---------- 排頁 ----------
  function measure(){
    const w=root.clientWidth,h=root.clientHeight;
    const fit=pageW=>Math.min(MAX_FONT,(pageW-2*18-14-4)/(COLS/2));   // 扣掉頁內留白與書皮外緣
    spread=fit(w/2)>=SPREAD_MIN_FONT;
    font=Math.max(MIN_FONT,Math.floor(fit(spread?w/2:w)*10)/10);
    root.style.setProperty('--hb-font',font+'px');
    root.classList.toggle('is-single',!spread);
    return Math.max(5,Math.floor((h-34-14-14-34-32)/(font*LINE)));   // 書籤、書皮上下緣、頁首、頁尾
  }
  function layout(){
    const lines=measure();
    sheets=[];
    if(!book)return;
    paginate(catalogRows(book),lines).forEach((p,i)=>sheets.push({id:CATALOG,name:'目錄',part:i,...p}));
    for(const c of book.chapters)paginate(c.rows||=textRows(c.text),lines).forEach((p,i)=>sheets.push({id:c.id,name:c.name,part:i,...p}));
    view=viewOf(place);
  }
  // 攤開時第 0 面是封面，第 1 面的左邊是扉頁、右邊是目錄第一頁，最後一面是封底。
  const lastView=()=>(spread?Math.floor(sheets.length/2)+1:sheets.length)+1;
  const sheetAt=(v,side)=>spread?(v-1)*2-(side==='L'?1:0):v-1;
  function viewOf(p){
    if(p.at==='cover')return 0;
    if(p.at==='back')return lastView();
    let k=-1;
    sheets.forEach((s,i)=>{if(s.id===p.at&&(k<0||s.start<=p.row))k=i;});
    if(k<0)k=0;
    return spread?Math.floor((k+1)/2)+1:k+1;
  }
  function placeOf(v){
    if(v<=0)return {at:'cover',row:0};
    if(v>=lastView())return {at:'back',row:0};
    const s=sheets[Math.max(0,sheetAt(v,'L'))]||sheets.at(-1);
    return {at:s.id,row:s.start};
  }

  // ---------- 畫頁 ----------
  const itemHTML=id=>{
    const n=book.names.get(id);
    return `<a href="#" data-hb-go="${esc(id)}">${n?`<b>${esc(n)}</b>`:''}<span>${esc(id.replace(/_/g,' '))}</span></a>`;
  };
  function rowHTML(r){
    if(r.head)return `<div class="hb-row hb-head">${esc(r.head)}</div>`;
    if(r.items)return `<div class="hb-row hb-items" style="--per:${r.per}">${r.items.map(itemHTML).join('')}</div>`;
    return `<div class="hb-row${r.title?' hb-title':''}">${linkify(r.text,book.ids)}</div>`;
  }
  function sheetHTML(i,side){
    const s=sheets[i];
    // 扉頁（封面翻開的左邊）與最後補滿的空白頁：沒有內容，點一下繼續往外翻。
    if(!s)return `<div class="hb-half hb-${side}" data-hb-turn="${side==='L'?-1:1}"><div class="hb-paper hb-end"></div></div>`;
    const label=s.id===CATALOG?'':s.id.replace(/_/g,' ');
    return `<div class="hb-half hb-${side}">
      <button type="button" class="hb-mark" data-hb-home title="回首頁（目錄）">回首頁</button>
      <div class="hb-paper">
        <header><b>${esc(s.name)}</b><span>${esc(label)}</span></header>
        <div class="hb-body${s.id===CATALOG?' hb-catalog':''}">${s.rows.map(rowHTML).join('')}</div>
        <footer>${side==='L'||!spread?'<button type="button" data-hb-turn="-1" aria-label="上一頁" title="上一頁">‹</button>':'<i></i>'}<span>${i+1}</span>${side==='R'||!spread?'<button type="button" data-hb-turn="1" aria-label="下一頁" title="下一頁">›</button>':'<i></i>'}</footer>
      </div></div>`;
  }
  const coverHTML=()=>`<div class="hb-half hb-R hb-cover" data-hb-turn="1" role="button" aria-label="打開說明書">
      <div class="hb-seam"></div><div class="hb-frame"><div class="hb-art"></div><div class="hb-name"><strong>東方故事</strong><span>遊戲說明</span></div></div></div>`;
  const backHTML=()=>`<div class="hb-half hb-L hb-back" data-hb-turn="-1" role="button" aria-label="翻回最後一頁"></div>`;
  function noteHTML(side){                          // 內容還沒讀到、或讀取失敗
    if(side==='L')return sheetHTML(-1,'L');
    return `<div class="hb-half hb-R"><div class="hb-paper hb-note">${failed?'<p>說明暫時讀不到。</p><button type="button" data-hb-retry>再讀一次</button>':'<p>翻閱中…</p>'}</div></div>`;
  }
  function sideHTML(v,side){
    if(!spread){
      if(side==='L')return '';
      if(v<=0)return coverHTML();
      if(!book)return noteHTML('R');
      return v>=lastView()?backHTML():sheetHTML(v-1,'R');
    }
    if(v<=0)return side==='R'?coverHTML():'';
    if(!book)return noteHTML(side);
    if(v>=lastView())return side==='L'?backHTML():'';
    return sheetHTML(sheetAt(v,side),side);
  }
  const shift=v=>!spread?'none':v<=0?'cover':book&&v>=lastView()?'back':'none';
  function paint(){
    stage.dataset.shift=shift(view);
    stage.innerHTML=`<div class="hb-side hb-sideL">${sideHTML(view,'L')}</div><div class="hb-side hb-sideR">${sideHTML(view,'R')}</div>`
      +'<button type="button" class="hb-close" data-hb-close aria-label="關閉說明書" title="關閉">×</button>';
  }
  function render(){endFlip();layout();if(!book)view=place.at==='cover'?0:1;paint();}

  // ---------- 翻頁 ----------
  function endFlip(){if(flipping){clearTimeout(flipping);flipping=null;stage.classList.remove('is-flipping');}}
  function show(to){
    to=Math.max(0,Math.min(book?lastView():1,to));
    if(to===view)return;
    endFlip();
    const from=view,forward=to>from;
    view=to;
    place=book?placeOf(to):{at:to?CATALOG:'cover',row:0};
    persist();
    if(matchMedia('(prefers-reduced-motion: reduce)').matches){paint();return;}
    // 先畫好翻完的樣子，再把正在翻的那一張疊在上面轉過去。
    paint();
    const half=(v,side)=>sideHTML(v,side);
    if(spread){
      const under=forward?stage.querySelector('.hb-sideL'):stage.querySelector('.hb-sideR');
      const settled=under.innerHTML;
      under.innerHTML=half(from,forward?'L':'R');      // 翻到底之前，另一邊還是舊的那一頁
      const leaf=document.createElement('div');
      leaf.className=`hb-leaf ${forward?'hb-fwd':'hb-rev'}`;
      leaf.innerHTML=`<div class="hb-face">${half(from,forward?'R':'L')}</div><div class="hb-face hb-reverse">${half(to,forward?'L':'R')}</div>`;
      stage.append(leaf);
      stage.classList.add('is-flipping');
      flipping=setTimeout(()=>{flipping=null;under.innerHTML=settled;leaf.remove();stage.classList.remove('is-flipping');},FLIP_MS);
    }else{
      const leaf=document.createElement('div');
      leaf.className=`hb-leaf hb-one ${forward?'hb-fwd':'hb-rev'}`;
      leaf.innerHTML=`<div class="hb-face">${half(forward?from:to,'R')}</div>`;
      const under=stage.querySelector('.hb-sideR'),settled=under.innerHTML;
      if(!forward)under.innerHTML=half(from,'R');
      stage.append(leaf);
      stage.classList.add('is-flipping');
      flipping=setTimeout(()=>{flipping=null;under.innerHTML=settled;leaf.remove();stage.classList.remove('is-flipping');},FLIP_MS);
    }
  }
  const go=id=>show(viewOf({at:id,row:0}));

  stage.addEventListener('click',e=>{
    const t=e.target instanceof Element?e.target.closest('[data-hb-go],[data-hb-home],[data-hb-close],[data-hb-retry],[data-hb-turn]'):null;
    if(!t)return;
    e.preventDefault();
    if(moved){moved=false;return;}                    // 拖著封面移動，不算點開
    if(t.dataset.hbGo)go(t.dataset.hbGo);
    else if('hbHome' in t.dataset)go(CATALOG);
    else if('hbClose' in t.dataset)close();
    else if('hbRetry' in t.dataset)fetchBook();
    else show(view+Number(t.dataset.hbTurn));
  });
  root.addEventListener('keydown',e=>{
    if(e.altKey||e.ctrlKey||e.metaKey)return;
    const step={ArrowRight:1,PageDown:1,ArrowLeft:-1,PageUp:-1}[e.key];
    if(step)show(view+step);
    else if(e.key==='Home')go(CATALOG);
    else if(e.key==='Escape')close();
    else return;
    e.preventDefault();e.stopPropagation();
  });

  // ---------- 位置與大小 ----------
  function defaultGeometry(){
    const width=Math.min(1160,window.innerWidth-16),height=Math.min(760,window.innerHeight-16);
    return {left:(window.innerWidth-width)/2,top:(window.innerHeight-height)/2,width,height};
  }
  function moveTo(left,top){
    root.style.left=Math.min(Math.max(0,left),Math.max(0,window.innerWidth-root.offsetWidth))+'px';
    root.style.top=Math.min(Math.max(0,top),Math.max(0,window.innerHeight-60))+'px';
  }
  function applyGeometry(){
    const g=geometry||defaultGeometry();
    root.style.width=g.width+'px';root.style.height=g.height+'px';
    moveTo(g.left,g.top);
  }
  function saveGeometry(){
    const r=root.getBoundingClientRect();
    geometry={left:Math.round(r.left),top:Math.round(r.top),width:Math.round(r.width),height:Math.round(r.height)};
    persist();
  }
  // 拖書皮、封面、封底或頁首移動；內文留給玩家選取文字。
  let drag=null,moved=false;
  stage.addEventListener('pointerdown',e=>{
    bringToFront(root);moved=false;
    if(e.button!==0||!(e.target instanceof Element)||e.target.closest('.hb-body,button,a'))return;
    const r=root.getBoundingClientRect();
    drag={id:e.pointerId,x:e.clientX,y:e.clientY,left:r.left,top:r.top};
  });
  window.addEventListener('pointermove',e=>{
    if(!drag||e.pointerId!==drag.id)return;
    const dx=e.clientX-drag.x,dy=e.clientY-drag.y;
    if(!moved&&Math.hypot(dx,dy)<5)return;
    if(!moved){moved=true;root.classList.add('is-dragging');}
    moveTo(drag.left+dx,drag.top+dy);
  });
  const endDrag=e=>{
    if(!drag||e.pointerId!==drag.id)return;
    drag=null;root.classList.remove('is-dragging');
    if(moved)saveGeometry();
  };
  window.addEventListener('pointerup',endDrag);
  window.addEventListener('pointercancel',endDrag);
  makeResizable(root,{onEnd:saveGeometry});
  let frame=0;
  new ResizeObserver(()=>{
    if(frame)return;
    frame=requestAnimationFrame(()=>{frame=0;if(!root.hidden&&root.clientWidth)render();});
  }).observe(root);
  window.addEventListener('resize',()=>{if(!root.hidden&&root.clientWidth)moveTo(root.offsetLeft,root.offsetTop);});

  // ---------- 開關 ----------
  async function fetchBook(){
    if(book||loading)return;
    loading=true;failed=false;render();
    try{book=buildBook(await load());}catch(_){failed=true;}
    loading=false;render();
  }
  function setButton(on){openButton?.classList.toggle('active',on);openButton?.setAttribute('aria-pressed',String(on));}
  function open(){
    root.hidden=false;applyGeometry();bringToFront(root);setButton(true);persist();
    render();fetchBook();
  }
  function close(){endFlip();root.hidden=true;setButton(false);persist();}
  openButton?.addEventListener('click',()=>{if(root.hidden){open();root.focus({preventScroll:true});}else close();});
  if(isOpen)open();
  return {open,close};
}
