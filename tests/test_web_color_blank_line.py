# 網頁版：上一則訊息結尾換行後才收色碼（只剩色碼的一行）時，下一則訊息刻意留的空行不能被併掉
# （擂台開局廣播前後空行在網頁版消失，使用者回報，2026-12-20）。
import json, shutil, subprocess
from pathlib import Path
import pytest

APP = Path(__file__).resolve().parents[1] / 'web/app.js'

JS = r"""
const fs=require('fs');const src=fs.readFileSync(process.argv[1],'utf8');
const grab=(name)=>{const i=src.indexOf('function '+name);let d=0,j=src.indexOf('{',i);
  for(let k=j;k<src.length;k++){if(src[k]=='{')d++;else if(src[k]=='}'){d--;if(!d)return src.slice(i,k+1);}}};
const terminalSafe=s=>s;
eval(grab('cleanText')+';let promptPending=false;'+grab('isPromptOnly')+';'+grab('compactGameOutput')+';globalThis.c=compactGameOutput;');
const E='\x1b[36m',N='\x1b[0m',Y='\x1b[33m';
console.log(JSON.stringify([
  c(E+'甲。\n'+N+'\n\n'+Y+'乙。'+N+'\n\n丙。\n'),
  c('a\n'+N+'b\n'),
]));
"""


@pytest.mark.skipif(not shutil.which('node'), reason='needs node')
def test_blank_line_after_color_only_line_is_kept():
    out = json.loads(subprocess.check_output(['node', '-e', JS, str(APP)], text=True))
    lines = [l for l in out[0].replace('\x1b[0m', '').replace('\x1b[36m', '').replace('\x1b[33m', '').split('\n')]
    assert lines[:5] == ['甲。', '', '乙。', '', '丙。']
    # 只有色碼的一行後面直接接文字時，照舊併到下一行，不多出空行
    assert out[1] == 'a\n\x1b[0mb\n'
