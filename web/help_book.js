// 「說明」書本（使用者指示，2026-12-31；設計文件：docs/WEB_HELP_BOOK.md）。
//   - 視窗本身透明沒有底色，看得到的只有書。拉書的邊框調整大小：四邊拉直或拉橫，四個角落一起拉。
//   - 點左邊那頁往前翻，點右邊那頁往後翻，書頁會彎起來翻過去；按住書頁移動則是拖著整本走。
//   - 「回首頁」書籤夾在書的右上側邊。
//   - 開關、位置、大小與翻到的地方存在 sessionStorage：重新整理還在，關閉網頁就清掉。
// 目前只有三頁框架，內容之後再放。
import {bringToFront} from './float_window.js';

const SHEETS=[
  {title:'目錄',html:'<a href="#" data-hb-go="1"><span>第二頁</span><i></i><span>2</span></a><a href="#" data-hb-go="2"><span>第三頁</span><i></i><span>3</span></a>'},
  {title:'第二頁',html:''},
  {title:'第三頁',html:''},
];
const RIM=14,MARK=32;                         // 書皮露出的寬度、右側書籤凸出的寬度
const SPREAD_MIN=640,MIN_PAGE_W=230,MIN_H=300; // 書寬不到 SPREAD_MIN 時一次只顯示一頁
const STRIPS=32,TURN_MS=950,COVER_MS=800,LEAD=.55;
const clamp=(v,lo,hi)=>Math.min(Math.max(v,lo),Math.max(lo,hi));
const ease=t=>t<.5?2*t*t:1-(-2*t+2)**2/2;

// 書頁翻到一半的形狀：把頁面切成直條，外緣先被掀起，靠書背的地方跟在後面，整張紙就彎起來。
// t 是翻頁進度 0～1；回傳每一條的位置與角度（0 度平躺在右邊，180 度平躺在左邊）。
export function curl(t,width,forward,{strips=STRIPS,lead=LEAD}={}){
  const w=width/strips,out=[];
  let x=0,z=0;
  for(let i=0;i<strips;i++){
    const s=(i+.5)/strips;
    const a=ease(clamp(t*(1+lead)-lead*(1-s),0,1));
    const deg=180*(forward?a:1-a),rad=deg*Math.PI/180;
    out.push({x,z,deg});
    x+=Math.cos(rad)*w;z+=Math.sin(rad)*w;
  }
  return out;
}

