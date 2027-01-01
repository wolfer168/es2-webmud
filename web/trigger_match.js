// 觸發句型的比對，以及「測試」不符合時找出對不上的地方。句型寫法見 automation.js 開頭。

function escapeRe(c){return c.replace(/[.*+?^${}()|[\]\\\/]/g,'\\$&');}
const CLASSES={d:'\\d+',n:'[+-]?\\d+',w:'[\\p{L}\\p{N}_]+',a:'[\\p{L}\\p{N}_]+',s:'\\s+',x:'\\S+'};

// 把 zMUD 句型拆成一段一段：src 是玩家寫的字，re 是對應的正規表示式。
// kind：start ^、end $、star *、group 括號、run %d 這類、alt {甲|乙}、one 單一個字（char 是照字面比對的字）
function tokenize(pattern){
  const p=String(pattern),out=[];
  const add=(kind,src,re,more)=>out.push({kind,src,re,...more});
  for(let i=0;i<p.length;i++){
    const c=p[i];
    if(c==='~'&&i+1<p.length){const ch=String.fromCodePoint(p.codePointAt(i+1));add('one','~'+ch,escapeRe(ch),{char:ch});i+=ch.length;continue;}
    if(c==='^'&&i===0){add('start',c,'^');continue;}
    if(c==='$'&&i===p.length-1){add('end',c,'$');continue;}
    if(c==='*'){add('star',c,'.*');continue;}
    if(c==='?'){add('one',c,'.');continue;}
    if(c==='('||c===')'){add('group',c,c);continue;}
    if(c==='{'){
      const end=p.indexOf('}',i);
      if(end>i){const alts=p.slice(i+1,end).split('|');add('alt',p.slice(i,end+1),'(?:'+alts.map(escapeRe).join('|')+')',{max:Math.max(...alts.map(x=>Array.from(x).length))});i=end;continue;}
    }
    if(c==='['){
      const end=p.indexOf(']',i);
      if(end>i){add('one',p.slice(i,end+1),'['+p.slice(i+1,end).replace(/[\\\]]/g,'\\$&')+']');i=end;continue;}
    }
    if(c==='%'&&i+1<p.length&&CLASSES[p[i+1]]){add('run',p.slice(i,i+2),CLASSES[p[i+1]]);i++;continue;}
    const ch=String.fromCodePoint(p.codePointAt(i));
    add('one',ch,escapeRe(ch),{char:ch});i+=ch.length-1;
  }
  return out;
}
const flagsFor=caseSensitive=>'u'+(caseSensitive?'':'i');

export function compilePattern(pattern,{regex=false,caseSensitive=false}={}){
  return new RegExp(regex?pattern:tokenize(pattern).map(t=>t.re).join(''),flagsFor(caseSensitive));
}

// 遊戲的「> 」提示字元常和下一則訊息黏在同一行，比對前先拿掉，^ 行首才會準。
export function plainLine(line){return String(line).replace(/^(?:[>＞]\s*)+/,'').replace(/\s+$/,'');}

// 句型不符合時，回傳 {pattern,sample,notes}：前兩個是 [{text,ok}]（ok 為 false 就標紅，空字串表示那裡少了字），notes 是說明。
export function diagnoseMismatch(pattern,sample,{regex=false,caseSensitive=false}={}){
  return regex?diagnoseRegex(String(pattern),String(sample),flagsFor(caseSensitive))
    :diagnoseTokens(tokenize(pattern),Array.from(String(sample)),flagsFor(caseSensitive));
}

const show=s=>/^\s+$/.test(s)?'空白':`「${s}」`;
function pushPart(list,text,ok){
  const last=list[list.length-1];
  if(last&&last.ok===ok&&(ok||(text&&last.text)))last.text+=text;
  else if(text||!ok)list.push({text,ok});
}

