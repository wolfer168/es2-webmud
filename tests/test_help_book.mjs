// 網頁說明書翻頁的書頁形狀（web/help_book.js）。設計文件：docs/WEB_HELP_BOOK.md
import assert from 'node:assert/strict';
import {curl} from '../web/help_book.js';

const flat=(t,fwd,deg)=>assert.ok(curl(t,500,fwd).every(p=>Math.abs(p.deg-deg)<1e-6&&Math.abs(p.z)<1e-6),`${t} ${fwd}`);
flat(0,true,0);flat(1,true,180);       // 往後翻：從右邊平躺到左邊平躺
flat(0,false,180);flat(1,false,0);     // 往前翻：反過來
for(const fwd of [true,false])for(let t=.05;t<1;t+=.05){
  const c=curl(t,500,fwd);
  assert.ok(c.every(p=>p.z>=0),'書頁不會穿到書底下');
}
const mid=curl(.5,500,true);
assert.ok(mid.at(-1).deg-mid[0].deg>40,'翻到一半時書頁是彎的，外緣在前');
assert.ok(curl(.5,500,true,{strips:1,lead:0}).length===1);
console.log('help book ok');
