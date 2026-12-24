"""全區域相對位置圖（web/world_area_map.json、web/area_overview.js）。設計見 docs/AREA_OVERVIEW_MAP.md。"""
import json, shutil, subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DATA = json.loads((ROOT / 'web/world_area_map.json').read_text(encoding='utf-8'))
STATIC = json.loads((ROOT / 'web/world_static_map.json').read_text(encoding='utf-8'))


def test_every_area_is_on_overview():
    covered = {a for n in DATA['areas'] for a in n.get('areas', [])}
    areas = {n.get('area', '') for n in STATIC['nodes']} - {''}
    missing = sorted(areas - covered)
    assert not missing, '全區域地圖沒有涵蓋：%s（請加進 web/world_area_map.json）' % '、'.join(missing)


def test_links_point_to_known_boxes():
    names = {n['name'] for n in DATA['areas']} | {j['name'] for j in DATA.get('junctions', [])}
    assert len(names) == len(DATA['areas']) + len(DATA.get('junctions', []))
    for e in DATA['edges'] + DATA.get('dashed', []):
        assert e[0] in names and e[1] in names, e
        if len(e) > 2 and e[2] is not None:
            assert e[2] in ('hv', 'vh', 'hvh'), e
    for n in DATA['areas']:
        assert n['kind'] in ('town', 'sect', 'vill', 'wild'), n
        assert n.get('areas') or n.get('open'), n


def test_boxes_do_not_overlap():
    pos = [(n['name'], n['x'], n['y']) for n in DATA['areas']]
    for i, (a, ax, ay) in enumerate(pos):
        for b, bx, by in pos[i + 1:]:
            assert abs(ax - bx) >= 0.75 or abs(ay - by) >= 0.75, (a, b)


def test_renders_with_node():
    node = shutil.which('node')
    if not node:
        return
    js = ("require('./web/area_overview.js');const d=require('./web/world_area_map.json');"
          "const s=ES2AreaOverview.svg(d,{current:ES2AreaOverview.nodeOfArea(d,'迷霧森林')});"
          "if(!s.includes('aov-cur')||!s.includes('你在這裡'))process.exit(1);"
          "console.log((s.match(/class=\"aov-area/g)||[]).length)")
    out = subprocess.run([node, '-e', js], cwd=ROOT, capture_output=True, text=True, check=True).stdout
    assert int(out) == len(DATA['areas'])


def test_wired_into_codex_and_game():
    tpl = (ROOT / 'tools/codex_player_template.html').read_text(encoding='utf-8')
    assert '/*__AREA_OVERVIEW_JS__*/' in tpl and 'renderOverview' in tpl
    assert "world_area_map.json" in (ROOT / 'tools/build_player_codex.py').read_text(encoding='utf-8')
    app = (ROOT / 'web/app.js').read_text(encoding='utf-8')
    assert "import './area_overview.js';" in app and '/world_area_map.json' in app
    html = (ROOT / 'web/index.html').read_text(encoding='utf-8')
    assert 'data-map-mode="world"' in html and 'id="worldMap"' in html
