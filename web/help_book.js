// 「說明」書本（使用者指示，2026-12-31；設計文件：docs/WEB_HELP_BOOK.md）。
//   - 視窗本身透明沒有底色，看得到的只有書；書微微斜放，有厚度、圓弧書背與一層層的紙緣。
//   - 拉書的邊框調整大小：四邊拉直或拉橫，四個角落一起拉。
//   - 點左邊那頁往前翻，點右邊那頁往後翻，書頁會彎起來翻過去；按住書頁移動則是拖著整本走。
//   - 「回首頁」與「關閉」書籤夾在書的右上側邊；按 Esc 也能關書。
//   - 開關、位置、大小與翻到的地方存在 sessionStorage：重新整理還在，關閉網頁就清掉。
// 目前只有三頁框架，內容之後再放。
import {bringToFront} from './float_window.js';

const SHEETS=['第一頁','第二頁','第三頁'];
const MARK=36;                                // 右側書籤凸出的寬度
const SPREAD_MIN=640,MIN_PAGE_W=230,MIN_H=300; // 書寬不到 SPREAD_MIN 時一次只顯示一頁
// 立體書的尺寸（像素）：書頁總厚、封面紙板厚、書背圓弧凸出、書皮比書頁多出的邊、攤開時紙緣斜開的寬度、書頁靠中縫凹下去的深度
const PAGES=120,BOARD=11,BULGE=36,LIP=4,FAN=26,DIP=20;
const TILT_OPEN=30,TILT_CLOSED=35,YAW=24;      // 書斜放的角度
const STRIPS=32,SPINE_STRIPS=12,TURN_MS=1000,COVER_MS=1000,TUMBLE_MS=1200,LEAD=.55;
const clamp=(v,lo,hi)=>Math.min(Math.max(v,lo),Math.max(lo,hi));
const ease=t=>t<.5?2*t*t:1-(-2*t+2)**2/2;

