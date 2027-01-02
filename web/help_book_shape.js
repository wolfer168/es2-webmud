// 說明書的立體形狀（純計算，不碰畫面；設計文件：docs/WEB_HELP_BOOK.md）。
// 書是一個沿高度拉長的剖面：x 往右、z 往讀者，原點在中縫。闔起、打開、翻到一半都用同一套公式算，
// 所以書脊、紙頁、書皮永遠接在一起，動作中間不會跳。
export const PAGES=120,BOARD=10,BULGE=30;      // 書頁總厚、封面紙板厚、書脊圓弧凸出
export const LIP=5,GAP=22,RISE=110;            // 書皮比書頁多出的邊、攤開時中縫到書脊鉸鏈的距離、書頁從中縫隆起的寬度
const GUTTER=.64;
export const N=44;                             // 一張紙切成幾段
const {cos,sin,PI,hypot,atan2,min,max,exp}=Math;
export const clamp=(v,lo,hi)=>min(max(v,lo),max(lo,hi));
export const mix=(a,b,t)=>a+(b-a)*t;
export const smooth=t=>{t=clamp(t,0,1);return t*t*t*(t*(t*6-15)+10);};
const at=(p,d,s,n,h)=>[p[0]+d[0]*s+n[0]*h,p[1]+d[1]*s+n[1]*h];
const bezier=(a,b,c,d,t)=>{const u=1-t;return [0,1].map(i=>u*u*u*a[i]+3*u*u*t*b[i]+3*u*t*t*c[i]+t*t*t*d[i]);};

// 折線依長度等分成 n 段；尾端不夠長就沿最後的方向延伸。
function resample(pts,length,n){
  const out=[pts[0]];let k=1,done=0;
  for(let i=1;i<=n;i++){
    const want=length*i/n;
    for(;;){
      const a=pts[k-1],b=pts[k],len=hypot(b[0]-a[0],b[1]-a[1]);
      if(done+len>=want||k===pts.length-1){const t=len?(want-done)/len:0;out.push([mix(a[0],b[0],t),mix(a[1],b[1],t)]);break;}
      done+=len;k++;
    }
  }
  return out;
}

// side：闔起來時哪一面朝上（cover 封面、back 書背）；o：攤開的程度 0～1；f：左邊那疊佔全部書頁的比例；w：書皮寬；k：厚度縮放。
export function section({side,o,f,w,k=1}){
  const T=PAGES*k,B=BOARD*k,m=side==='back'?-1:1,g=GAP*k,length=w-LIP;
  // 先當作「右半放在桌上、左半蓋上來」來算，書背朝上時整個左右鏡射。
  const rest={h:[g*o,0],d:[1,0],n:[0,1],t:T*(m>0?1-f:f)};
  const phi=PI*(.5+.5*o),chord=mix(T,2*g,o),c=[cos(phi),sin(phi)],inward=[c[1],-c[0]];
  const beta=PI*o,move={h:at(rest.h,c,chord,c,0),d:[cos(beta),sin(beta)],n:[sin(beta),-cos(beta)],t:T-rest.t};
  // 中縫的高度跟著右疊走：字都在右頁，中縫夠高，靠中縫的字才不會被書頁的彎弧擠扁
  const depth=GUTTER*(m>0?rest.t:move.t)*o;
  const gutter=at(rest.h,c,chord*mix(rest.t/T,.5,o),inward,depth);
  const flip=p=>[p[0]*m,p[1]];
  const half=b=>{
    const r=min(RISE*k,length*.6),end=at(b.h,b.d,r,b.n,b.t);
    const c1=at(gutter,inward,mix(r*.35,max(0,b.t-depth)*.8,o),b.d,r*mix(0,.18,o)),c2=at(end,b.d,-r*.6,b.n,0),pts=[];
    for(let i=0;i<=28;i++)pts.push(bezier(gutter,c1,c2,end,i/28));
    pts.push(at(end,b.d,length,b.n,0));
    const top=resample(pts,length,N),reach=length-g*o*.9;
    const under=top.map((_,i)=>at(b.h,b.d,reach*i/N,b.n,0));
    return {h:flip(b.h),d:flip(b.d),n:flip(b.n),t:b.t,top:top.map(flip),under:under.map(flip)};
  };
  const R0=half(rest),M0=half(move);
  // 書脊：從一塊封面的外皮繞到另一塊，兩端順著封面的方向接上去；cap 是書脊裡面那段紙。
  const e0=at(rest.h,rest.n,-B,rest.d,0),e1=at(move.h,move.n,-B,move.d,0);
  const span=hypot(e1[0]-e0[0],e1[1]-e0[1]),pull=mix(BULGE*k*4/3,span*.33,o);
  const arc=[],back=[],line=[];
  for(let i=0;i<=20;i++){
    const t=i/20;
    arc.push(flip(bezier(e0,at(e0,rest.d,-pull,rest.n,0),at(e1,move.d,-pull,move.n,0),e1,t)));
    const p=at(rest.h,c,chord*t,c,0);
    line.push(flip(p));back.push(flip(at(p,inward,-(BULGE*k*.86)*(1-o)*4*t*(1-t)*(1.25-t*(1-t)),c,0)));
  }
  const cover=m>0;
  return {T,B,w,length,left:cover?M0:R0,right:cover?R0:M0,
    arc:cover?arc:arc.reverse(),line:cover?line:line.reverse(),back:cover?back:back.reverse()};   // 一律從書背那邊排到封面那邊
}