export function setupHelpBook({root,openButton,storageKey}){
  if(!root)return {open(){},close(){}};
  root.innerHTML='<div class="hb-stage"></div><div class="hb-grips"></div>';
  const stage=root.querySelector('.hb-stage'),grips=root.querySelector('.hb-grips');
  let geometry=null,isOpen=false,spread=true,view=0,turning=null;
  let place='cover';                 // 翻到哪裡：cover、back，或第幾頁（從 0 起算）

  try{
    const s=JSON.parse(sessionStorage.getItem(storageKey)||'null');
    if(s){
      isOpen=!!s.open;geometry=s.geometry||null;
      if(s.place==='back'||SHEETS[s.place])place=s.place;
    }
  }catch(_){}
  const persist=()=>{try{sessionStorage.setItem(storageKey,JSON.stringify({open:!root.hidden,geometry,place}));}catch(_){}};

  // ---------- 哪一面有哪幾頁 ----------
  // 攤開時：0 封面、1 扉頁＋第一頁、2 第二頁＋第三頁…、最後封底；單頁時一面一頁。
  const lastView=()=>(spread?Math.floor(SHEETS.length/2)+1:SHEETS.length)+1;
  const sheetAt=(v,side)=>spread?(v-1)*2-(side==='L'?1:0):v-1;
  const viewOf=p=>p==='cover'?0:p==='back'?lastView():spread?Math.floor((p+1)/2)+1:p+1;
  const placeOf=v=>v<=0?'cover':v>=lastView()?'back':Math.max(0,sheetAt(v,'L'));
  const closed=v=>v<=0||v>=lastView();
  const shiftOf=v=>!spread?'none':v<=0?'cover':v>=lastView()?'back':'none';

  // ---------- 畫書 ----------
  function paperHTML(i,side){
    const s=SHEETS[i];
    if(!s)return `<div class="hb-paper hb-paper${side}"></div>`;
    return `<div class="hb-paper hb-paper${side}"><header>${s.title}</header><div class="hb-body">${s.html}</div><footer>${i+1}</footer></div>`;
  }
  const coverHTML=()=>`<div class="hb-half hb-cover"><div class="hb-seam"></div><div class="hb-frame"><div class="hb-art"></div><div class="hb-name"><strong>東方故事</strong><span>遊戲說明</span></div></div></div>`;
  const backHTML=()=>'<div class="hb-half hb-back"></div>';
  function halfHTML(v,side){
    if(!spread&&side==='L')return '';
    if(v<=0)return side==='R'?coverHTML():'';
    if(v>=lastView())return side===(spread?'L':'R')?backHTML():'';
    return `<div class="hb-half hb-${side}">${paperHTML(sheetAt(v,side),side)}</div>`;
  }
  function paint(){
    root.classList.toggle('is-single',!spread);
    root.dataset.shift=shiftOf(view);
    stage.innerHTML=`<button type="button" class="hb-mark" data-hb-home title="回到目錄" aria-label="回首頁"><span>回</span><span>首</span><span>頁</span></button>
      <div class="hb-side hb-sideL">${halfHTML(view,'L')}</div><div class="hb-side hb-sideR">${halfHTML(view,'R')}</div>
      <button type="button" class="hb-close" data-hb-close aria-label="關閉說明書" title="關閉">×</button>`;
  }
  function render(){
    endTurn();
    spread=root.offsetWidth>=SPREAD_MIN;
    root.style.setProperty('--hb-font',clamp(root.offsetWidth/(spread?2:1)/30,13,20)+'px');
    view=viewOf(place);paint();
  }

  // ---------- 翻頁 ----------
  function endTurn(){if(turning){const t=turning;turning=null;t.finish();}}
  function show(to){
    to=clamp(to,0,lastView());
    if(to===view)return;
    endTurn();
    const from=view,forward=to>from,hard=closed(from)||closed(to);   // 封面、封底是硬殼，不會彎
    view=to;place=placeOf(to);persist();paint();
    // 先畫好翻完的樣子；還沒被蓋住的那一邊暫時留著舊的那一頁，翻完再換過來。
    const under=stage.querySelector(forward&&spread?'.hb-sideL':'.hb-sideR'),settled=under.innerHTML;
    if(spread||!forward)under.innerHTML=halfHTML(from,forward?'L':'R');

    // 翻動的那一張：正面是右頁、背面是左頁。單頁時背面是空白紙。
    const right=forward?from:to,left=forward?to:from;
    const blank=`<div class="hb-paper hb-paperL"></div>`;
    const front=hard?halfHTML(right,'R'):paperHTML(sheetAt(right,'R'),'R');
    const back=hard?(spread?halfHTML(left,'L'):`<div class="hb-half hb-L">${blank}</div>`):spread?paperHTML(sheetAt(left,'L'),'L'):blank;
    const pageW=stage.offsetWidth/(spread?2:1),strips=hard?1:STRIPS;
    const inner=hard?0:RIM,width=pageW-(hard?0:spread?RIM:RIM*2),w=width/strips;
    const leaf=document.createElement('div');
    leaf.className='hb-leaf';leaf.setAttribute('aria-hidden','true');
    leaf.style.cssText=`left:${spread?pageW:inner}px;top:${inner}px;bottom:${inner}px;width:${width}px`;
    for(let i=0;i<strips;i++){
      const strip=document.createElement('div');
      strip.className='hb-strip';strip.style.width=w+(i<strips-1?.8:0)+'px';   // 多一點點重疊，不露縫
      strip.innerHTML=`<div class="hb-face"><div style="width:${width}px;left:${-i*w}px">${front}</div><b></b></div>`
        +`<div class="hb-face hb-reverse"><div style="width:${width}px;right:${-i*w}px">${back}</div><b></b></div>`;
      leaf.append(strip);
    }
    const shade=document.createElement('div');
    shade.className='hb-shade';
    stage.append(shade,leaf);
    const parts=[...leaf.children].map(el=>({el,shades:el.querySelectorAll('.hb-face>b')}));

    const ms=hard?COVER_MS:TURN_MS;
    function pose(t){
      curl(t,width,forward,{strips,lead:hard?0:LEAD}).forEach((p,i)=>{
        const {el,shades}=parts[i];
        el.style.transform=`translate3d(${p.x}px,0,${p.z}px) rotateY(${-p.deg}deg)`;
        shades[0].style.opacity=clamp(p.deg/90,0,1)*.42;        // 紙面越立起來越暗
        shades[1].style.opacity=clamp((180-p.deg)/90,0,1)*.42;
      });
      const lift=Math.sin(Math.PI*t);
      shade.style.opacity=lift*.5;                              // 掀起的書頁落在下面那頁的影子
      if(!spread)leaf.style.opacity=clamp((forward?1-t:t)*4,0,1);
    }
    pose(0);
    const start=performance.now();
    let frame=requestAnimationFrame(function step(now){
      const t=clamp((now-start)/ms,0,1);
      pose(t);
      if(t<1)frame=requestAnimationFrame(step);else endTurn();
    });
    const timer=setTimeout(endTurn,ms+400);                     // 分頁在背景時不會跑動畫，仍要收尾
    turning={finish(){cancelAnimationFrame(frame);clearTimeout(timer);under.innerHTML=settled;leaf.remove();shade.remove();}};
  }

  // ---------- 點擊與拖曳 ----------
  let drag=null,moved=false;
  stage.addEventListener('click',e=>{
    const t=e.target instanceof Element?e.target:null;
    if(!t)return;
    const link=t.closest('a');if(link)e.preventDefault();
    if(moved){moved=false;return;}                              // 剛剛是拖著書走，不翻頁
    if(t.closest('[data-hb-close]'))close();
    else if(t.closest('[data-hb-home]'))show(viewOf(0));
    else if(link?.dataset.hbGo)show(viewOf(Number(link.dataset.hbGo)));
    else if(t.closest('.hb-cover'))show(1);
    else if(t.closest('.hb-back'))show(lastView()-1);
    else if(t.closest('.hb-half')){
      const r=stage.getBoundingClientRect();
      show(view+(e.clientX<r.left+r.width/2?-1:1));
    }
  });
  stage.addEventListener('pointerdown',e=>{
    bringToFront(root);moved=false;
    if(e.button!==0||!(e.target instanceof Element)||e.target.closest('button'))return;
    drag={id:e.pointerId,x:e.clientX,y:e.clientY,left:root.offsetLeft,top:root.offsetTop};
  });
  stage.addEventListener('dragstart',e=>e.preventDefault());
  window.addEventListener('pointermove',e=>{
    if(!drag||e.pointerId!==drag.id)return;
    const dx=e.clientX-drag.x,dy=e.clientY-drag.y;
    if(!moved&&Math.hypot(dx,dy)<6)return;
    moved=true;root.classList.add('is-dragging');
    moveTo(drag.left+dx,drag.top+dy);
  });
  const endDrag=e=>{
    if(!drag||e.pointerId!==drag.id)return;
    drag=null;root.classList.remove('is-dragging');
    if(moved)saveGeometry();
  };
  window.addEventListener('pointerup',endDrag);
  window.addEventListener('pointercancel',endDrag);
  root.addEventListener('keydown',e=>{
    if(e.altKey||e.ctrlKey||e.metaKey)return;
    const step={ArrowRight:1,PageDown:1,ArrowLeft:-1,PageUp:-1}[e.key];
    if(step)show(view+step);
    else if(e.key==='Home')show(viewOf(0));
    else if(e.key==='Escape')close();
    else return;
    e.preventDefault();e.stopPropagation();
  });

  // ---------- 位置與大小 ----------
  // 封面、封底時只看得到半本（置中），所以拉邊框、擋在畫面內都以「看得到的那塊」計算，再換算回整本。
  const half=()=>shiftOf(view)!=='none';
  const visible=()=>{const w=root.offsetWidth,l=root.offsetLeft;return half()?{left:l+w/4,width:w/2}:{left:l,width:w};};
  function setVisible(left,width){
    root.style.width=(half()?width*2:width)+'px';
    root.style.left=(half()?left-width/2:left)+'px';
  }
  function moveTo(left,top){
    const inset=half()?root.offsetWidth/4:0;
    root.style.left=clamp(left,-inset,window.innerWidth-MARK-root.offsetWidth+inset)+'px';
    root.style.top=clamp(top,0,window.innerHeight-60)+'px';
  }
  function defaultGeometry(){
    const width=Math.min(1100,window.innerWidth-MARK-16),height=Math.min(720,window.innerHeight-24);
    return {left:(window.innerWidth-width)/2,top:(window.innerHeight-height)/2,width,height};
  }
  function applyGeometry(){
    const g=geometry||defaultGeometry();
    root.style.width=Math.min(g.width,window.innerWidth-MARK)+'px';root.style.height=Math.min(g.height,window.innerHeight)+'px';
    moveTo(g.left,g.top);
  }
  function saveGeometry(){
    geometry={left:root.offsetLeft,top:root.offsetTop,width:root.offsetWidth,height:root.offsetHeight};
    persist();
  }
  for(const dir of ['n','s','e','w','nw','ne','sw','se']){
    const grip=document.createElement('div');
    grip.className=`hb-grip hb-grip-${dir}`;grips.append(grip);
    let rs=null;
    grip.addEventListener('pointerdown',e=>{
      if(e.button!==0)return;
      endTurn();bringToFront(root);
      rs={id:e.pointerId,x:e.clientX,y:e.clientY,...visible(),top:root.offsetTop,height:root.offsetHeight};
      grip.setPointerCapture(e.pointerId);root.classList.add('is-resizing');
      e.preventDefault();e.stopPropagation();
    });
    grip.addEventListener('pointermove',e=>{
      if(!rs||e.pointerId!==rs.id)return;
      const dx=e.clientX-rs.x,dy=e.clientY-rs.y,right=rs.left+rs.width,bottom=rs.top+rs.height;
      const minW=half()?Math.max(MIN_PAGE_W,SPREAD_MIN/2):MIN_PAGE_W,maxW=(window.innerWidth-MARK)/(half()?2:1);
      if(dir.includes('e'))setVisible(rs.left,clamp(rs.width+dx,minW,Math.min(maxW,window.innerWidth-MARK-rs.left)));
      if(dir.includes('w')){const w=clamp(rs.width-dx,minW,Math.min(maxW,right));setVisible(right-w,w);}
      if(dir.includes('s'))root.style.height=clamp(rs.height+dy,MIN_H,window.innerHeight-rs.top)+'px';
      if(dir.includes('n')){const h=clamp(rs.height-dy,MIN_H,bottom);root.style.height=h+'px';root.style.top=bottom-h+'px';}
    });
    const end=e=>{
      if(!rs||e.pointerId!==rs.id)return;
      rs=null;root.classList.remove('is-resizing');saveGeometry();
    };
    grip.addEventListener('pointerup',end);
    grip.addEventListener('pointercancel',end);
  }
  let size='';
  new ResizeObserver(()=>{
    const now=`${root.offsetWidth}x${root.offsetHeight}`;
    if(root.hidden||!root.offsetWidth||now===size)return;
    size=now;render();
  }).observe(root);
  window.addEventListener('resize',()=>{if(!root.hidden&&root.offsetWidth)applyGeometry();});

  // ---------- 開關 ----------
  function setButton(on){openButton?.classList.toggle('active',on);openButton?.setAttribute('aria-pressed',String(on));}
  function open(){
    root.hidden=false;
    const g=geometry||defaultGeometry();
    root.style.width=g.width+'px';root.style.height=g.height+'px';
    render();applyGeometry();
    bringToFront(root);setButton(true);persist();
  }
  function close(){endTurn();root.hidden=true;setButton(false);persist();}
  openButton?.addEventListener('click',()=>{if(root.hidden){open();root.focus({preventScroll:true});}else close();});
  if(isOpen)open();
  return {open,close};
}
