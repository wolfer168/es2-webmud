#!/usr/bin/env python3
"""網頁地圖的隱藏通道（使用者指示，2026-12-30）：要解謎或特殊動作才過得去的通道，地圖畫成虛線。

做兩件事，都寫回 web/world_static_map.json：
1. 房間用 add_action 把玩家送到別的房間（climb 圍牆、push 石碑、enter 破洞…），
   地圖還沒收錄這條路線的，補上一條出口（方向用指令名稱）。
2. 每條出口判斷是不是隱藏通道，標上 "hidden": true：
   房間 create() 的 set("exits", ...) 裡沒寫這個出口，就是隱藏通道
   （由指令移動、解謎後才 set("exits/…") 打開、或別的房間的機關打開的暗門）。
   出口寫在 exits 裡、卻被程式藏起來的（例如覆寫 query() 的青邪宮 F16），列在 HIDDEN_BY_CODE。
3. 指令移動的隱藏通道，另標 "cmd"：玩家實際要下的完整指令（例如 climb 樑柱、push 青龍油燈），
   網頁地圖下方的出入提示顯示它（使用者指示，2026-12-31：只寫 climb 不寫爬什麼的提示是錯的）。
   沒有固定指令、要解謎才會被送過去的（例如交信物給 NPC），不標 cmd，提示只寫「解謎」。

網頁地圖（web/app.js）與玩家圖鑑（tools/build_player_codex.py）都讀這個標示：
兩間房之間任一個方向是隱藏通道，那條連線就畫成虛線。

用法：
    python3 tools/mark_hidden_map_exits.py           # 更新 web/world_static_map.json
    python3 tools/mark_hidden_map_exits.py --check   # 只檢查，有出入就回傳 1（測試用）
"""
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_codex as bc  # noqa: E402

ROOT = bc.ROOT
MUD = bc.MUD
STATIC_MAP = ROOT / 'web' / 'world_static_map.json'

# 出口寫在 exits 裡，但程式把它藏起來，解謎後才看得到、走得過。
HIDDEN_BY_CODE = {
    ('/d/chin/f16', 'north'),   # 青邪宮 F16：query() 藏起往北的出口，滾過筆筒（chin/pen_rolled）才出現
}

# 不是通道的指令移動（不補進地圖）。
NOT_PASSAGE = {
    '/custom/home/room/home_hall',   # 家園：返回客棧是傳送，不是路
}


def static_exits(rid):
    p = MUD / (rid[1:] + '.c')
    if not p.exists():
        return None, ''
    code = p.read_text(encoding='utf-8', errors='ignore')
    ex = {}
    for m in re.finditer(r'"([^"]+)"\s*:\s*((?:__DIR__\s*)?"[^"]*")', bc.set_value(code, 'exits') or ''):
        t = bc.resolve(m.group(2), rid)
        if t:
            ex[m.group(1)] = re.sub(r'(\.c)?(#\d+)?$', '', t)
    return ex, code


def build(data):
    ids = {n['id'] for n in data['nodes']}
    edges = [dict(e) for e in data['edges']]
    have = {(e['from'], e['to']) for e in edges}
    cmds = {}
    for rid in sorted(ids):
        if rid in NOT_PASSAGE:
            continue
        ex, code = static_exits(rid)
        if ex is None:
            continue
        for m in bc.special_moves(code, rid):
            to = re.sub(r'(\.c)?(#\d+)?$', '', m['to'])
            cmds.setdefault((rid, to), []).append(m['cmd'])
            if to in ids and to != rid and (rid, to) not in have:
                edges.append({'from': rid, 'to': to, 'direction': m['cmd'].split()[0], 'resolved': True})
                have.add((rid, to))
    cache = {}
    for e in edges:
        if e['from'] not in cache:
            cache[e['from']] = static_exits(e['from'])[0] or {}
        hidden = cache[e['from']].get(e['direction']) != e['to'] or (e['from'], e['direction']) in HIDDEN_BY_CODE
        e.pop('hidden', None)
        e.pop('cmd', None)
        if hidden:
            e['hidden'] = True
            found = cmds.get((e['from'], e['to']), [])
            # 同一條路有好幾個動詞時（search、msearch），用跟出口方向同名的那個。
            cmd = next((c for c in found if c.split()[0] == e['direction']), found[0] if found else '')
            if cmd:
                e['cmd'] = cmd
    out = dict(data)
    out['edges'] = edges
    return out


def main(check):
    text = STATIC_MAP.read_text(encoding='utf-8')
    data = json.loads(text)
    new = json.dumps(build(data), ensure_ascii=False, indent=2) + '\n'
    if check:
        if new != text:
            print('web/world_static_map.json 的隱藏通道標示需要更新：python3 tools/mark_hidden_map_exits.py')
            return 1
        return 0
    STATIC_MAP.write_text(new, encoding='utf-8')
    d = json.loads(new)
    print(f"{sum(1 for e in d['edges'] if e.get('hidden'))} 條隱藏通道，共 {len(d['edges'])} 條出口")
    return 0


if __name__ == '__main__':
    sys.exit(main('--check' in sys.argv[1:]))