// 找出改動最少的對法（和比對兩篇文章差在哪裡一樣），沒對上的字就是要標出來的地方。
// 開頭、結尾多出來的字（例如頻道名稱）代價很低，免得為了少標幾個字，把句型硬對到不相干的地方。
// 只差全形半形或大小寫的字（NEAR）優先對在一起。
const EDGE=.3,EXTRA=3,SUB=2.9,MISS=3,NEAR=1;
const sameButForm=(a,b)=>!!a&&a.normalize('NFKC').toLowerCase()===b.normalize('NFKC').toLowerCase();
function diagnoseTokens(all,chars,flags){
  const anchoredStart=all[0]?.kind==='start',anchoredEnd=all[all.length-1]?.kind==='end';
  const n=chars.length,T=all.length,W=n+1;
  const cost=new Float64Array((T+1)*W).fill(Infinity),from=new Array((T+1)*W);
  const noText=t=>['start','end','group'].includes(t.kind);
  const head=all.findIndex(t=>!noText(t)),tail=T-[...all].reverse().findIndex(t=>!noText(t)); // 佔字的部分從哪到哪
  const relax=(at,i,j,add,op)=>{const k=i*W+j;if(cost[at]+add<cost[k]-1e-9){cost[k]=cost[at]+add;from[k]={at,op};}};
  for(let j=0;j<=(anchoredStart?0:n);j++)cost[j]=0;
  for(let i=0;i<=T;i++){
    const t=all[i];
    const re=t&&['one','run','alt'].includes(t.kind)?new RegExp(`^(?:${t.re})$`,flags):null;
    const afterStar=all.slice(0,i).reverse().find(x=>x.kind!=='group')?.kind==='star';
    for(let j=0;j<=n;j++){
      const at=i*W+j;if(cost[at]===Infinity)continue;
      if(j<n)relax(at,i,j+1,i<=head||i>=tail?EDGE:EXTRA,'extra');
      if(!t)continue;
      if(!re){ // ^ $ ( ) 不佔字；* 可以吃掉任意文字
        relax(at,i+1,j,0,'ok');
        if(t.kind==='star'&&j<n)relax(at,i,j+1,0,'star');
        continue;
      }
      const max=t.kind==='one'?1:t.kind==='alt'?t.max:n;
      for(let e=j+(t.kind==='alt'?0:1);e<=Math.min(n,j+max);e++){
        const ok=re.test(chars.slice(j,e).join(''));
        if(ok)relax(at,i+1,e,0,'ok');
        else if(t.kind==='run'&&e>j+1)break; // 第一個字可能是 %n 的正負號，多看一個字再停
      }
      if(j<n)relax(at,i+1,j+1,sameButForm(t.char,chars[j])?NEAR:afterStar?3.1:SUB,'sub'); // * 後面對不上時，說成「少了某字」比較好懂
      if(t.kind==='alt'&&j+t.max<=n)relax(at,i+1,j+t.max,SUB,'sub'); // {張三|李四} 對到「王五」，兩個字一起標
      relax(at,i+1,j,MISS,'miss');
    }
  }
  let end=T*W+n;
  if(!anchoredEnd)for(let j=0;j<=n;j++)if(cost[T*W+j]<cost[end]-1e-9)end=T*W+j;
  const steps=[];
  let at=end;
  while(from[at]){const f=from[at];steps.push({op:f.op,i:Math.floor(f.at/W),j0:f.at%W,j1:at%W});at=f.at;}
  steps.reverse();

  const pat=[],sam=[],issues=[];
  const startJ=at%W;
  pushPart(sam,chars.slice(0,startJ).join(''),true);
  let cur=null;
  for(const s of steps){
    const text=chars.slice(s.j0,s.j1).join(''),src=s.op==='extra'||s.op==='star'?'':all[s.i].src;
    const bad=s.op==='sub'||s.op==='miss'||s.op==='extra';
    if(!bad){
      if(src)pushPart(pat,src,true);
      if(text)pushPart(sam,text,true);
      if(all[s.i].kind!=='group')cur=null;
      continue;
    }
    if(!cur){cur={want:'',literal:'',got:'',j:s.j0,end:0};issues.push(cur);}
    if(src){pushPart(pat,src,false);cur.want+=src;cur.literal+=all[s.i].char??src;}
    if(text){pushPart(sam,text,false);cur.got+=text;}
    cur.end=s.j1;
  }
  pushPart(sam,chars.slice(end%W).join(''),true);
  // 整段少了字、測試文字沒有東西可標時，放一個空框指出位置。
  const marked=markGaps(sam,issues,chars);
  const notes=issues.slice(0,6).map(x=>describe(x,{anchoredStart,anchoredEnd,n}));
  if(issues.length>6)notes.push(`另外還有 ${issues.length-6} 處對不上。`);
  return {pattern:pat,sample:marked,notes};
}

