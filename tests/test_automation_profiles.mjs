// 每隻角色各自的觸發與計時器設定檔（web/automation.js 的 useProfile）。
import assert from 'node:assert/strict';
const mem=()=>({store:{},getItem(k){return this.store[k]??null;},setItem(k,v){this.store[k]=String(v);},removeItem(k){delete this.store[k];}});
globalThis.localStorage=mem();globalThis.sessionStorage=mem();
const {Automation}=await import('../web/automation.js');
const make=()=>new Automation({sendCommand:()=>{},notify:()=>{}});

// 舊版共用設定：未登入時就是這一份。
localStorage.setItem('es2-automation-v1',JSON.stringify({triggers:[{pattern:'舊的',command:'look'}],timers:[]}));
const a=make();
assert.equal(a.profile,'');
assert.equal(a.state.triggers.length,1);

// 第一次登入：把舊設定複製給這隻角色，之後各存各的。
assert.equal(a.useProfile('Fangyan'),true);
assert.equal(a.profile,'fangyan');
assert.equal(a.state.triggers[0].pattern,'舊的');
a.state.triggers.push({...a.state.triggers[0],id:'x2',pattern:'只有fangyan'});a.save();
assert.ok(localStorage.getItem('es2-automation-v1:fangyan').includes('只有fangyan'));
assert.ok(!localStorage.getItem('es2-automation-v1').includes('只有fangyan'));

// 換另一隻角色：拿到舊設定的複本，看不到 fangyan 的。
a.useProfile('lin');
assert.ok(!JSON.stringify(a.state).includes('只有fangyan'));
a.state.triggers=[];a.save();

// 換回來：fangyan 的設定還在；lin 已經有自己的設定，不會再被舊設定覆蓋。
a.useProfile('fangyan');
assert.ok(JSON.stringify(a.state).includes('只有fangyan'));
a.useProfile('lin');
assert.equal(a.state.triggers.length,0);

// 同一個分頁重整：沿用剛才的角色設定。
const b=make();
assert.equal(b.profile,'lin');
assert.equal(b.useProfile('lin'),false);

// 共用設定：勾了共用的項目每隻角色都有，改了也一起改；角色自己的互不相干。
{
  const c=make();c.useProfile('ann');
  c.upsertTrigger({pattern:'共用的',command:'hp',shared:true});
  c.upsertTrigger({pattern:'ann 自己的',command:'look'});
  c.run('#alias kk {kill %1}',null,{user:true});c.setShared('alias','kk',true);
  c.run('#alias mine {look}',null,{user:true});
  c.useProfile('bob');
  const pats=c.state.triggers.map(t=>t.pattern);
  assert.ok(pats.includes('共用的'));assert.ok(!pats.includes('ann 自己的'));
  assert.equal(c.state.aliases.kk,'kill %1');assert.ok(!('mine' in c.state.aliases));
  // bob 改共用的觸發，ann 也看得到。
  const t=c.state.triggers.find(x=>x.pattern==='共用的');c.upsertTrigger({...t,command:'score'});
  c.useProfile('ann');
  assert.equal(c.state.triggers.find(x=>x.pattern==='共用的').command,'score');
  assert.ok(c.state.triggers.some(x=>x.pattern==='ann 自己的'));
  // 改回角色自己的：別的角色就沒有了。
  c.setShared('trigger',c.state.triggers.find(x=>x.pattern==='共用的').id,false);
  c.useProfile('bob');
  assert.ok(!c.state.triggers.some(x=>x.pattern==='共用的'));
  // 讀入舊檔（沒有共用標記）：只取代角色自己的，共用的縮寫保留。
  c.importJSON(JSON.stringify({triggers:[{pattern:'檔案的',command:'x'}],timers:[],aliases:{zz:'y'}}));
  assert.equal(c.state.aliases.kk,'kill %1');assert.equal(c.state.aliases.zz,'y');
  assert.deepEqual(c.state.sharedAliases,['kk']);
}

console.log('automation profile tests passed');
