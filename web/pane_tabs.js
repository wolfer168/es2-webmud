// 一頁多開的角色分頁（使用者指示，2026-12-31）。
//
// 電腦版打開網頁時，外框 multi.html 管理好幾個分頁，每個分頁是一份完整的遊戲畫面（/index.html?pane=N），
// 連線、畫面、地圖、觸發與計時器各自獨立。這個檔案負責遊戲畫面這一側：
//   - 在上方（原本顯示「江湖紀錄／所在位置」的地方）畫出角色分頁、「+」與關閉的「×」；
//   - 登入成功時把角色 ID 告訴外框，分頁改名；分頁前的燈號是連線狀態（綠燈連線中、灰燈斷線），
//     沒在看的分頁有新訊息時名字變金色（使用者指示，2027-01-02）；
//   - Alt+1～9 切換分頁；切換時把打到一半的指令帶到另一個分頁（指令行看起來是共用的）。
//   - 指令前面加「:」（例如 :look）：所有已登入的分頁同時送出。
// 手機或網址加 ?single=1 時是單頁：只顯示目前角色的分頁，沒有「+」。

const params=new URLSearchParams(location.search);
export const paneId=Number(params.get('pane'))||0;
let host=null;
try{if(paneId&&window.parent!==window&&window.parent.ES2Multi)host=window.parent.ES2Multi;}catch(_){host=null;}
export const inMulti=!!host;

const esc=s=>String(s??'').replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));

export function setupPaneTabs({container,input,canCarryDraft,clearDraft,runShared}){
  let myName='',myConnected=false,lastOutputNote=0;
  let model=null;

  function render(m){
    if(m)model=m;
    if(!container)return;
    if(!host){
      container.innerHTML=`<div class="pane-tab active${myConnected?' online':''}" title="${myName?esc(myName):'尚未登入'}（${myConnected?'連線中':'未連線'}）"><i class="pane-dot" aria-hidden="true"></i><span>${myName?esc(myName):'新頁面'}</span></div>`;
      return;
    }
    if(!model)return;
    const tabs=model.panes.map((p,i)=>{
      const on=p.id===model.active;
      const label=p.name||'新頁面';
      const tip=`${p.name?p.name:'尚未登入'}（${p.connected?'連線中':'未連線'}，Alt+${i+1}）${p.unread?'：有新訊息':''}`;
      return `<div class="pane-tab${on?' active':''}${p.unread?' unread':''}${p.name?'':' new'}${p.connected?' online':' offline'}" role="tab" tabindex="0" aria-selected="${on}" data-pane="${p.id}" title="${esc(tip)}">`+
        `<i class="pane-dot" aria-hidden="true"></i><span>${esc(label)}</span><b class="pane-close" data-pane-close="${p.id}" title="關閉這個分頁" aria-label="關閉">×</b></div>`;
    }).join('');
    const plus=model.canAdd?'<button type="button" class="pane-add" data-pane-add title="開新頁面，再登入一隻角色">+</button>':'';
    container.innerHTML=tabs+plus;
  }

  container?.addEventListener('click',e=>{
    if(!host)return;
    const t=e.target instanceof Element?e.target:null;if(!t)return;
    const x=t.closest('[data-pane-close]');if(x){e.stopPropagation();host.close(Number(x.dataset.paneClose));return;}
    if(t.closest('[data-pane-add]')){host.add();return;}
    const tab=t.closest('[data-pane]');if(tab)host.activate(Number(tab.dataset.pane));
  });
  container?.addEventListener('keydown',e=>{
    if(!host||(e.key!=='Enter'&&e.key!==' '))return;
    const tab=e.target instanceof Element?e.target.closest('[data-pane]'):null;
    if(tab){e.preventDefault();host.activate(Number(tab.dataset.pane));}
  });
  // Alt+1～9：切到第幾個分頁。
  window.addEventListener('keydown',e=>{
    if(!host||!e.altKey||e.ctrlKey||e.metaKey||e.shiftKey||e.isComposing)return;
    const n=/^Digit([1-9])$/.exec(e.code)?.[1]||(/^[1-9]$/.test(e.key)?e.key:'');
    if(!n)return;
    e.preventDefault();host.hotkey(Number(n));
  },true);

  // 外框呼叫的介面。
  window.ES2Pane={
    render,
    // 切走時把打到一半的指令交出去（密碼、剛送出還反白留著的指令不帶）。
    takeDraft(){
      if(!input||!canCarryDraft())return '';
      const v=input.value;if(v)clearDraft();
      return v;
    },
    acceptsDraft(){return !!input&&input.type!=='password';},
    setDraft(v){if(input&&input.type!=='password'){input.value=v;}},
    focus(){input?.focus({preventScroll:true});},
    // 「:指令」：外框叫每個分頁各自送出；回傳這個分頁有沒有送。
    runShared(line){try{return !!runShared?.(line);}catch(_){return false;}},
  };
  host?.register(paneId);
  render();

  return {
    // 登入成功（收到角色狀態）時呼叫。
    setName(name){
      myName=String(name||'');
      if(host)host.setName(paneId,myName);else render();
    },
    setConnected(on){myConnected=!!on;if(host)host.setConnected(paneId,myConnected);else render();},
    // 「:指令」：所有已登入的分頁一起送出（單頁時只有自己）。回傳送出的分頁數。
    broadcast(line){
      if(host)return host.broadcast(line);
      return window.ES2Pane.runShared(line)?1:0;
    },
    // 畫面印出新訊息：沒在看的分頁亮紅點（每秒最多通知一次）。
    noteOutput(){
      if(!host)return;
      const now=Date.now();if(now-lastOutputNote<1000)return;
      lastOutputNote=now;host.noteOutput(paneId);
    },
  };
}