function markGaps(parts,issues,chars){
  const gaps=new Set(issues.filter(x=>!x.got).map(x=>x.j));
  if(!gaps.size)return parts;
  const out=[];let pos=0;
  for(const p of parts){
    let buf='';
    for(const c of Array.from(p.text)){
      if(gaps.has(pos)){if(buf)out.push({text:buf,ok:p.ok});buf='';out.push({text:'',ok:false});}
      buf+=c;pos++;
    }
    if(buf)out.push({text:buf,ok:p.ok});
  }
  if(gaps.has(chars.length))out.push({text:'',ok:false});
  return out;
}

function describe({want,literal,got,j,end},{anchoredStart,anchoredEnd,n}){
  if(!got)return `測試文字少了${show(want)}。`;
  if(!want){
    if(j===0&&anchoredStart)return `測試文字開頭多了${show(got)}；句型用 ^ 指定要從行首開始。`;
    if(end===n&&anchoredEnd)return `測試文字結尾多了${show(got)}；句型用 $ 指定要到行尾結束。`;
    return `測試文字多了${show(got)}。`;
  }
  const base=`句型是${show(want)}，測試文字是${show(got)}`;
  if(literal.normalize('NFKC')===got.normalize('NFKC'))return base+'：全形、半形不同。';
  if(literal.toLowerCase()===got.toLowerCase())return base+'：大小寫不同。';
  return base+'。';
}

// 正規表示式：找出「前面這一段還對得上」的最長開頭，標出第一個卡住的位置。
function diagnoseRegex(source,sample,flags){
  let best=null;
  for(const [start,stop] of branches(source)){
    const src=source.slice(start,stop),chars=Array.from(src);
    let found={start,stop,cut:start,end:0};
    for(let k=chars.length;k>0;k--){
      const head=chars.slice(0,k).join('');
      const re=compilePrefix(head,flags);if(!re)continue;
      const m=re.exec(sample);
      if(m){found={start,stop,cut:start+head.length,end:m.index+m[0].length};break;}
    }
    if(!best||found.end>best.end||(found.end===best.end&&found.cut-found.start>best.cut-best.start))best=found;
  }
  const {start,stop,cut,end}=best;
  const pat=[],sam=[];
  pushPart(pat,source.slice(0,cut),true);pushPart(pat,source.slice(cut,stop),false);pushPart(pat,source.slice(stop),true);
  pushPart(sam,sample.slice(0,end),true);pushPart(sam,sample.slice(end),false); // 已經到行尾就放空框
  const rest=source.slice(cut,stop),notes=[];
  notes.push(cut===start?'從句型一開始就對不上。':`句型對到${show(source.slice(start,cut))}為止都符合，接下來的${show(rest)}對不上。`);
  return {pattern:pat,sample:sam,notes};
}
// 最外層的 | 分成幾個選擇，各自檢查；括號與 [ ] 裡的 | 不算。
function branches(source){
  const out=[];let depth=0,set=false,start=0;
  for(let i=0;i<source.length;i++){
    const c=source[i];
    if(c==='\\'){i++;continue;}
    if(set){if(c===']')set=false;continue;}
    if(c==='[')set=true;
    else if(c==='(')depth++;
    else if(c===')')depth--;
    else if(c==='|'&&!depth){out.push([start,i]);start=i+1;}
  }
  out.push([start,source.length]);return out;
}
function compilePrefix(head,flags){
  let depth=0,set=false,last='';
  for(let i=0;i<head.length;i++){
    const c=head[i];last=c;
    if(c==='\\'){i++;last='\\';continue;}
    if(set){if(c===']')set=false;continue;}
    if(c==='[')set=true;else if(c==='(')depth++;else if(c===')')depth--;
  }
  // 停在 ( 或 | 後面等於「什麼都沒有」，一定會對上，不能算。
  if(set||depth<0||last==='('||last==='|'||/\(\?(?:[:=!]|<[=!]|<[^>]*>)$/.test(head))return null;
  try{return new RegExp(`(?:${head}${')'.repeat(depth)})`,flags);}catch(_){return null;}
}
