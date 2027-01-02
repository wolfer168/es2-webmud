// 把說明書畫到 WebGL 畫布上（形狀在 help_book_shape.js，設計文件：docs/WEB_HELP_BOOK.md）。
import {section,leaf,shadeLine,clamp,mix,smooth,LIP,N} from './help_book_shape.js';

const EYE=2600,TILE=440;                        // 視距、皮革花紋一格的大小（像素）
const VS=`#version 300 es
in vec3 p;in vec2 uv;in vec2 c;uniform vec2 view;uniform vec2 mid;out vec2 t;out vec2 s;
void main(){float w=1.-p.z/${EYE}.;vec2 q=(mid+p.xy/w)/view*2.-1.;gl_Position=vec4(q.x*w,-q.y*w,-p.z/3000.*w,w);t=uv;s=c;}`;
const FS=`#version 300 es
precision highp float;in vec2 t;in vec2 s;uniform sampler2D img;uniform int kind;out vec4 o;
void main(){
  if(kind==1){vec2 d=max(abs(t)-vec2(1.),0.);float a=smoothstep(1.,0.,length(d))*s.x;o=vec4(0.,0.,0.,a);return;}
  vec4 k=texture(img,t,-.6);float b=s.x;
  vec3 m=mix(vec3(.34,.22,.13),vec3(1.),clamp(b,0.,1.))*max(b,1.);
  o=vec4(k.rgb*m*k.a,k.a)*s.y;}`;

const unit=v=>{const l=Math.hypot(...v)||1;return v.map(x=>x/l);};
const SUN=unit([-.42,-.5,.86]);
const image=src=>new Promise(done=>{const i=new Image();i.onload=()=>done(i);i.onerror=()=>done(null);i.src=src;});

