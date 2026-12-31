// 一頁多開的外框（使用者指示，2026-12-31）：每個分頁是一個 iframe，各載一份完整的遊戲畫面（/index.html?pane=N）。
// 分頁列畫在每份遊戲畫面裡（見 pane_tabs.js），這裡只記錄有哪些分頁、哪個在前面，並通知每份畫面重畫。
//   - 一開始只有一頁「新頁面」；所有分頁都登入後才出現「+」，按了再開一頁。
//   - 同一戶最多幾隻同時在線由遊戲決定（目前 3 隻），超過時遊戲會在登入時擋下，這裡不另外限制。
//   - 沒在前面的分頁照常連線、跑觸發與計時器（計時器用背景執行緒，不會因為不在前面而變慢）。

const TITLE='東方故事二 · 天朝帝國';
const panes=[];
let active=null,seq=0;

const find=id=>panes.find(p=>p.id===id);
function api(p){try{return p?.frame.contentWindow?.ES2Pane||null;}catch(_){return null;}}
function model(){
  return {panes:panes.map(p=>({id:p.id,name:p.name,unread:p.unread,connected:p.connected})),
    active:active?.id??null,canAdd:panes.every(p=>p.name)};
}
function broadcast(){
  document.title=active?.name?`${active.name} · ${TITLE}`:TITLE;
  const m=model();
  for(const p of panes)api(p)?.render(m);
}
function add(){
  const p={id:++seq,name:'',unread:false,connected:false,ready:false};
  p.frame=document.createElement('iframe');
  p.frame.className='pane';
  p.frame.title='遊戲畫面';
  p.frame.src=`/index.html?pane=${p.id}`;
  document.body.append(p.frame);
  panes.push(p);
  activate(p.id);
}
function activate(id){
  const p=find(id);if(!p)return;
  const prev=active;
  let draft='';
  if(prev&&prev!==p&&api(p)?.acceptsDraft?.()!==false)draft=api(prev)?.takeDraft()||'';
  active=p;p.unread=false;
  for(const x of panes)x.frame.classList.toggle('active',x===p);
  const a=api(p);
  if(a){if(draft)a.setDraft(draft);a.focus();}
  else p.pendingDraft=draft;
  broadcast();
}
function close(id){
  const p=find(id);if(!p)return;
  if(p.connected&&p.name&&!confirm(`要關閉 ${p.name} 的分頁嗎？這隻角色會中斷連線。`))return;
  const i=panes.indexOf(p);
  panes.splice(i,1);
  p.frame.remove();
  if(!panes.length){active=null;add();return;}
  if(active===p){active=null;activate(panes[Math.max(0,i-1)].id);}
  else broadcast();
}

window.ES2Multi={
  register(id){
    const p=find(id);if(!p)return;
    p.ready=true;
    const a=api(p);
    if(p===active){if(p.pendingDraft)a?.setDraft(p.pendingDraft);a?.focus();}
    p.pendingDraft='';
    broadcast();
  },
  add,activate,close,
  hotkey(n){const p=panes[n-1];if(p)activate(p.id);},
  // 「:指令」：每個分頁各自送出（沒登入的分頁自己會略過），回傳送出的分頁數。
  broadcast(line){let n=0;for(const p of panes)if(api(p)?.runShared(line))n++;return n;},
  setName(id,name){const p=find(id);if(!p||p.name===name)return;p.name=name;broadcast();},
  setConnected(id,on){const p=find(id);if(!p||p.connected===on)return;p.connected=on;broadcast();},
  noteOutput(id){const p=find(id);if(!p||p===active||p.unread)return;p.unread=true;broadcast();},
};

// 外框自己收到 Alt+1～9（焦點不在遊戲畫面裡時）也能切換。
window.addEventListener('keydown',e=>{
  if(!e.altKey||e.ctrlKey||e.metaKey||e.shiftKey)return;
  const m=/^Digit([1-9])$/.exec(e.code);if(!m)return;
  e.preventDefault();window.ES2Multi.hotkey(Number(m[1]));
});
// 有角色連線中時，重整或關閉網頁前先確認（文字由瀏覽器決定）。
window.addEventListener('beforeunload',e=>{if(panes.some(p=>p.connected)){e.preventDefault();e.returnValue='';}});

add();
