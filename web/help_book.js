// 「說明」書本（使用者指示，2026-12-31；設計文件：docs/WEB_HELP_BOOK.md）。
//   - 視窗本身透明沒有底色，看得到的只有書；書畫在 WebGL 畫布上，形狀見 help_book_shape.js、畫法見 help_book_gl.js。
//   - 拉四個角落：整本書連字一起等比例放大縮小。拉四邊：只改書的寬或高，字的大小與斷行都不變，碰到文字邊緣就停住。
//   - 點左邊那頁往前翻，點右邊那頁往後翻，書頁會彎起來翻過去；按住書頁移動則是拖著整本走。
//   - 「回首頁」與「關閉」書籤只在內頁，夾在書的右上側邊；按 Esc 或再按一次「說明」都能關書。
//   - 開關、位置、大小與翻到的地方存在 sessionStorage：重新整理還在，關閉網頁就清掉。
//   - 點目錄、「help …」這類連結，會一頁頁快速翻到那一頁；「回首頁」也是。
// 內頁照排版 PDF 畫，見 help_book_page.js。
import {bringToFront} from './float_window.js';
import {createBook} from './help_book_gl.js';
import {clamp,mix,LIP} from './help_book_shape.js';
import {loadPages,drawPage,layout,linkAt,PDF_W,PDF_H,MIN_W,MIN_H} from './help_book_page.js';

const MARK=36;                                // 右側書籤凸出的寬度
const SPREAD_MIN=640,ZOOM_MIN=.7;              // 畫面放不下 SPREAD_MIN 寬就一次只顯示一頁；字最小縮到 ZOOM_MIN
const TILT_OPEN=22,TILT_CLOSED=23,YAW=6;       // 書斜放的角度：後仰、左右轉
const TURN_MS=950,COVER_MS=1150,TUMBLE_MS=1200;
const RIFFLE_MAX=12,RIFFLE_LEAF=560,RIFFLE_GAP=130,RIFFLE_SPREAD=1000;   // 快速翻頁：最多翻幾張、一張多久、隔多久翻下一張、全部最慢隔多久
const EDGE=16,CORNER=34;                       // 離書緣多近算拉邊框、離角落多近算一起拉
const ease=t=>t<.5?4*t*t*t:1-(-2*t+2)**3/2;