// drawContent(x,第幾頁,寬,高)：把內頁的字畫上去（help_book_page.js）
export function createBook(canvas,onReady,drawContent){
  const gl=canvas.getContext('webgl2',{alpha:true,antialias:true,premultipliedAlpha:true});
  if(!gl)return null;
  let prog,loc,buf,tex={},art={},lost=false,size={W:0,H:0},paperArt=null,pageKey='',pageW=0,pageH=0;
  const pages=new Map(),KEEP=16;                // 畫好的內頁貼圖：只留最近用到的幾頁

  function init(){
    prog=gl.createProgram();
    for(const [type,src] of [[gl.VERTEX_SHADER,VS],[gl.FRAGMENT_SHADER,FS]]){
      const s=gl.createShader(type);gl.shaderSource(s,src);gl.compileShader(s);gl.attachShader(prog,s);
    }
    gl.linkProgram(prog);gl.useProgram(prog);
    loc=Object.fromEntries(['view','mid','kind'].map(n=>[n,gl.getUniformLocation(prog,n)]));
    buf=gl.createBuffer();gl.bindBuffer(gl.ARRAY_BUFFER,buf);
    [['p',3,0],['uv',2,12],['c',2,20]].forEach(([n,k,off])=>{const a=gl.getAttribLocation(prog,n);gl.enableVertexAttribArray(a);gl.vertexAttribPointer(a,k,gl.FLOAT,false,28,off);});
    gl.enable(gl.BLEND);gl.blendFunc(gl.ONE,gl.ONE_MINUS_SRC_ALPHA);gl.depthFunc(gl.LEQUAL);
    tex={};
  }
  function upload(name,src,repeat){
    tex[name]??=gl.createTexture();
    gl.bindTexture(gl.TEXTURE_2D,tex[name]);
    gl.pixelStorei(gl.UNPACK_PREMULTIPLY_ALPHA_WEBGL,false);
    gl.texImage2D(gl.TEXTURE_2D,0,gl.RGBA,gl.RGBA,gl.UNSIGNED_BYTE,src);
    gl.generateMipmap(gl.TEXTURE_2D);
    gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MIN_FILTER,gl.LINEAR_MIPMAP_LINEAR);
    const wrap=repeat?gl.REPEAT:gl.CLAMP_TO_EDGE;
    gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_S,wrap);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_T,wrap);
    const an=gl.getExtension('EXT_texture_filter_anisotropic');
    if(an)gl.texParameterf(gl.TEXTURE_2D,an.TEXTURE_MAX_ANISOTROPY_EXT,Math.min(8,gl.getParameter(an.MAX_TEXTURE_MAX_ANISOTROPY_EXT)));
  }

  // ---------- 貼圖：封面、書頁、書籤都先畫在 2D 畫布上 ----------
  const sheet=(w,h,scale,draw)=>{
    const c=document.createElement('canvas');c.width=Math.max(1,Math.round(w*scale));c.height=Math.max(1,Math.round(h*scale));
    const x=c.getContext('2d');x.scale(c.width/w,c.height/h);draw(x);return c;
  };
  const box=(x,l,t,w,h,r)=>{x.beginPath();x.roundRect(l,t,w,h,r);};
  function drawLeather(x,W,H){
    if(!art.leather){x.fillStyle='#8b4e22';x.fillRect(0,0,W,H);return;}
    for(let i=0;i<W;i+=TILE)for(let j=0;j<H;j+=TILE)x.drawImage(art.leather,i,j,TILE,TILE);
  }
  function drawCover(x,W,H){
    drawLeather(x,W,H);
    // 靠書脊的壓溝與車縫線
    let g=x.createLinearGradient(0,0,26,0);g.addColorStop(0,'rgba(20,8,2,0)');g.addColorStop(.45,'rgba(20,8,2,.55)');g.addColorStop(.7,'rgba(20,8,2,.35)');g.addColorStop(1,'rgba(255,215,160,.12)');
    x.fillStyle=g;x.fillRect(0,0,26,H);
    x.save();box(x,32,22,8,H-44,4);x.fillStyle='#3f200d';x.shadowColor='rgba(0,0,0,.6)';x.shadowBlur=4;x.fill();x.shadowColor='transparent';x.clip();
    x.strokeStyle='#d39c5f';x.lineWidth=3.6;for(let y=14;y<H;y+=7){x.beginPath();x.moveTo(30,y+4);x.lineTo(42,y-2);x.stroke();}
    x.restore();
    const l=62,t=40,w=W-l-34,h=H-t-40;
    x.save();x.shadowColor='rgba(245,195,135,.5)';x.shadowOffsetY=1.5;x.fillStyle='#30160a';box(x,l,t,w,h,6);x.fill();x.restore();
    x.fillStyle='#6e3c1b';box(x,l+1,t+1,w-2,h-2,6);x.fill();
    x.strokeStyle='rgba(48,22,8,.85)';x.lineWidth=2;box(x,l+8,t+8,w-16,h-16,3);x.stroke();
    x.strokeStyle='rgba(235,180,115,.45)';x.lineWidth=1;box(x,l+9.5,t+9.5,w-19,h-19,2);x.stroke();
    x.save();box(x,l+10,t+10,w-20,h-20,2);x.clip();
    x.save();x.translate(l,t);drawLeatherPlain(x,w,h);x.restore();
    x.restore();
    // 書名牌
    const iw=w-44,q=iw/100,ph=q*(3.4+3.2+(6.6+5.2+5)*1.25+3.2),py=t+h-16-ph,px=l+22;
    x.save();x.shadowColor='rgba(245,195,135,.45)';x.shadowOffsetY=1.5;g=x.createRadialGradient(px+iw/2,py+ph*.4,0,px+iw/2,py+ph*.4,iw*.6);g.addColorStop(0,'#4a2411');g.addColorStop(1,'#2b1207');
    x.fillStyle=g;box(x,px,py,iw,ph,4);x.fill();x.restore();
    x.strokeStyle='rgba(222,174,88,.75)';x.lineWidth=1.2;box(x,px+4.6,py+4.6,iw-9.2,ph-9.2,2);x.stroke();
    let y=py+q*3.4;
    const cjk='"DFKai-SB","BiauKai","Noto Serif TC","PMingLiU",serif',latin='Georgia,"Times New Roman",serif';
    const line=(size,gap,runs)=>{
      const px0=q*size,sp=px0*gap;x.textBaseline='middle';
      const chars=runs.flatMap(([s,font])=>[...s].map(ch=>({ch,font:font.replace('$',px0+'px')})));
      let total=-sp;for(const c of chars){x.font=c.font;c.w=x.measureText(c.ch).width;total+=c.w+sp;}
      const cy=y+px0*.625,f=x.createLinearGradient(0,y,0,y+px0*1.25);
      f.addColorStop(0,'#fbe9b4');f.addColorStop(.48,'#e3b659');f.addColorStop(.56,'#c08a36');f.addColorStop(1,'#efcf83');
      x.save();x.shadowColor='rgba(0,0,0,.8)';x.shadowOffsetY=2;x.fillStyle=f;let cx=px+iw/2-total/2;
      for(const c of chars){x.font=c.font;x.fillText(c.ch,cx,cy);cx+=c.w+sp;}
      x.restore();y+=px0*1.25+q*1.6;
    };
    line(6.6,.06,[['東方故事 ',`700 $ ${cjk}`],['II',`700 $ ${latin}`],[' 天朝帝國',`700 $ ${cjk}`]]);
    line(5.2,.16,[['Celestial Empire',`italic $ ${latin}`]]);
    line(5,.5,[['遊戲說明',`$ ${cjk}`]]);
    if(art.dragon){
      const ah=py-(t+22)-q*2,s=Math.min(iw/art.dragon.width,ah/art.dragon.height),dw=art.dragon.width*s,dh=art.dragon.height*s;
      x.save();x.shadowColor='rgba(255,214,160,.55)';x.shadowOffsetY=2;x.drawImage(art.dragon,px+(iw-dw)/2,t+22+(ah-dh)/2,dw,dh);x.restore();
    }
  }
  // 框裡的素皮：平滑、帶一點點顆粒與四周壓暗
  function drawLeatherPlain(x,w,h){
    const g=x.createRadialGradient(w*.44,h*.38,0,w*.44,h*.38,Math.max(w,h)*.75);
    g.addColorStop(0,'#b87a42');g.addColorStop(.6,'#965a2d');g.addColorStop(1,'#653618');x.fillStyle=g;x.fillRect(0,0,w,h);
    grain(x,w,h,2600,.05,1.6);
    x.save();x.strokeStyle='rgba(30,12,3,.7)';x.lineWidth=8;x.shadowColor='rgba(30,12,3,.8)';x.shadowBlur=18;x.strokeRect(6,6,w-12,h-12);x.restore();
  }
  let seed=1;const rnd=()=>(seed=(seed*16807)%2147483647)/2147483647;
  function grain(x,w,h,count,alpha,len){
    seed=77;
    for(let i=0;i<count;i++){
      x.fillStyle=rnd()<.5?`rgba(60,30,8,${alpha*rnd()})`:`rgba(255,240,205,${alpha*rnd()})`;
      x.fillRect(rnd()*w,rnd()*h,len*(.5+rnd()*2),len*(.4+rnd()*.5));
    }
  }
  // 紙：舊紙色、細細的纖維、四邊略深。中縫的暗處由光影計算，不畫在紙上。
  function drawPaper(x,w,h){
    x.fillStyle='#efe2c4';x.fillRect(0,0,w,h);
    grain(x,w,h,5200,.075,1.5);
    for(const [a,b,c,d] of [[w,0,w-46,0],[0,0,0,34],[0,h,0,h-40]]){
      const g=x.createLinearGradient(a,b,c,d);g.addColorStop(0,'rgba(140,95,45,.26)');g.addColorStop(1,'rgba(140,95,45,0)');x.fillStyle=g;x.fillRect(0,0,w,h);
    }
  }
  function drawTab(x,text,c0,c1){
    const g=x.createLinearGradient(0,0,60,0);g.addColorStop(0,c0);g.addColorStop(.5,c1);g.addColorStop(1,c0);
    const h=text.length*24+20;x.fillStyle=g;box(x,-10,0,70,h,7);x.fill();
    x.fillStyle='#f8e6c4';x.font='17px "Noto Serif TC","PMingLiU",serif';x.textAlign='center';x.textBaseline='middle';
    [...text].forEach((ch,i)=>x.fillText(ch,42,22+i*24));
  }

  const density=()=>Math.min(2,Math.max(1.5,window.devicePixelRatio||1));
  function dress(W,H){                            // 封面照書的大小重畫
    size={W,H};
    if(lost)return;
    upload('cover',sheet(W,H,density(),x=>drawCover(x,W,H)));
    if(!tex.home){
      upload('blank',sheet(540,700,1,x=>drawPaper(x,540,700)));
      upload('home',sheet(60,92,3,x=>drawTab(x,'回首頁','#75200f','#ab3b25')));
      upload('close',sheet(60,68,3,x=>drawTab(x,'關閉','#331a0b','#5f381b')));
      const plain=sheet(64,64,1,x=>{x.fillStyle='#8b4e22';x.fillRect(0,0,64,64);});
      upload('leather',art.leather||plain,true);upload('edge',art.edge||plain,true);
    }
  }
  // 內頁用到才畫；書的大小或字的大小變了（key 不同）就重畫。quick：快速翻過去的頁，畫粗一點就好。
  function setPages(W,H,key){pageW=W-LIP;pageH=H-2*LIP;pageKey=key;}
  function pageTexture(i,quick){
    const name='page'+i,had=pages.get(i);
    if(had&&tex[name]&&had.key===pageKey&&(quick||!had.quick)){pages.delete(i);pages.set(i,had);return tex[name];}
    paperArt??=sheet(540,700,1.5,x=>drawPaper(x,540,700));
    upload(name,sheet(pageW,pageH,quick?1:density(),x=>{x.drawImage(paperArt,0,0,pageW,pageH);drawContent(x,i,pageW,pageH);}));
    pages.delete(i);pages.set(i,{key:pageKey,quick:!!quick});
    for(const old of pages.keys()){if(pages.size<=KEEP)break;gl.deleteTexture(tex['page'+old]);delete tex['page'+old];pages.delete(old);}
    return tex[name];
  }
  const prepare=(i,quick)=>{if(!lost)pageTexture(i,quick);};
  const refresh=i=>{pages.delete(i);onReady();};   // 插圖載好了，那一頁重畫
  init();
  canvas.addEventListener('webglcontextlost',e=>{e.preventDefault();lost=true;});
  canvas.addEventListener('webglcontextrestored',()=>{lost=false;pages.clear();init();if(size.W)dress(size.W,size.H);onReady();});
  Promise.all(['/help_leather.jpg','/help_cover.png','/help_edge.jpg'].map(image)).then(([leather,dragon,edge])=>{
    art={leather,dragon,edge};
    if(tex.home&&!lost){gl.deleteTexture(tex.home);delete tex.home;}
    if(size.W&&!lost)dress(size.W,size.H);
    onReady();
  });
  document.fonts?.ready.then(()=>{if(size.W){dress(size.W,size.H);onReady();}});

  // ---------- 畫一格 ----------
  // pose：{side,o,f,cx,yaw,tilt,left,page,leaves:[{t,from,to,page,fade}]}（leaves：正在翻的紙，由先翻到後翻排）；origin 是書的中心在畫面上的位置。
  // 回傳投影後的外框點、中縫與書籤的位置，讓滑鼠知道點在哪裡。
  function draw(pose,{W,H,k,x,y,tabs}){
    const vw=window.innerWidth,vh=window.innerHeight,dpr=Math.min(2,window.devicePixelRatio||1);
    if(canvas.width!==Math.round(vw*dpr)||canvas.height!==Math.round(vh*dpr)){canvas.width=Math.round(vw*dpr);canvas.height=Math.round(vh*dpr);}
    const S=section({side:pose.side,o:pose.o,f:pose.f,w:W,k}),{T,B}=S;
    const ry=pose.yaw*Math.PI/180,rx=pose.tilt*Math.PI/180,cy=Math.cos(ry),sy=Math.sin(ry),ct=Math.cos(rx),st=Math.sin(rx);
    const turn=([a,b,c])=>{const x1=a*cy+c*sy,z1=-a*sy+c*cy;return [x1,b*ct-z1*st,b*st+z1*ct];};
    const place=(px,py,pz)=>turn([px-pose.cx,py-H/2,pz-T/2]);
    const screen=q=>{const w=1-q[2]/EYE;return [x+q[0]/w,y+q[1]/w];};
    const lit=n=>{const v=turn(n);return .5+.62*Math.max(0,v[0]*SUN[0]+v[1]*SUN[1]+v[2]*SUN[2]);};
    const jobs=[],data=[];
    const job=(name,alpha,fn,opt={})=>{const start=data.length/7;fn((p,u,v,s)=>data.push(...place(...p),u,v,s,alpha));jobs.push({name,start,count:data.length/7-start,...opt});};
    const quad=(put,a,b,c,d)=>{put(...a);put(...b);put(...c);put(...a);put(...c);put(...d);};   // 每個角：[位置,u,v,亮度]
    // 沿剖面的一條線拉出高度，變成一張面
    const sweep=(put,line,y0,y1,uv,shade)=>{for(let i=1;i<line.length;i++){const [a,b]=[line[i-1],line[i]],s=[shade(i-1),shade(i)];
      quad(put,[[a[0],y0,a[1]],...uv(i-1,0),s[0]],[[b[0],y0,b[1]],...uv(i,0),s[1]],[[b[0],y1,b[1]],...uv(i,1),s[1]],[[a[0],y1,a[1]],...uv(i-1,1),s[0]]);}};

    const {left:L,right:R}=S,la=pose.left,top=LIP,bot=H-LIP;
    // 封面紙板：外皮、內裡、四邊；邊上磨一點斜角，光才會停在書緣上
    const board=(b,sign,alpha,outer)=>{
      const at=(s,h)=>[b.h[0]+b.d[0]*s+b.n[0]*h,b.h[1]+b.d[1]*s+b.n[1]*h],e=Math.min(3,B*.35);
      const p3=(s,h,yy)=>{const q=at(s,h);return [q[0],yy,q[1]];},n3=(d,n,v)=>unit([b.d[0]*d+b.n[0]*n,v,b.d[1]*d+b.n[1]*n]);
      const own=outer==='cover';
      const face=(put,s0,s1,y0,y1,h,uv,sh)=>quad(put,[p3(s0,h,y0),...uv(s0,y0),sh],[p3(s1,h,y0),...uv(s1,y0),sh],[p3(s1,h,y1),...uv(s1,y1),sh],[p3(s0,h,y1),...uv(s0,y1),sh]);
      const leather=(s,yy)=>[(own?s:-s)/TILE,yy/TILE];
      job(own?'cover':'leather',alpha,put=>{
        const uv=own?(s,yy)=>[s/W,yy/H]:leather;
        face(put,0,W-e,e,H-e,-B,uv,lit(n3(0,-1,0)));
        const bevel=(p,q,r,t,n)=>{const sh=lit(n);quad(put,...[p,q,r,t].map(([s,h,yy])=>[p3(s,h,yy),...uv(s,yy),sh]));};
        bevel([W-e,-B,e],[W,-B+e,0],[W,-B+e,H],[W-e,-B,H-e],n3(.7,-.7,0));
        bevel([0,-B,e],[0,-B+e,0],[W,-B+e,0],[W-e,-B,e],n3(0,-.7,-.7));
        bevel([0,-B,H-e],[0,-B+e,H],[W,-B+e,H],[W-e,-B,H-e],n3(0,-.7,.7));
      });
      job('leather',alpha,put=>{
        const strip=(a,c,n)=>{const sh=lit(n)*.8;quad(put,[p3(a[0],-B+e,a[1]),a[0]/TILE,a[1]/TILE,sh],[p3(c[0],-B+e,c[1]),c[0]/TILE,c[1]/TILE,sh],[p3(c[0],0,c[1]),c[0]/TILE+.02,c[1]/TILE+.02,sh],[p3(a[0],0,a[1]),a[0]/TILE+.02,a[1]/TILE+.02,sh]);};
        strip([0,H],[W,H],n3(0,0,1));strip([0,0],[W,0],n3(0,0,-1));strip([W,0],[W,H],n3(1,0,0));
        face(put,0,W,0,H,0,leather,.55*lit(n3(0,1,0)));
      });
    };
    // 一疊書頁：下緣、上緣、外側的紙層，還有最上面那一張
    const block=(b,isLeft,alpha,name,shade)=>{
      if(b.t<1)return;
      const layer=h=>(isLeft?h:T-h)/T,sg=isLeft?-1:1;
      const sideFace=(yy,n)=>job('edge',alpha,put=>{const sh=lit([0,n,0])*1.55;for(let i=1;i<=N;i++){
        const a=b.under[i-1],c=b.under[i],d=b.top[i],e=b.top[i-1],u=j=>S.length*j/N/640;
        quad(put,[[a[0],yy,a[1]],u(i-1),layer(0),sh],[[c[0],yy,c[1]],u(i),layer(0),sh],[[d[0],yy,d[1]],u(i),layer(b.t),sh],[[e[0],yy,e[1]],u(i-1),layer(b.t),sh]);}});
      sideFace(bot,1);sideFace(top,-1);
      const a=b.under[N],c=b.top[N],out=[];
      for(let i=0;i<=6;i++){const t=i/6,q=Math.sin(Math.PI*t)*Math.min(5,b.t*.06);out.push([mix(a[0],c[0],t)+b.d[0]*q,mix(a[1],c[1],t)+b.d[1]*q]);}
      job('edge',alpha,put=>sweep(put,out,top,bot,(i,v)=>[v*(bot-top)/640,layer(b.t*i/6)],i=>{
        const p=out[Math.max(0,i-1)],q=out[Math.min(6,i+1)],n=unit([(q[1]-p[1])*sg,0,-(q[0]-p[0])*sg]);if(n[0]*b.d[0]+n[2]*b.d[1]<0){n[0]*=-1;n[2]*=-1;}return Math.min(1.1,lit(n)*1.35);}));
      job(name,alpha,put=>sweep(put,b.top,top,bot,(i,v)=>[i/N,v],i=>shade[i]));
    };
    // 紙面的亮度：天光被另一半的書、中縫與翻起來的那張紙擋掉多少
    const paper=v=>.3+.74*v,limit=(pts,b)=>[...pts.filter((_,i)=>i%4===0),pts[N],[b.h[0]+b.d[0]*W,b.h[1]+b.d[1]*W]];
    const moving=(pose.leaves||[]).map(l=>{
      const arg=f=>({side:'cover',o:1,f,w:W,k}),a=section(arg(l.from)),b=l.to===l.from?a:section(arg(l.to));
      return {...l,a,b,mid:leaf(a,b,l.t)};
    });
    // 先翻的在左、後翻的在右：左疊只會被第一張擋住，右疊只會被最後一張擋住
    const first=moving[0],last=moving[moving.length-1],flat=S.left.top.map(()=>1),over=m=>m?[m.mid.slice(2)]:[];
    const shL=la>.01&&pose.o>.02?shadeLine(L.top,true,[limit(R.top,R),...over(first)]).map(paper):flat;
    const shR=pose.o>.02?shadeLine(R.top,false,[limit(L.top,L),...over(last)]).map(paper):flat;

    // 書下的影子：畫在桌面上，隨攤開、翻身改變寬窄
    const xs0=[L,R].slice(la<.5?1:0).flatMap(b=>[b.h[0],b.h[0]+b.d[0]*W]).concat(S.arc.map(p=>p[0]));
    const x0=Math.min(...xs0)-pose.cx,x1=Math.max(...xs0)-pose.cx,mx=(x0+x1)/2*cy,hw=Math.max(T*.4,(x1-x0)/2*Math.abs(cy)),hh=H/2*.97,soft=70*k+20,pz=-T/2-B-4;
    {
      const start=data.length/7,xs=[-hw-soft,-hw,hw,hw+soft],ys=[-hh-soft,-hh,hh,hh+soft],e=[-2,-1,1,2];   // 中間實，外圍 soft 像素淡出
      for(let i=0;i<3;i++)for(let j=0;j<3;j++)for(const [m,n] of [[0,0],[1,0],[1,1],[0,0],[1,1],[0,1]]){
        const yy=ys[j+n]+26*k;data.push(mx+xs[i+m],yy*ct-pz*st,yy*st+pz*ct,e[i+m],e[j+n],.62,1);}
      jobs.push({name:'shadow',start,count:data.length/7-start,kind:1});
    }
    board(R,1,1,'back');
    block(R,false,1,pose.page>=0?'page'+pose.page:'blank',shR);
    // 書脊：皮、裡面的紙
    const arcLen=[0];S.arc.forEach((p,i)=>{if(i)arcLen.push(arcLen[i-1]+Math.hypot(p[0]-S.arc[i-1][0],p[1]-S.arc[i-1][1]));});
    const spineA=pose.side==='back'?1:Math.max(la,pose.o<.5?1-pose.o*2*(1-la):la);
    job('leather',spineA,put=>sweep(put,S.arc,0,H,(i,v)=>[arcLen[i]/TILE,v*H/TILE],i=>{
      const a=S.arc[Math.max(0,i-1)],b=S.arc[Math.min(20,i+1)],n=unit([-(b[1]-a[1]),0,b[0]-a[0]]);
      const j=Math.min(i,20-i);return lit(n)*mix(.55,1,smooth(j/4))*mix(1,.6,pose.o);}));   // 靠封面的折痕暗一點
    if(pose.o<.97)job('edge',spineA,put=>{for(const [yy,n] of [[bot,1],[top,-1]]){const sh=lit([0,n,0])*1.55;for(let i=1;i<=20;i++){
      const a=S.line[i-1],b=S.line[i],c=S.back[i],d=S.back[i-1],u=(p,q)=>-Math.hypot(p[0]-q[0],p[1]-q[1])/640;
      quad(put,[[a[0],yy,a[1]],0,1-(i-1)/20,sh],[[b[0],yy,b[1]],0,1-i/20,sh],[[c[0],yy,c[1]],u(b,c),1-i/20,sh],[[d[0],yy,d[1]],u(a,d),1-(i-1)/20,sh]);}}});
    if(la>.01){board(L,-1,la,'cover');block(L,true,la,'blank',shL);}
    // 書籤：夾在右疊裡，攤開後才伸出來
    const tabAt=[],peek=smooth((pose.o-.7)/.3);
    if(tabs&&peek>.01){
      const h=R.t*.62,end=[mix(R.under[N][0],R.top[N][0],h/R.t),mix(R.under[N][1],R.top[N][1],h/R.t)];
      let ty=34*k+16;
      for(const [name,th] of [['home',92],['close',68]]){
        const xa=-8-46*(1-peek),xb=xa+58,q=(s,yy)=>[end[0]+R.d[0]*s,yy,end[1]+R.d[1]*s];
        job(name,1,put=>quad(put,[q(xa,ty),0,0,.95],[q(xb,ty),1,0,.95],[q(xb,ty+th),1,1,.95],[q(xa,ty+th),0,1,.95]));
        tabAt.push([[xa+18,ty],[xb,ty],[xb,ty+th],[xa+18,ty+th]].map(([a,b])=>screen(place(...q(a,b)))));
        ty+=th+10;
      }
    }
    // 翻起來的紙：上下角的快慢差一點點，紙才有扭轉的感覺
    moving.forEach((m,at)=>{
      const {t,page,fade=1,a:from,b:to,mid}=m,rows=moving.length>1?4:8,grid=[];
      for(let j=0;j<=rows;j++)grid.push(leaf(from,to,t,.5,.1*(j/rows-.5)));
      const thin=q=>q?q.mid.filter((_,i)=>i>1&&i%4===0):null;
      const near=[thin(moving[at-1])||limit(L.top,L),thin(moving[at+1])||limit(R.top,R)];
      const front=shadeLine(mid,false,near,4),rear=shadeLine(mid,true,near,4);
      const tone=(a,b)=>i=>Math.min(1.04,paper(a[i])+.17*b[i]);      // 紙會透一點光；平躺時和底下的頁一樣亮，頭尾才接得上
      for(const [name,sh,flip] of [['page'+page,tone(front,rear),1],['blank',tone(rear,front),-1]])job(name,fade,put=>{
        for(let j=0;j<rows;j++){const y0=mix(top,bot,j/rows),y1=mix(top,bot,(j+1)/rows);
          for(let i=1;i<=N;i++){const a=grid[j][i-1],b=grid[j][i],c=grid[j+1][i],d=grid[j+1][i-1];
            quad(put,[[a[0],y0,a[1]],(i-1)/N,j/rows,sh(i-1)],[[b[0],y0,b[1]],i/N,j/rows,sh(i)],[[c[0],y1,c[1]],i/N,(j+1)/rows,sh(i)],[[d[0],y1,d[1]],(i-1)/N,(j+1)/rows,sh(i-1)]);}}
      },{cull:flip});
    });
    if(!lost){
      gl.viewport(0,0,canvas.width,canvas.height);gl.depthMask(true);gl.clearColor(0,0,0,0);gl.clear(gl.COLOR_BUFFER_BIT|gl.DEPTH_BUFFER_BIT);
      gl.uniform2f(loc.view,vw,vh);gl.uniform2f(loc.mid,x,y);
      gl.bufferData(gl.ARRAY_BUFFER,new Float32Array(data),gl.DYNAMIC_DRAW);
      for(const j of jobs){
        const shadow=j.kind===1;
        gl[shadow?'disable':'enable'](gl.DEPTH_TEST);gl.uniform1i(loc.kind,shadow?1:0);
        if(j.cull){gl.enable(gl.CULL_FACE);gl.cullFace(j.cull>0?gl.FRONT:gl.BACK);gl.enable(gl.POLYGON_OFFSET_FILL);gl.polygonOffset(-1,-2);}
        else{gl.disable(gl.CULL_FACE);gl.disable(gl.POLYGON_OFFSET_FILL);}
        if(!shadow)gl.bindTexture(gl.TEXTURE_2D,j.name.startsWith('page')?pageTexture(+j.name.slice(4),moving.length>1):tex[j.name]||tex.blank);
        gl.drawArrays(gl.TRIANGLES,j.start,j.count);
      }
    }
    const pts=[],corner=(p)=>{for(const yy of [0,H])pts.push(screen(place(p[0],yy,p[1])));};
    for(const b of la<.5?[R]:[L,R])for(const h of [-B,b.t])for(const s of [0,W])corner([b.h[0]+b.d[0]*s+b.n[0]*h,b.h[1]+b.d[1]*s+b.n[1]*h]);
    if(pose.o<.5)S.arc.forEach(corner);
    // 畫面上的一點落在右頁的哪裡：回傳橫、直兩個 0～1 的比例，不在頁上就是 null
    const pick=(px,py)=>{
      const rows=8,at=(i,j)=>screen(place(R.top[i][0],mix(top,bot,j/rows),R.top[i][1]));
      for(let i=1;i<=N;i++)for(let j=0;j<rows;j++){
        const a=at(i-1,j),b=at(i,j),c=at(i,j+1),d=at(i-1,j+1);
        for(const [p,q,r,uv] of [[a,b,c,(m,n)=>[m+n,n]],[a,d,c,(m,n)=>[n,m+n]]]){   // 每格切成兩個三角形來算
          const e=(q[0]-p[0])*(r[1]-p[1])-(r[0]-p[0])*(q[1]-p[1]);
          if(Math.abs(e)<1e-6)continue;
          const m=((px-p[0])*(r[1]-p[1])-(r[0]-p[0])*(py-p[1]))/e,n=((q[0]-p[0])*(py-p[1])-(px-p[0])*(q[1]-p[1]))/e;
          if(m>=-1e-6&&n>=-1e-6&&m+n<=1+1e-6){const [u,v]=uv(m,n);return [(i-1+u)/N,(j+v)/rows];}
        }
      }
      return null;
    };
    return {pick,points:pts,gutter:[0,H].map(yy=>screen(place(R.top[0][0],yy,R.top[0][1]))),tabs:tabAt};
  }
  return {draw,dress,setPages,prepare,refresh};
}
