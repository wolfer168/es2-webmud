// 網頁「說明」書本的內容（GET /api/help）：讀遊戲現有的說明檔與玩家指令自己的說明，不另存一份。
// 只收玩家查得到的：docs/help/*.txt（不含巫師專用的 docs/help/wiz/）與 include/command.h 的 PLR_PATH 指令。
import fs from 'node:fs/promises';
import path from 'node:path';

const CACHE_MS=60000;
const SKIP_TOPICS=new Set(['wizard_help']);   // 巫師工具說明，玩家用不到
const SKIP_COMMANDS=new Set(['webhud']);   // 網頁介面自己用的，不是給玩家打的

async function files(dir,ext){
  try{return (await fs.readdir(dir,{withFileTypes:true})).filter(e=>e.isFile()&&e.name.endsWith(ext)).map(e=>e.name).sort();}
  catch(e){if(e.code==='ENOENT')return [];throw e;}
}

// 指令檔 help() 裡 write(@HELP … HELP) 的文字；用程式組出來的說明沒有固定文字，略過。
export function commandHelpText(source){
  const at=source.search(/\bint\s+help\s*\(/);
  if(at<0)return '';
  const m=/write\s*\(\s*@(\w+)[^\n]*\n([\s\S]*?)\n[ \t]*\1\b/.exec(source.slice(at).replace(/\r/g,''));
  return m?m[2]:'';
}

export async function loadHelpBook(mudlib){
  const helpDir=path.join(mudlib,'docs','help');
  const topics=[],commands=[],seen=new Set();
  for(const name of await files(helpDir,'.txt')){
    const id=name.slice(0,-4);
    if(SKIP_TOPICS.has(id))continue;
    topics.push({id,text:(await fs.readFile(path.join(helpDir,name),'utf8')).replace(/\r/g,'')});
  }
  const raceDir=path.join(mudlib,'daemon','race');
  let races=[];
  try{races=(await fs.readdir(raceDir,{withFileTypes:true})).filter(e=>e.isDirectory()).map(e=>path.join(raceDir,e.name)).sort();}catch(e){if(e.code!=='ENOENT')throw e;}
  for(const dir of [path.join(mudlib,'cmds','std'),path.join(mudlib,'cmds','usr'),...races]){
    for(const name of await files(dir,'.c')){
      const id=name.slice(0,-2);
      if(seen.has(id)||SKIP_COMMANDS.has(id))continue;
      const text=commandHelpText(await fs.readFile(path.join(dir,name),'utf8'));
      if(!text.trim())continue;
      seen.add(id);commands.push({id,text});
    }
  }
  commands.sort((a,b)=>a.id<b.id?-1:1);
  return {topics,commands};
}

export function createHelpBook(mudlib){
  let cached=null,at=0;
  return async()=>{
    if(!cached||Date.now()-at>CACHE_MS){
      cached=JSON.stringify(await loadHelpBook(mudlib));at=Date.now();
    }
    return cached;
  };
}