export function setupHelpBook({root,openButton,storageKey,onUnsupported=()=>{}}){
  if(!root)return {open(){},close(){}};
  root.innerHTML='<canvas class="hb-canvas" aria-hidden="true"></canvas><div class="hb-hit"></div>'
    +'<button type="button" class="hb-tab" data-hb-home title="回到第一頁" aria-label="回首頁"></button>'
    +'<button type="button" class="hb-tab" data-hb-close title="關閉說明書（Esc）" aria-label="關閉說明書"></button><p class="hb-live" aria-live="polite"></p>';
  const canvas=root.querySelector('canvas'),stage=root.querySelector('.hb-hit'),live=root.querySelector('.hb-live');
  const tabs=[...root.querySelectorAll('.hb-tab')];
  let geometry=null,isOpen=false,spread=true,view=0,turning=null,book=null,data=null,zoom=1,pose=null,seen=null,hull=[];
  let place='cover';                 // 翻到哪裡：cover、back，或第幾頁（從 0 起算）

  try{
    const s=JSON.parse(sessionStorage.getItem(storageKey)||'null');
    if(s){
      isOpen=!!s.open;geometry=s.geometry||null;
      if(s.place==='back'||Number.isInteger(s.place)&&s.place>=0)place=s.place;
    }
  }catch(_){}
  const persist=()=>{try{sessionStorage.setItem(storageKey,JSON.stringify({open:!root.hidden,geometry,place}));}catch(_){}};

  // ---------- 哪一面有哪幾頁 ----------
  // 內容都在右頁，左頁一律空白：0 封面、1 第一頁、2 第二頁…、最後封底；一次一頁時也一樣。
  const lastView=()=>data.pages.length+1;
  const viewOf=p=>p==='cover'?0:p==='back'?lastView():p+1;
  const placeOf=v=>v<=0?'cover':v>=lastView()?'back':v-1;
  const closed=v=>v<=0||v>=lastView();

  // ---------- 畫書 ----------
  const pageW=()=>root.offsetWidth/(spread?2:1);
  const share=v=>.2+.6*clamp(v,1,data.pages.length)/lastView();     // 左邊那疊佔多少：翻到越後面，左邊越厚
  // 每一面的樣子：side 哪面朝上、o 攤開的程度、cx 看得到的部分的中心、left 左半看不看得到（一次一頁時攤開就收掉）。
  function poseOf(v,w=pageW()){
    if(v<=0)return {side:'cover',o:0,f:share(1),cx:w/2,yaw:YAW,tilt:TILT_CLOSED,left:1,page:0};
    if(v>=lastView())return {side:'back',o:0,f:share(data.pages.length),cx:-w/2,yaw:-YAW,tilt:TILT_CLOSED,left:1,page:data.pages.length-1};
    return {side:'cover',o:1,f:share(v),cx:spread?0:w/2,yaw:0,tilt:TILT_OPEN,left:spread?1:0,page:v-1};
  }
  const blend=(a,b,t)=>{
    const p={...b};
    for(const k of ['o','f','cx','yaw','tilt','left'])p[k]=mix(a[k],b[k],t);
    p.side=a.side==='back'||b.side==='back'?'back':'cover';     // 攤開時兩種算法結果相同，往書背走就全程用書背那種
    return p;
  };
  function setPose(p){
    pose=p;
    const W=pageW(),H=root.offsetHeight;
    if(!W||!H)return;
    seen=book.draw(p,{W,H,k:clamp(Math.min(W/540,H/660),.45,1),x:root.offsetLeft+root.offsetWidth/2,y:root.offsetTop+H/2,tabs:true});
    hull=hullOf(seen.points);
    if(turning)return;
    stage.style.clipPath=poly(grow(hull,6));
    tabs.forEach((b,i)=>{b.hidden=!seen.tabs[i];if(seen.tabs[i])b.style.clipPath=poly(seen.tabs[i]);});
  }
  const redraw=()=>{if(pose&&!root.hidden)setPose(pose);};
  const poly=pts=>`polygon(${pts.map(([x,y])=>`${x.toFixed(1)}px ${y.toFixed(1)}px`).join(',')})`;
  function hullOf(pts){
    const s=[...pts].sort((a,b)=>a[0]-b[0]||a[1]-b[1]),half=list=>{
      const out=[];
      for(const p of list){
        while(out.length>1){const [a,b]=out.slice(-2);if((b[0]-a[0])*(p[1]-a[1])-(b[1]-a[1])*(p[0]-a[0])>0)break;out.pop();}
        out.push(p);
      }
      return out.slice(0,-1);
    };
    return [...half(s),...half(s.reverse())];
  }
  const middle=pts=>[0,1].map(i=>(Math.min(...pts.map(p=>p[i]))+Math.max(...pts.map(p=>p[i])))/2);
  const grow=(pts,d)=>{const m=middle(pts);return pts.map(p=>{const x=p[0]-m[0],y=p[1]-m[1],l=Math.hypot(x,y)||1;return [p[0]+x/l*d,p[1]+y/l*d];});};
  function paint(){setPose(poseOf(view));live.textContent=closed(view)?(view<=0?'封面':'書背'):`第 ${view-1+data.first} 頁 ${data.pages[view-1].t}`;}
  let dressed='',dressTimer=0;
  const sizePages=()=>{const W=pageW(),H=root.offsetHeight;book.setPages(W,H,`${W}x${H}x${zoom}`);};
  function dress(){                                             // 封面與書頁的貼圖照書的大小重畫
    const W=pageW(),H=root.offsetHeight,now=`${W}x${H}`;
    sizePages();
    if(now===dressed)return;
    dressed=now;book.dress(W,H);
  }
  function render(){
    endTurn();
    view=viewOf(place);
    clearTimeout(dressTimer);
    if(!dressed)dress();
    else{                                                       // 拉的途中先沿用舊貼圖；只有拉邊時內頁馬上重排，字才不會跟著變形
      if(!rs||rs.dir.length===1)sizePages();
      dressTimer=setTimeout(()=>{if(!root.hidden){dress();redraw();}},120);
    }
    paint();
  }

  // ---------- 翻頁 ----------
  function endTurn(){if(turning){const t=turning;turning=null;t.finish();}}
  // 播放一段動畫；中途被打斷（連點、拉大小、關書）時由 endTurn() 直接收尾。
  function animate(ms,step,done){
    let start=0,frame=0;
    const timer=setTimeout(endTurn,ms+600);                     // 分頁在背景時不會跑動畫，仍要收尾
    turning={finish(){cancelAnimationFrame(frame);clearTimeout(timer);done();}};
    for(const b of tabs)b.hidden=true;
    const tick=now=>{
      start||=now;                                              // 從第一格真正畫出來才開始計時，開頭才不會跳一截
      const t=clamp((now-start)/ms,0,1);
      step(t);
      if(t<1)frame=requestAnimationFrame(tick);else endTurn();
    };
    frame=requestAnimationFrame(tick);
  }
  const fade=u=>spread?1:clamp((1-u)*3,0,1);                    // 一次一頁時，翻過去的紙要淡掉
  function show(to){
    to=clamp(to,0,lastView());
    if(to===view)return;
    endTurn();
    const from=view,a=poseOf(from),b=poseOf(to);
    view=to;place=placeOf(to);persist();
    if(closed(from)||closed(to)){                               // 打開或闔上：封面紙板連著書頁一起轉
      const inner=closed(to)?a:b;                               // 中間看得到的都是攤開那一面的頁
      const p=closed(from)?{...a,f:b.f}:a,q=closed(to)?{...b,f:a.f}:b;
      animate(COVER_MS,t=>setPose({...blend(p,q,ease(t)),page:inner.page}),paint);
      return;
    }
    if(Math.abs(to-from)>1){riffle(from,to,a,b);return;}
    // 翻一張：正面是右頁，背面是空白的左頁；往前翻就是倒著放。
    const forward=to>from,lo=forward?a:b,hi=forward?b:a;
    animate(TURN_MS,t=>{
      const u=forward?t:1-t;                                    // 快慢已經算在紙的彎法裡，這裡用等速
      setPose({...blend(lo,hi,u),page:hi.page,leaves:[{t:u,from:lo.f,to:hi.f,page:lo.page,fade:fade(u)}]});
    },paint);
  }
  // 跳到遠處的頁：一張接一張快速翻過去，開始與停下慢、中間快。太遠就只翻頭尾幾張，不把中間每一張都翻完。
  function riffle(from,to,a,b){
    const forward=to>from,lo=forward?a:b,hi=forward?b:a,first=lo.page,last=hi.page,n=Math.min(last-first,RIFFLE_MAX),half=n/2;
    const face=i=>last-first===n||i<half?first+i:last-n+i;       // 第 i 張的正面是哪一頁；face(n) 就是目的地
    const spanMs=Math.min(RIFFLE_SPREAD,RIFFLE_GAP*(n-1)),total=spanMs+RIFFLE_LEAF;
    const startOf=i=>spanMs*(.5-Math.sin(Math.asin(1-2*i/(n-1))/3));
    for(let i=0;i<=n;i++)book.prepare(face(i),face(i)!==to-1);
    animate(total,t=>{
      const u=forward?t:1-t,now=u*total,f=mix(lo.f,hi.f,ease(u)),leaves=[];
      let begun=0;
      for(let i=0;i<n;i++){
        const p=(now-startOf(i))/RIFFLE_LEAF;
        if(p>0)begun=i+1;
        if(p>0&&p<1)leaves.push({t:p,from:f,to:f,page:face(i),fade:fade(p)});
      }
      setPose({...blend(lo,hi,u),f,page:face(begun),leaves});
    },paint);
  }
  // 闔著的書整本翻面：封面 ⇄ 書背。封面朝上的書轉半圈，剛好就是書背朝上的書。
  function tumble(to){
    endTurn();
    const back=to>0,p=poseOf(0);
    view=to;place=placeOf(to);persist();
    animate(TUMBLE_MS,t=>{const e=ease(t),u=back?e:1-e;setPose({...p,yaw:mix(YAW,180-YAW,u)});},paint);
  }

  // ---------- 點擊與拖曳 ----------
  let drag=null,rs=null,moved=false;
  function linkUnder(e){                                        // 滑鼠底下的連結通到第幾頁，沒有就是 -1
    if(closed(view)||turning)return -1;
    const at=seen.pick(e.clientX,e.clientY),w=pageW()-LIP,h=root.offsetHeight-2*LIP;
    return at?linkAt(data.pages[view-1],layout(w,h,zoom),at[0]*w,at[1]*h):-1;
  }
  stage.addEventListener('click',e=>{
    if(moved){moved=false;return;}                              // 剛剛是拖著書走，不翻頁
    if(view<=0)show(1);                                         // 封面、書背點哪裡都一樣
    else if(view>=lastView())show(view-1);
    else if(linkUnder(e)>=0)show(viewOf(linkUnder(e)));
    else{
      const [p,q]=seen.gutter,t=(e.clientY-p[1])/((q[1]-p[1])||1);
      const mid=spread?p[0]+(q[0]-p[0])*t:root.offsetLeft+root.offsetWidth/2;
      show(view+(e.clientX<mid?-1:1));
    }
  });
  tabs[0].addEventListener('click',()=>show(viewOf(0)));
  tabs[1].addEventListener('click',()=>close());
  // 滑鼠在書的哪一邊：靠近邊緣就是拉大小，回傳 n、s、e、w 的組合；其他地方是空字串。
  function edgeAt(x,y){
    const by=f=>hull.reduce((a,b)=>f(b)>f(a)?b:a),tl=by(p=>-p[0]-p[1]),tr=by(p=>p[0]-p[1]),br=by(p=>p[0]+p[1]),bl=by(p=>p[1]-p[0]);
    for(const [d,c] of [['nw',tl],['ne',tr],['se',br],['sw',bl]])if(Math.hypot(x-c[0],y-c[1])<CORNER)return d;
    const far=(a,b)=>{const u=b[0]-a[0],v=b[1]-a[1],l=u*u+v*v||1,t=clamp(((x-a[0])*u+(y-a[1])*v)/l,0,1);return Math.hypot(x-a[0]-u*t,y-a[1]-v*t);};
    const [best]=[['n',far(tl,tr)],['s',far(bl,br)],['w',far(tl,bl)],['e',far(tr,br)]].sort((a,b)=>a[1]-b[1]);
    return best[1]<EDGE?best[0]:'';
  }
  const CURSOR={n:'ns',s:'ns',e:'ew',w:'ew',nw:'nwse',se:'nwse',ne:'nesw',sw:'nesw'};
  stage.addEventListener('pointermove',e=>{
    if(drag||rs||turning)return;
    const d=edgeAt(e.clientX,e.clientY);stage.style.cursor=d?CURSOR[d]+'-resize':closed(view)||linkUnder(e)>=0?'pointer':'default';
  });
  stage.addEventListener('pointerdown',e=>{
    bringToFront(root);moved=false;
    if(e.button!==0)return;
    const dir=turning?'':edgeAt(e.clientX,e.clientY);
    if(dir)rs={id:e.pointerId,dir,x:e.clientX,y:e.clientY,...visible(),top:root.offsetTop,height:root.offsetHeight,zoom};
    else drag={id:e.pointerId,x:e.clientX,y:e.clientY,left:root.offsetLeft,top:root.offsetTop};
    try{stage.setPointerCapture(e.pointerId);}catch(_){}
  });
  stage.addEventListener('dragstart',e=>e.preventDefault());
  stage.addEventListener('pointermove',e=>{
    if(!drag||e.pointerId!==drag.id)return;
    const dx=e.clientX-drag.x,dy=e.clientY-drag.y;
    if(!moved&&Math.hypot(dx,dy)<6)return;
    moved=true;root.classList.add('is-dragging');
    moveTo(drag.left+dx,drag.top+dy);redraw();
  });
  const endDrag=e=>{
    if(!drag||e.pointerId!==drag.id)return;
    drag=null;root.classList.remove('is-dragging');
    if(moved)saveGeometry();
  };
  stage.addEventListener('pointerup',endDrag);
  stage.addEventListener('pointercancel',endDrag);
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
    const xs=hull.map(p=>p[0]);
    return view<=0?e.clientX<Math.min(...xs):e.clientX>Math.max(...xs);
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
  const wide=()=>window.innerWidth-MARK>=SPREAD_MIN;
  const sizeFor=z=>({width:(PDF_W*z+LIP)*(wide()?2:1),height:PDF_H*z+2*LIP,zoom:z});     // 和 PDF 一頁同比例的書
  function defaultGeometry(){
    const room=Math.min(850,window.innerHeight-150);             // 斜放的書下緣會多伸出一截，別蓋到指令欄
    const z=Math.max(.5,Math.min((room-2*LIP)/PDF_H,((window.innerWidth-MARK-(wide()?40:4))/(wide()?2:1)-LIP)/PDF_W)),g=sizeFor(z);
    return {...g,spread:wide(),left:(window.innerWidth-MARK-g.width)/2,top:Math.max(0,(window.innerHeight-g.height)/2-25)};
  }
  function applyGeometry(){
    spread=wide();
    const g=geometry?.zoom&&geometry.spread===spread?geometry:defaultGeometry();
    const r=Math.min(1,(window.innerWidth-MARK)/g.width,window.innerHeight/g.height);    // 視窗變小時整本等比例縮進來
    zoom=g.zoom*r;
    root.style.width=g.width*r+'px';root.style.height=g.height*r+'px';
    moveTo(g.left,g.top);
  }
  function saveGeometry(){
    geometry={left:root.offsetLeft,top:root.offsetTop,width:root.offsetWidth,height:root.offsetHeight,zoom,spread};
    persist();
  }
  stage.addEventListener('pointermove',e=>{
    if(!rs||e.pointerId!==rs.id)return;
    const {dir}=rs,dx=e.clientX-rs.x,dy=e.clientY-rs.y,right=rs.left+rs.width,bottom=rs.top+rs.height;
    if(!moved&&Math.hypot(dx,dy)<4)return;
    moved=true;root.classList.add('is-resizing');
    const count=half()||!spread?1:2,roomW=(dir.includes('w')?right:window.innerWidth-MARK/(half()?2:1)-rs.left),roomH=dir.includes('n')?bottom:window.innerHeight-rs.top;
    let w=rs.width,h=rs.height;
    if(dir.length===2){                                         // 角落：寬、高、字一起等比例
      const sx=dir.includes('e')?dx:-dx,sy=dir.includes('s')?dy:-dy;
      const r=clamp((sx*rs.width+sy*rs.height)/(rs.width**2+rs.height**2)+1,Math.min(1,ZOOM_MIN/rs.zoom),Math.max(1,Math.min(roomW/rs.width,roomH/rs.height)));
      w*=r;h*=r;zoom=rs.zoom*r;
    }else if(dir==='e'||dir==='w')w=clamp(w+(dir==='e'?dx:-dx),Math.min(w,count*(MIN_W*zoom+LIP)),roomW);   // 停在文字邊緣
    else h=clamp(h+(dir==='s'?dy:-dy),Math.min(h,MIN_H*zoom+2*LIP),roomH);
    setVisible(dir.includes('w')?right-w:rs.left,w);
    root.style.height=h+'px';root.style.top=(dir.includes('n')?bottom-h:rs.top)+'px';
  });
  const endResize=e=>{
    if(!rs||e.pointerId!==rs.id)return;
    rs=null;root.classList.remove('is-resizing');if(moved)saveGeometry();
  };
  stage.addEventListener('pointerup',endResize);
  stage.addEventListener('pointercancel',endResize);
  let size='';
  new ResizeObserver(()=>{
    const now=`${root.offsetWidth}x${root.offsetHeight}`;
    if(root.hidden||!root.offsetWidth||now===size)return;
    size=now;render();
  }).observe(root);
  window.addEventListener('resize',()=>{if(!root.hidden&&root.offsetWidth){applyGeometry();redraw();}});

  // ---------- 開關 ----------
  function setButton(on){openButton?.classList.toggle('active',on);openButton?.setAttribute('aria-pressed',String(on));}
  let opening=false;
  async function open(){
    if(opening||!root.hidden)return;
    opening=true;
    try{
      data??=await loadPages();
      book??=createBook(canvas,redraw,(x,i,w,h)=>drawPage(x,data,i,layout(w,h,zoom),j=>book.refresh(j)));
    }catch(_){}
    opening=false;
    if(!data||!book){onUnsupported();return;}                   // 內容載不到，或瀏覽器不能畫立體圖：照舊在遊戲裡顯示說明
    if(Number.isInteger(place)&&!data.pages[place])place='cover';
    root.hidden=false;
    applyGeometry();render();
    bringToFront(root);setButton(true);persist();
  }
  function close(){endTurn();root.hidden=true;document.documentElement.classList.remove('hb-on-paper');setButton(false);persist();}
  openButton?.addEventListener('click',async()=>{if(root.hidden){await open();if(!root.hidden)root.focus({preventScroll:true});}else close();});
  if(isOpen)open();
  return {open,close};
}
