// 說明書的內頁（設計文件：docs/WEB_HELP_BOOK.md）：文字、位置、頁碼、連結都照排版 PDF，
// 由 tools/build_help_book.py 轉成 help_book/pages.json。這裡只負責放在書頁的哪裡、畫出來、看點到哪個連結。
// 單位是 PDF 的點；zoom 是一點等於幾個像素。斷行與分頁是固定的，書變寬變高只會多出留白。
const DIR='/help_book/',FAMILY={zh:'HelpBookZh',mono:'HelpBookMono',line:'HelpBookLine',serif:'HelpBookSerif'};
export const PDF_W=420,PDF_H=544.08;
const LEFT=31.5,RIGHT=14.25,TEXT_W=PDF_W-LEFT-RIGHT;      // 全書文字最左、最右離紙邊多遠
const FOOT=14,TRIM_W=12,TRIM_H=20;                        // 頁碼離紙底多遠；書拉窄、拉矮時最多能少掉的白邊
export const MIN_W=PDF_W-TRIM_W,MIN_H=PDF_H-TRIM_H;       // 一頁最小的寬高：再小文字就會被切掉

// 文字在 w×h 的紙上往右、往下移多少，頁碼放在哪裡
export function layout(w,h,zoom){
  const pw=w/zoom,ph=h/zoom,free=pw-TEXT_W;
  const left=free<LEFT+RIGHT?free*LEFT/(LEFT+RIGHT):LEFT+(free-LEFT-RIGHT)/2;
  return {dx:left-LEFT,dy:Math.min(0,(ph-PDF_H)/2),foot:ph-FOOT,mid:left+TEXT_W/2,zoom};
}
export function linkAt(page,lay,x,y){                     // x、y 是紙上的像素；回傳連到第幾頁，沒有就是 -1
  const px=x/lay.zoom-lay.dx,py=y/lay.zoom-lay.dy;
  const hit=page.l?.find(([l,t,w,h])=>px>=l-2&&px<=l+w+2&&py>=t&&py<=t+h);
  return hit?hit[4]:-1;
}

let loading=null;
export function loadPages(){                              // 只載一次；失敗可以再試
  loading??=(async()=>{
    const r=await fetch(DIR+'pages.json');
    if(!r.ok)throw Error(String(r.status));
    const data=await r.json();
    await Promise.all(Object.entries(FAMILY).map(async([k,name])=>document.fonts.add(await new FontFace(name,`url(${DIR}${k}.woff2)`).load())));
    return data;
  })().catch(e=>{loading=null;throw e;});
  return loading;
}

const images=new Map();
export function drawPage(x,data,index,lay,onImage){
  const page=data.pages[index],color=i=>data.colors[i];
  x.save();x.scale(lay.zoom,lay.zoom);x.save();x.translate(lay.dx,lay.dy);
  x.textAlign='left';x.textBaseline='alphabetic';x.fontKerning='none';
  for(const [name,l,t,w,h] of page.i||[]){
    let pic=images.get(name);
    if(!pic){pic=new Image();pic.src=`${DIR}${name}.webp`;images.set(name,pic);}
    if(pic.complete&&pic.naturalWidth)x.drawImage(pic,l,t,w,h);
    else pic.addEventListener('load',()=>onImage(index),{once:true});
  }
  for(const [c,l,t,w,h] of page.b||[]){x.fillStyle=color(c);x.fillRect(l,t,w,h);}
  x.fillStyle='#b39a74';
  for(const [a,b,y] of page.d||[])for(let i=a;i<b;i+=1.5)x.fillRect(i,y,.75,.75);
  let font='';
  for(const [f,size,c,l,y,text] of page.r){
    const now=`${size}px ${FAMILY[f]}`;
    if(now!==font)x.font=font=now;
    x.fillStyle=color(c);x.fillText(text,l,y);
  }
  x.restore();
  x.font=`9px ${FAMILY.zh}`;x.fillStyle='#7a5a38';x.textAlign='center';x.fillText(String(index+data.first),lay.mid,lay.foot);
  x.restore();
}
