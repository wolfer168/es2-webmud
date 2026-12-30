"""網頁地圖的隱藏通道（使用者指示，2026-12-30）：要解謎或特殊動作才過得去的通道畫成虛線。

標示由 tools/mark_hidden_map_exits.py 產生，新做的區域有指令移動或暗門時，記得重跑。"""
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MAP = json.loads((ROOT / 'web/world_static_map.json').read_text(encoding='utf-8'))


def hidden(frm, to):
    return any(e.get('hidden') for e in MAP['edges'] if e['from'] == frm and e['to'] == to)


def normal(frm, direction, to):
    return any(e for e in MAP['edges'] if e['from'] == frm and e['direction'] == direction and e['to'] == to and not e.get('hidden'))


def test_marks_are_up_to_date():
    r = subprocess.run([sys.executable, str(ROOT / 'tools/mark_hidden_map_exits.py'), '--check'], capture_output=True, text=True)
    assert r.returncode == 0, r.stdout + r.stderr


def test_known_hidden_passages():
    assert hidden('/d/snow/epath', '/d/snow/kitchen')                    # climb 圍牆
    assert hidden('/d/blackwind/banyan2', '/d/blackwind/side_yard')      # 紅石獅子打開的暗門
    assert hidden('/d/chin/f16', '/d/chin/f14')                          # query() 藏起來的出口
    assert hidden('/d/tianshan/fog', '/d/tianshan/spring')               # search 山路
    assert normal('/d/snow/inn_hall', 'east', '/d/snow/square_w')       # 一般出口不標
    assert not any(e['from'] == '/custom/home/room/home_hall' and e.get('hidden') for e in MAP['edges'])


def test_web_map_draws_hidden_passages_dashed():
    app = (ROOT / 'web/app.js').read_text(encoding='utf-8')
    css = (ROOT / 'web/styles.css').read_text(encoding='utf-8')
    assert "vec[e.direction]||slope||hidden" in app and "' hidden'" in app
    assert "!e.hidden&&" in app            # 隱藏通道不先移動標記
    assert '.map-edge.hidden{' in css and 'stroke-dasharray' in css.split('.map-edge.hidden{')[1].split('}')[0]
    assert '隱藏通道' in (ROOT / 'web/index.html').read_text(encoding='utf-8')


def test_player_codex_draws_hidden_passages_dashed():
    tpl = (ROOT / 'tools/codex_player_template.html').read_text(encoding='utf-8')
    assert "r.hidden" in tpl and 'class="cmd"' in tpl and '虛線：隱藏通道' in tpl
    assert "'hidden': [ids[t]" in (ROOT / 'tools/build_player_codex.py').read_text(encoding='utf-8')
