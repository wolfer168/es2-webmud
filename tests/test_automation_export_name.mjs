// 匯出設定檔取檔名：用過的檔名要先問，不悄悄存成「檔名 (1)」（web/automation.js 的 askExportName）。
import assert from 'node:assert/strict';
const mem=()=>({store:{},getItem(k){return this.store[k]??null;},setItem(k,v){this.store[k]=String(v);},removeItem(k){delete this.store[k];}});
globalThis.localStorage=mem();globalThis.sessionStorage=mem();
const {askExportName,loadExportNames,rememberExportName}=await import('../web/automation.js');
const now=new Date(2027,0,1,12,5,9);
// answers：每次詢問的回答；undefined＝直接按「確定」（用預設值）。
const run=(answers,used,secure=false)=>{
  const asked=[];
  const name=askExportName('suck',{used,secure,now,ask:(msg,def)=>{asked.push(msg);const a=answers.shift();return a===undefined?def:a;}});
  return {name,asked};
};

// 沒用過：只問一次。
let r=run([],[]);
assert.equal(r.name,'suck.json');assert.equal(r.asked.length,1);
// 用過：再問一次，預設是帶日期時間的檔名；大小寫不同也算同一個檔。
r=run(['Suck'],['suck.json']);
assert.equal(r.name,'Suck-20270101-120509.json');assert.equal(r.asked.length,2);
assert.ok(r.asked[1].includes('https'));
assert.ok(!run([],['suck.json'],true).asked[1].includes('http'));
// 堅持同一個檔名：照玩家的；換成另一個用過的檔名：再問。
assert.equal(run(['suck','suck'],['suck.json']).name,'suck.json');
assert.equal(run(['suck','lin'],['suck.json','lin.json']).asked.length,3);
// 任何一次按取消都不匯出；檔名不能用的符號會拿掉。
assert.equal(run([null],[]).name,null);
assert.equal(run(['suck',null],['suck.json']).name,null);
assert.equal(run(['a/b?.json'],[]).name,'ab.json');
// 記住檔名：不重複。
rememberExportName('Suck.json');rememberExportName('suck.json');
assert.deepEqual(loadExportNames(),['suck.json']);
console.log('ok');