// 攤開的書頁靠近中縫時往下凹；s 是離中縫的距離。
export const dip=s=>DIP*Math.exp(-s/26);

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
  root.innerHTML='<div class="hb-stage"></div>';
  const stage=root.querySelector('.hb-stage');       // 立體場景，原點在書的中縫
  const grips=document.createElement('div');grips.className='hb-grips';stage.append(grips);
  let geometry=null,isOpen=false,spread=true,view=0,turning=null;
  let pages=PAGES,board=BOARD,bulge=BULGE,fan=FAN,scale=1;       // 厚度跟著書的大小縮，小書不會變成磚頭
  const sag=s=>dip(s)*scale;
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
  // 內容都在右頁，左頁一律空白：0 封面、1 第一頁、2 第二頁…、最後封底；一次一頁時也一樣。
  const lastView=()=>SHEETS.length+1;
  const viewOf=p=>p==='cover'?0:p==='back'?lastView():p+1;
  const placeOf=v=>v<=0?'cover':v>=lastView()?'back':v-1;
  const closed=v=>v<=0||v>=lastView();

  // ---------- 畫書 ----------
  // 書由左右兩半組成，每一半是一塊封面紙板加上一疊書頁。闔起來就是把其中一半折到另一半上面。
  const div=(cls,html='')=>{const d=document.createElement('div');d.className=cls;d.innerHTML=html;return d;};
  const put=(el,css)=>Object.assign(el.style,css);
  function paperHTML(v,side){
    const s=side==='R'&&SHEETS[v-1];
    if(!s)return `<div class="hb-paper hb-paper${side}"></div>`;
    return `<div class="hb-paper hb-paper${side}"><header>${s}</header><div class="hb-body"></div><footer>${v}</footer></div>`;
  }
  const COVER='<div class="hb-cover"><div class="hb-seam"></div><div class="hb-frame"><div class="hb-art"></div><div class="hb-name"><strong>東方故事 <i>II</i> 天朝帝國</strong><em>Celestial Empire</em><span>遊戲說明</span></div></div></div>';
  const BACK='<div class="hb-back"></div>';
  let W=0,H=0,sheetW=0,parts={},pose=null;

  // 一半的書：outer 是封面朝外那一面。sign 是往外的方向（右半 +1、左半 -1），座標從中縫算起。
  function buildHalf(side,outer){
    const sign=side==='R'?1:-1,el=div(`hb-asm hb-asm${side}`),at=(w,x=0)=>({width:w+'px',left:(sign>0?x:-x-w)+'px'});
    const origin=sign>0?'0 0':'100% 0';
    const add=(cls,css,html)=>{const f=div('hb-f '+cls,html);put(f,css);el.append(f);return f;};
    add('hb-outer',{...at(W),transform:`rotateY(180deg) translateZ(${board}px)`},outer);
    const inner=add('hb-inner',at(W));
    add('hb-boardTail',{...at(W),top:H+'px',height:board+'px',transformOrigin:'0 0',transform:'rotateX(-90deg)'});
    add('hb-boardSide',{...at(board,W),transformOrigin:origin,transform:`rotateY(${sign*90}deg)`});
    const tail=add('hb-tail',{...at(W-LIP),top:H+'px',transformOrigin:'0 0'});   // 下緣與書皮切齊：面與面互相穿過時，瀏覽器會漏畫
    const fore=add('hb-fore',{top:LIP+'px',height:H-LIP+'px',transformOrigin:origin});
    const surface=div('hb-surface');el.append(surface);
    // 書頁表面：靠中縫切幾條窄的彎下去，其餘是一整片平的。
    const cuts=[0,6,13,21,31,44,62,90,sheetW],strips=[];
    for(let i=0;i<cuts.length-1;i++){
      const a=cuts[i],b=cuts[i+1],w=b-a,rise=sag(a)-sag(b);
      const f=div('hb-f hb-sheet');
      put(f,{...at(w+(i<cuts.length-2?2:0),0),top:LIP+'px',height:H-LIP+'px',transformOrigin:origin,
        transform:`translate3d(${sign*a}px,0,${-sag(a)}px) rotateY(${-sign*Math.atan2(rise,w)}rad)`});
      f.innerHTML=`<div style="width:${sheetW}px;${sign>0?'left':'right'}:${-a}px"></div>`;
      surface.append(f);strips.push(f.firstChild);
    }
    return {side,sign,el,inner,tail,fore,surface,strips};
  }
  const setPaper=(half,html)=>half.strips.forEach(x=>{x.innerHTML=html;});

  function build(){
    W=root.offsetWidth/(spread?2:1);H=root.offsetHeight;
    scale=clamp(Math.min(W/540,H/660),.45,1);
    pages=PAGES*scale;board=BOARD*scale;bulge=BULGE*scale;fan=FAN*scale;sheetW=W-LIP-fan;
    for(const c of [...stage.children])if(c!==grips)c.remove();   // 把手留在原處：正在拉的時候拿掉它，就會斷手
    const ground=div('hb-ground'),L=buildHalf('L',COVER),R=buildHalf('R',BACK);
    const spine=[...Array(SPINE_STRIPS)].map((_,i)=>{
      const f=div('hb-f hb-spine');f.style.setProperty('--dark',.08+.5*((i+.5)/SPINE_STRIPS-.38)**2*4);return f;
    });
    const cap=div('hb-f hb-cap'),tabs=div('hb-tabs');   // cap：書背裡那一段圓弧的紙緣
    grips.before(ground,L.el,R.el,...spine,cap,tabs);
    parts={ground,L,R,spine,cap,tabs};
  }

  // 每一面的樣子：fl／fr 左半、右半折起來的程度，tl／tr 兩疊書頁的厚度，cx 看得到的部分的中心，open 攤開的程度。
  function stateOf(v){
    if(v<=0)return {fl:1,fr:0,tl:0,tr:pages,cx:W/2,yaw:YAW,tilt:TILT_CLOSED,open:0,left:1};
    if(v>=lastView())return {fl:0,fr:1,tl:pages,tr:0,cx:-W/2,yaw:-YAW,tilt:TILT_CLOSED,open:0,left:1};
    const tl=pages*v/(SHEETS.length+1);
    return {fl:0,fr:0,tl,tr:pages-tl,cx:spread?0:W/2,yaw:0,tilt:TILT_OPEN,open:1,left:spread?1:0};
  }
  const mix=(a,b,t)=>Object.fromEntries(Object.keys(a).map(k=>[k,a[k]+(b[k]-a[k])*t]));
  function setBlock({sign,tail,fore,surface},t,open){
    const none=t<.5;
    for(const x of [tail,fore,surface])x.style.display=none?'none':'';
    if(none)return;
    if(open<.02)surface.style.display='none';                  // 闔著時書頁夾在裡面，不用畫
    surface.style.transform=`translateZ(${t}px)`;
    const outer=W-LIP,top=outer-fan*open,x=v=>(sign>0?v:outer-v).toFixed(1)+'px';
    const curve=[0,6,13,21,31,44,62,90].map(v=>`${x(v)} ${Math.min(t,sag(v)*open).toFixed(1)}px`);
    put(tail,{height:t+'px',transform:`translateZ(${t}px) rotateX(-90deg)`,
      clipPath:`polygon(${[...curve,`${x(top)} 0px`,`${x(outer)} ${t}px`,`${x(0)} ${t}px`].join(',')})`});
    const len=Math.hypot(fan*open,t);
    put(fore,{width:len+'px',left:(sign>0?top:-top-len)+'px',transform:`translateZ(${t}px) rotateY(${sign*Math.atan2(t,fan*open)}rad)`});
  }
  function setPose(p){
    pose=p;
    stage.style.transform=`rotateX(${p.tilt}deg) rotateY(${p.yaw}deg) translate3d(${-p.cx}px,0,${-(board+pages/2)}px)`;
    const {L,R,spine,ground}=parts;
    L.el.style.transform=`translateZ(${board+p.fl*pages}px) rotateY(${180*p.fl}deg)`;
    R.el.style.transform=`translateZ(${board+p.fr*pages}px) rotateY(${-180*p.fr}deg)`;
    L.el.style.display=p.left<.01?'none':'';L.el.style.setProperty('--fade',p.left);
    L.inner.style.display=R.inner.style.display=p.open<.02?'none':'';
    setBlock(L,p.tl,p.open);setBlock(R,p.tr,p.open);
    // 書背：從下面的封面繞到上面的封面，一段圓弧；書攤開時跟著壓平不見。
    const f=Math.max(p.fl,p.fr),dir=p.fl>=p.fr?-1:1,tall=(2*board+pages)*f;
    const pt=i=>{const a=Math.PI*i/SPINE_STRIPS;return [dir*bulge*f*Math.sin(a),tall*(1-Math.cos(a))/2];};
    let run=0;
    spine.forEach((el,i)=>{
      if(f<.03){el.style.display='none';return;}
      const [x0,z0]=pt(i),[x1,z1]=pt(i+1),len=Math.hypot(x1-x0,z1-z0);
      put(el,{display:'',width:len+.8+'px',backgroundPosition:`${-run}px 0`,transform:`translate3d(${x0}px,0,${z0}px) rotateY(${-Math.atan2(z1-z0,x1-x0)}rad)`});
      run+=len;
    });
    const cap=parts.cap,deep=(bulge-2)*f,high=Math.max(0,tall-2);
    // 紙層的紋路接著書頁那一段畫，看起來才是同一疊紙；上下兩端是封面紙板的厚度。
    cap.style.background=`linear-gradient(180deg,#4a260f ${board-1}px,rgba(35,15,3,.6) ${board}px,transparent ${board+pages*.12}px ${board+pages*.78}px,rgba(35,15,3,.5) ${board+pages}px,#4a260f ${board+pages}px),url('/help_edge.jpg') ${dir<0?deep:-(W-LIP)}px ${board-1}px/640px 128px`;
    put(cap,{display:f<.03?'none':'',left:(dir<0?-deep:0)+'px',top:H+'px',width:deep+'px',height:high+'px',transform:`translateZ(${high+1}px) rotateX(-90deg)`,
      borderRadius:dir<0?'100% 0 0 100% / 50% 0 0 50%':'0 100% 100% 0 / 0 50% 50% 0'});
    const x0=-W*(1-p.fl)*p.left,x1=W*(1-p.fr);
    put(ground,{left:x0+'px',width:x1-x0+'px'});
  }
  // 書籤與拉大小的範圍放在看得到的書的邊上。
  function dress(){
    const back=view>=lastView(),{tabs}=parts;
    const x0=view<=0||(!spread&&!back)?0:-W,x1=back?0:W;
    tabs.innerHTML=(back?'':'<button type="button" class="hb-mark" data-hb-home title="回到第一頁" aria-label="回首頁"><span>回</span><span>首</span><span>頁</span></button>')
      +'<button type="button" class="hb-mark hb-close" data-hb-close title="關閉說明書（Esc）" aria-label="關閉說明書"><span>關</span><span>閉</span></button>';
    const z=board+(back?pages*.5:closed(view)?pages-3:Math.max(4,stateOf(view).tr*.5));
    put(tabs,{left:(back?bulge-12:view<=0?W+2:W-LIP-11)+'px',transform:`translateZ(${z}px)`,display:''});
    const s=stateOf(view),top=closed(view)?2*board+pages:board+Math.max(s.tl,s.tr);
    put(grips,{left:x0+'px',width:x1-x0+'px',transform:`translateZ(${top+1}px)`});   // 蓋在最上面，才不會被書皮擋住
    grips.dataset.side=view<=0?'cover':back?'back':'';
  }
  function paint(){
    root.classList.toggle('is-single',!spread);
    setPaper(parts.L,paperHTML(view,'L'));setPaper(parts.R,paperHTML(clamp(view,1,SHEETS.length),'R'));
    setPose(stateOf(view));dress();
  }
  function render(){
    endTurn();
    spread=root.offsetWidth>=SPREAD_MIN;
    root.style.setProperty('--hb-font',clamp(root.offsetWidth/(spread?2:1)/30,13,20)+'px');
    view=viewOf(place);build();paint();
  }

  // ---------- 翻頁 ----------
  function endTurn(){if(turning){const t=turning;turning=null;t.finish();}}
  // 播放一段動畫；中途被打斷（連點、拉大小、關書）時由 endTurn() 直接收尾。
  function animate(ms,step,done){
    step(0);
    const start=performance.now();
    let frame=requestAnimationFrame(function tick(now){
      const t=clamp((now-start)/ms,0,1);
      step(t);
      if(t<1)frame=requestAnimationFrame(tick);else endTurn();
    });
    const timer=setTimeout(endTurn,ms+400);                     // 分頁在背景時不會跑動畫，仍要收尾
    turning={finish(){cancelAnimationFrame(frame);clearTimeout(timer);done();}};
  }
  function show(to){
    to=clamp(to,0,lastView());
    if(to===view)return;
    endTurn();
    const from=view,forward=to>from,a=stateOf(from),b=stateOf(to);
    view=to;place=placeOf(to);persist();
    if(closed(from)||closed(to)){                               // 打開或闔上：封面紙板連著書頁一起轉
      const page=clamp(closed(to)?from:to,1,SHEETS.length);
      setPaper(parts.R,paperHTML(page,'R'));parts.tabs.style.display='none';
      animate(COVER_MS,t=>setPose(mix(a,b,ease(t))),paint);
      return;
    }
    // 翻一張：正面是右頁，背面是空白的左頁；底下先換成翻完之後看得到的那一頁。
    const right=forward?from:to;
    setPaper(parts.R,paperHTML(forward?to:from,'R'));
    const w=sheetW/STRIPS,leaf=div('hb-leaf');
    leaf.setAttribute('aria-hidden','true');
    const front=paperHTML(right,'R'),back=paperHTML(0,'L');
    put(leaf,{top:LIP+'px',height:H-LIP+'px'});
    const pieces=[...Array(STRIPS)].map((_,i)=>{
      const el=div('hb-strip',`<div class="hb-face"><div style="width:${sheetW}px;left:${-i*w}px">${front}</div><b></b></div>`
        +`<div class="hb-face hb-reverse"><div style="width:${sheetW}px;right:${-i*w}px">${back}</div><b></b></div>`);
      el.style.width=w+(i<STRIPS-1?.8:0)+'px';                  // 多一點點重疊，不露縫
      leaf.append(el);
      return {el,faces:el.children,shades:el.querySelectorAll('.hb-face>b')};
    });
    stage.append(leaf);
    const z0=board+(forward?a.tr:a.tl),z1=board+(forward?b.tl:b.tr);   // 從這一疊的表面，落到另一疊的表面
    animate(TURN_MS,t=>{
      setPose(mix(a,b,t));
      const base=z0+(z1-z0)*t+1.2,fade=spread?1:clamp((forward?1-t:t)*4,0,1);
      curl(t,sheetW,forward).forEach((q,i)=>{
        const {el,faces,shades}=pieces[i];
        el.style.transform=`translate3d(${q.x}px,0,${base+q.z-sag(i*w)}px) rotateY(${-q.deg}deg)`;
        shades[0].style.opacity=clamp(q.deg/90,0,1)*.42;        // 紙面越立起來越暗
        shades[1].style.opacity=clamp((180-q.deg)/90,0,1)*.42;
        if(!spread)faces[0].style.opacity=faces[1].style.opacity=fade;
      });
      stage.style.setProperty('--shade',Math.sin(Math.PI*t)*.9);   // 掀起的書頁落在下面的影子
    },()=>{leaf.remove();stage.style.setProperty('--shade',0);paint();});
  }
  // 闔著的書整本翻面：封面 ⇄ 書背。封面朝上的書轉半圈，就是書背朝上的書。
  function tumble(to){
    endTurn();
    const toBack=to>0,p=stateOf(0);
    view=to;place=placeOf(to);persist();
    parts.tabs.style.display='none';
    animate(TUMBLE_MS,t=>{const e=ease(t);setPose({...p,yaw:YAW+(180-2*YAW)*(toBack?e:1-e)});},paint);
  }

  // ---------- 點擊與拖曳 ----------
  let drag=null,moved=false;
  stage.addEventListener('click',e=>{
    const t=e.target instanceof Element?e.target:null;
    if(!t)return;
    if(moved){moved=false;return;}                              // 剛剛是拖著書走，不翻頁
    if(t.closest('[data-hb-close]'))close();
    else if(t.closest('[data-hb-home]'))show(viewOf(0));
    else if(t.closest('.hb-f')){
      const r=root.getBoundingClientRect();
      if(view<=0)show(1);                                       // 封面、書背點哪裡都一樣
      else if(view>=lastView())show(view-1);
      else show(view+(e.clientX<r.left+r.width/2?-1:1));
    }
  });
  stage.addEventListener('pointerdown',e=>{
    bringToFront(root);moved=false;
    if(e.button!==0||!(e.target instanceof Element)||e.target.closest('button,.hb-grip'))return;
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
    else return;
    e.preventDefault();e.stopPropagation();
  });

  // 闔著的書像放在一大張白紙上：封面左側、書背右側一直到畫面邊緣，點了就整本翻面。
  // 不另外蓋一層東西，只看點在哪裡，所以按鈕、輸入欄照常能用，也還能捲動、選取後面的文字。
  const BUSY='#helpBook,button,a,input,textarea,select,label,summary,dialog,form,iframe,[role],[tabindex],[contenteditable],.aov-area,.float-resize';
  function onPaper(e){
    if(root.hidden||!closed(view)||!(e.target instanceof Element)||e.target.closest(BUSY)||document.querySelector('dialog:modal'))return false;
    const v=visible();
    return view<=0?e.clientX<v.left:e.clientX>v.left+v.width;
  }
  let press=null;
  window.addEventListener('pointerdown',e=>{press={x:e.clientX,y:e.clientY};},true);
  window.addEventListener('click',e=>{
    if(e.button!==0||!onPaper(e))return;
    if(press&&Math.hypot(e.clientX-press.x,e.clientY-press.y)>6)return;   // 在選取文字或拖視窗、拖地圖
    tumble(view<=0?lastView():0);
  },true);
  window.addEventListener('pointermove',e=>document.documentElement.classList.toggle('hb-on-paper',onPaper(e)),true);

  // 書開著時按 Esc 就關書，不管游標在書上還是在指令欄；正在選字（輸入法）或有對話框擋在前面時不搶。
  window.addEventListener('keydown',e=>{
    if(e.key!=='Escape'||root.hidden||e.isComposing||e.keyCode===229||document.querySelector('dialog:modal'))return;
    e.preventDefault();e.stopPropagation();close();
  },true);

  // ---------- 位置與大小 ----------
  // 封面、封底時只看得到半本（置中），所以拉邊框、擋在畫面內都以「看得到的那塊」計算，再換算回整本。
  const half=()=>spread&&closed(view);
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
    const width=Math.min(1080,window.innerWidth-MARK-60),height=Math.min(700,window.innerHeight-200);   // 斜放的書下緣會多伸出一截，別蓋到指令欄
    return {left:(window.innerWidth-width)/2,top:Math.max(0,(window.innerHeight-height)/2-25),width,height};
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
  function close(){endTurn();root.hidden=true;document.documentElement.classList.remove('hb-on-paper');setButton(false);persist();}
  openButton?.addEventListener('click',()=>{if(root.hidden){open();root.focus({preventScroll:true});}else close();});
  if(isOpen)open();
  return {open,close};
}