const angles=(pts,left)=>{
  const out=[];
  for(let i=1;i<pts.length;i++){let a=atan2(pts[i][1]-pts[i-1][1],pts[i][0]-pts[i-1][0]);if(left&&a<0)a+=2*PI;out.push(a);}
  return out;
};
// 翻到一半的那張紙：每一段的角度從「貼著右疊」漸變成「貼著左疊」，外緣先走、靠中縫的跟在後面。
// 起點與終點剛好就是兩疊的表面，紙的長度始終不變，所以頭尾都不會跳。
export function leaf(from,to,t,lag=.5,twist=0){
  const a=angles(from.right.top,false),b=angles(to.left.top,true),n=a.length,step=from.length/n;
  const g0=from.right.top[0],g1=to.left.top[0],pts=[[mix(g0[0],g1[0],t),mix(g0[1],g1[1],t)]];
  for(let i=0;i<n;i++){
    const s=(i+.5)/n,e=smooth(t*(1+lag)-lag*(1-s)+twist*sin(PI*t)*s),d=mix(a[i],b[i],e),p=pts[i];
    pts.push([p[0]+cos(d)*step,p[1]+sin(d)*step]);
  }
  return pts;
}

// 紙面某一點看得到多少天光（0 全暗、1 全亮）。擋住天光的東西是一條連續的線，擋掉的就是一段角度，
// 直接扣掉那一段即可；書頁的影子、中縫的暗處都由這裡算出來，不另外畫陰影。
const LIGHT=PI*.62,GLOW=.55;
function band(a,b,n){                          // 角度 a～b 之間的天光照在法線 n 的面上
  a=max(a,n-PI/2);b=min(b,n+PI/2);
  if(b<=a)return 0;
  return sin(b-n)-sin(a-n)+GLOW/2*(cos(n-LIGHT)*(b-a)+(sin(2*b-n-LIGHT)-sin(2*a-n-LIGHT))/2);
}
const FULL=band(0,PI,PI/2);
export function skylight(p,normal,lines){
  let free=[[0,PI]];
  for(const line of lines){
    // 沿著線一路累加角度（從上面跨過去和從底下繞過去是兩回事），得到這條線遮住的範圍
    let lo=0,hi=0,last=null;
    for(const q of line){
      const dx=q[0]-p[0],dz=q[1]-p[1];
      if(dx*dx+dz*dz<9)continue;
      let a=atan2(dz,dx);
      if(last===null)lo=hi=a;
      else{a+=2*PI*Math.round((last-a)/(2*PI));lo=min(lo,a);hi=max(hi,a);}
      last=a;
    }
    if(last===null)continue;
    for(const turn of [-2*PI,0,2*PI]){
      const from=lo+turn,to=hi+turn;
      free=free.flatMap(([a,b])=>to<=a||from>=b?[[a,b]]:[[a,min(b,from)],[max(a,to),b]].filter(([x,y])=>y>x));
    }
  }
  let sum=0;
  for(const [a,b] of free)for(const turn of [-2*PI,0,2*PI])sum+=band(a,b,normal+turn);
  return clamp(sum/FULL,0,1.15);
}
// 一條紙面上每一點的亮度；flip 是反面。others 是別的會擋光的線。
export function shadeLine(pts,flip,others,lift=0){   // lift：貼著別的紙時稍微抬高再算，才分得出誰在上面
  return pts.map((p,i)=>{
    const a=pts[max(0,i-1)],b=pts[min(pts.length-1,i+1)],n=atan2(b[1]-a[1],b[0]-a[0])+(flip?-PI/2:PI/2);
    return skylight([p[0],p[1]+lift],n,[pts.slice(0,max(0,i-1)),pts.slice(i+2),...others]);
  });
}
