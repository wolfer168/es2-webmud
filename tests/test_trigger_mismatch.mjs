// 觸發「測試」不符合時，標出對不上的地方（使用者要求，2027-01-01）
import assert from 'node:assert/strict';
import {compilePattern,plainLine,diagnoseMismatch} from '../web/trigger_match.js';
const mark=parts=>parts.map(p=>p.ok?p.text:`<${p.text}>`).join('');
function check(pattern,sample,wantPattern,wantSample,note,opt={}){
  assert.equal(compilePattern(pattern,opt).test(sample),false,pattern);
  const d=diagnoseMismatch(pattern,sample,opt);
  assert.equal(mark(d.pattern),wantPattern);assert.equal(mark(d.sample),wantSample);
  assert.match(d.notes.join('\n'),note);
}
check('^(%w)告訴你：(*)$','小明告訴你:你好','^(%w)告訴你<：>(*)$','小明告訴你<:>你好',/全形、半形不同/);
check('^(%w)告訴你：','小明告訴：你好','^(%w)告訴<你>：','小明告訴<>：你好',/少了「你」/);
check('^你深深吸了一口氣','【閒聊】你深深吸了一口氣。','^你深深吸了一口氣','<【閒聊】>你深深吸了一口氣。',/開頭多了「【閒聊】」.*\^/);
check('^你醒了$','你醒了過來。','^你醒了$','你醒了<過來。>',/結尾多了「過來。」.*\$/);
check('^(%w)告訴你：(*)。$','【閒聊】小明告訴:你好','^(%w)告訴<你：>(*)<。>$','<【閒聊】>小明告訴<:>你好<>',/開頭多了「【閒聊】」[\s\S]*少了「。」/);
check('你* 說','你大聲說','你*< >說','你大聲<>說',/少了空白/);
check('得到%d兩','得到三兩','得到<%d>兩','得到<三>兩',/句型是「%d」，測試文字是「三」/);
check('{張三|李四}來了','王五來了','<{張三|李四}>來了','<王五>來了',/句型是/);
check('Hello','say hello','<H>ello','say <h>ello',/大小寫不同/,{caseSensitive:true});
check('甲乙丙丁戊','甲X丙Y戊','甲<乙>丙<丁>戊','甲<X>丙<Y>戊',/「乙」[\s\S]*「丁」/); // 好幾處都標
check('^你(\\d+)兩$','你12斤','^你(\\d+)<兩$>','你12<斤>',/對不上/,{regex:true});
check('^你.*說','你大聲喊','^你.*<說>','你大聲喊<>',/對不上/,{regex:true});
check('^(甲|乙)來','丙來','^<(甲|乙)來>','<丙來>',/對不上/,{regex:true});
check('^張三|^李四走了','李四來了','^張三|^李四<走了>','李四<來了>',/對不上/,{regex:true});
assert.equal(plainLine('> > 你好  '),'你好');
// 負號、代理對、字面跳脫
assert.ok(compilePattern('^%n點$').test('-5點'));
assert.ok(compilePattern('~*𠮷').test('*𠮷'));
// 隨機比較：拆段的標註永遠拼得回原文，符合時沒有紅字，不符合時一定有紅字
const pick=a=>a[Math.floor(Math.random()*a.length)];
for(let i=0;i<1500;i++){
  const p=(Math.random()<.3?'^':'')+Array.from({length:1+i%5},()=>pick(['甲','乙','*','?','%d','%n','%w','%s','{甲|乙丙}','[甲1]','~*'])).join('')+(Math.random()<.3?'$':'');
  const s=Array.from({length:i%7},()=>pick(['甲','乙','丙','1','+',' ','*'])).join('');
  const d=diagnoseMismatch(p,s);
  assert.equal(d.pattern.map(x=>x.text).join(''),p);assert.equal(d.sample.map(x=>x.text).join(''),s);
  assert.equal(d.notes.length===0,compilePattern(p).test(s),`${p} / ${s}`);
}
// 很長的一行也要馬上有結果
const t0=Date.now();diagnoseMismatch('^(*)甲(%w)乙(*)$','丙'.repeat(600));assert.ok(Date.now()-t0<2000);
console.log('ok');
