// 網頁說明書的立體形狀（web/help_book_shape.js）。設計文件：docs/WEB_HELP_BOOK.md
import assert from 'node:assert/strict';
import {readFileSync,existsSync} from 'node:fs';
import {section,leaf,skylight,LIP} from '../web/help_book_shape.js';
import {layout,linkAt,PDF_W,PDF_H,MIN_W,MIN_H} from '../web/help_book_page.js';

const W=540,near=(a,b,tol,msg)=>assert.ok(Math.hypot(a[0]-b[0],a[1]-b[1])<=tol,`${msg}: ${a} ${b}`);
const dist=(a,b)=>Math.hypot(a[0]-b[0],a[1]-b[1]);
const long=l=>l.slice(1).reduce((s,p,i)=>s+dist(p,l[i]),0);
const skin=(s,b)=>[b.h[0]-b.n[0]*s.B,b.h[1]-b.n[1]*s.B];     // 封面外皮靠書脊的那一點

for(const side of ['cover','back'])for(const f of [.35,.5,.65]){
  let last=null;
  for(let i=0;i<=100;i++){
    const s=section({side,o:i/100,f,w:W});
    near(s.arc[0],skin(s,s.right),1e-6,'書脊接著書背');near(s.arc.at(-1),skin(s,s.left),1e-6,'書脊接著封面');
    near(s.left.top[0],s.right.top[0],1e-6,'兩疊書頁在中縫相接');
    for(const b of [s.left,s.right])assert.ok(Math.abs(long(b.top)-(W-LIP))<1,'書頁長度不變');
    if(last)s.arc.forEach((p,j)=>assert.ok(dist(p,last.arc[j])<8,'開合時書脊不能跳'));
    last=s;
  }
  // 攤開後，從封面算和從書背算是同一本書
  const a=section({side:'cover',o:1,f,w:W}),b=section({side:'back',o:1,f,w:W});
  for(const k of ['left','right'])a[k].top.forEach((p,j)=>near(p,b[k].top[j],1e-6,'攤開的樣子一致'));
}
// 封面朝上的書轉半圈，就是書背朝上的書（整本翻面停下來時不跳）
const up=section({side:'cover',o:0,f:.35,w:W}),down=section({side:'back',o:0,f:.35,w:W});
up.arc.forEach((p,i)=>near([-p[0],up.T-p[1]],down.arc[i],1e-6,'整本翻面'));

const from=section({side:'cover',o:1,f:.35,w:W}),to=section({side:'cover',o:1,f:.5,w:W});
leaf(from,to,0).forEach((p,i)=>near(p,from.right.top[i],.5,'翻頁從右疊的表面開始'));
leaf(from,to,1).forEach((p,i)=>near(p,to.left.top[i],.5,'翻頁落在左疊的表面'));
for(let i=1;i<=50;i++){
  const a=leaf(from,to,(i-1)/50),b=leaf(from,to,i/50);
  b.forEach((p,j)=>assert.ok(dist(p,a[j])<75&&p[1]>-1,'書頁連續移動，不會穿到書底下'));
}
assert.ok(Math.abs(skylight([0,0],Math.PI/2,[])-1)<1e-9,'沒有東西擋著就是全亮');
assert.ok(skylight([0,0],Math.PI/2,[[[200,0],[100,150],[-100,150]]])<.6,'上面有紙蓋著會變暗');
assert.ok(Math.abs(skylight([0,0],Math.PI/2,[[[200,-5],[0,-9],[-200,-5]]])-1)<1e-9,'墊在下面的紙不擋光');

// 內頁：連結都通到有的頁；拉到最窄、最矮時，每一頁的字仍都在紙上
const DIR=new URL('../web/help_book/',import.meta.url),book=JSON.parse(readFileSync(new URL('pages.json',DIR)));
assert.ok(book.pages.length>100&&book.w===PDF_W&&Math.abs(book.h-PDF_H)<.01,'頁面大小和 PDF 一樣');
const wide=s=>[...s].reduce((n,c)=>n+(c.codePointAt(0)>0x2e7f?1:.5),0);
for(const zoom of [.7,1,1.5])for(const [w,h] of [[PDF_W,PDF_H],[MIN_W,PDF_H],[PDF_W,MIN_H],[PDF_W*1.6,PDF_H*1.3]]){
  const lay=layout(w*zoom,h*zoom,zoom);
  assert.ok(lay.foot<h&&lay.mid>0&&lay.mid<w);
  book.pages.forEach((p,i)=>{for(const [f,size,,x,y,text] of p.r){
    const where=`第 ${i+book.first} 頁「${text}」`;
    assert.ok(x+lay.dx>15&&(f!=='mono'||x+lay.dx+wide(text)*size<w-3),where+'超出左右');
    assert.ok(y+lay.dy-size*.9>3&&y+lay.dy<lay.foot-9,where+'超出上下或壓到頁碼');
  }});
}
const flat=layout(PDF_W,PDF_H,1);
assert.ok(Math.abs(flat.dx)<1e-9&&flat.dy===0,'原本大小時位置和 PDF 一樣');
book.pages.forEach((p,i)=>{
  assert.ok(p.t,`第 ${i+book.first} 頁沒有頁名`);
  for(const [x,y,w,h,to] of p.l||[])assert.ok(book.pages[to]&&linkAt(p,flat,x+w/2,y+h/2)>=0,`第 ${i+book.first} 頁的連結`);
  for(const [name] of p.i||[])assert.ok(existsSync(new URL(name+'.webp',DIR)),name);
});
for(const f of ['zh','mono','line','serif'])assert.ok(existsSync(new URL(f+'.woff2',DIR)),f);
console.log('help book ok');
