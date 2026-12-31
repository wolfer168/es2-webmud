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
            assert e[2] in ('hv', 'vh', 'hvh') or (isinstance(e[2], list) and e[2]), e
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


# 渡船、快車、人力車的虛線不可穿過或貼著別的方格（留 12 像素），也不可和道路疊在一起。
DASHED_CHECK = r"""require('./web/area_overview.js');const d=require('./web/world_area_map.json');
const {boxes,edges}=ES2AreaOverview.paths(d);const GAP=12,bad=[];
const segs=e=>e.pts.slice(1).map((p,i)=>[e.pts[i],p]);
for(const e of edges.filter(x=>x.dashed)){
 for(const [n,pt] of [[e.a,e.pts[0]],[e.b,e.pts[e.pts.length-1]]]){const b=boxes[n];
  const along=(pt[1]===b.t||pt[1]===b.b)?Math.min(pt[0]-b.l,b.r-pt[0]):Math.min(pt[1]-b.t,b.b-pt[1]);
  if(along<GAP+6) bad.push(`${e.a}-${e.b} 貼著 ${n} 的邊角`);}
 for(const [p,q] of segs(e)){
  const x1=Math.min(p[0],q[0]),x2=Math.max(p[0],q[0]),y1=Math.min(p[1],q[1]),y2=Math.max(p[1],q[1]);
  for(const [n,b] of Object.entries(boxes)){ if(n===e.a||n===e.b)continue;
   if(x2>b.l-GAP&&x1<b.r+GAP&&y2>b.t-GAP&&y1<b.b+GAP) bad.push(`${e.a}-${e.b} 太靠近 ${n}`);}
  for(const o of edges){ if(o===e)continue; for(const [r,s] of segs(o)){
   const hz=p[1]===q[1]&&r[1]===s[1]&&Math.abs(p[1]-r[1])<GAP, vt=p[0]===q[0]&&r[0]===s[0]&&Math.abs(p[0]-r[0])<GAP;
   const ov=(a1,a2,b1,b2)=>Math.min(Math.max(a1,a2),Math.max(b1,b2))-Math.max(Math.min(a1,a2),Math.min(b1,b2))>1;
   if(hz&&ov(p[0],q[0],r[0],s[0])||vt&&ov(p[1],q[1],r[1],s[1])) bad.push(`${e.a}-${e.b} 和 ${o.a}-${o.b} 重疊`);}}
 }}
console.log(bad.length?[...new Set(bad)].join('\n'):'OK');
"""


def test_dashed_lines_stay_clear():
    node = shutil.which('node')
    if not node:
        return
    out = subprocess.run([node, '-e', DASHED_CHECK], cwd=ROOT, capture_output=True, text=True, check=True).stdout.strip()
    assert out == 'OK', '虛線路線太靠近方格或與道路重疊（請在 dashed 改轉彎方式或指定經過點）：\n' + out


def test_wired_into_codex_and_game():
    tpl = (ROOT / 'tools/codex_player_template.html').read_text(encoding='utf-8')
    assert '/*__AREA_OVERVIEW_JS__*/' in tpl and 'renderOverview' in tpl
    assert "world_area_map.json" in (ROOT / 'tools/build_player_codex.py').read_text(encoding='utf-8')
    app = (ROOT / 'web/app.js').read_text(encoding='utf-8')
    assert "import './area_overview.js';" in app and '/world_area_map.json' in app
    html = (ROOT / 'web/index.html').read_text(encoding='utf-8')
    assert 'data-map-mode="world"' in html and 'id="worldMap"' in html
