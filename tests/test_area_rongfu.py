"""榮府（d/rongfu/）：風城東街往東的官道與榮府府邸。

設計與使用者決定見 docs/AREA_RONGFU.md。
"""
from pathlib import Path
import json
import re

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'
R = MUD / 'd' / 'rongfu'
OPP = {'north': 'south', 'south': 'north', 'east': 'west', 'west': 'east'}
NOSTART = set('﹗！？﹖，﹐。﹒、；﹔：﹕」』）】〉》…')
OLD = {'alchemy_room'}   # 舊站原文（丹房）


def read(p):
    return p.read_text(encoding='utf-8')


def exits(stem):
    m = re.search(r'set\("exits", \(\[(.*?)\]\)\);', read(R / (stem + '.c')), re.S)
    return dict(re.findall(r'"([a-z]+)" : "(/[^"]+)"', m.group(1)))


def long_of(stem):
    return re.search(r'@LONG\n(.*?)\nLONG', read(R / (stem + '.c')), re.S).group(1)


def wrap(s, w=70, first=4):
    out, n = '', first
    for ch in s:
        cw = 2 if ord(ch) > 127 else 1
        if n + cw > w and ch not in NOSTART:
            out += '\n'
            n = 0
        out += ch
        n += cw
    return out.split('\n')


def test_rooms_and_exits():
    rooms = sorted(p.stem for p in R.glob('*.c'))
    assert len(rooms) == 14
    assert exits('east_road1')['west'] == '/d/fengcheng/east_street2'
    assert '"east" : "/d/rongfu/east_road1"' in read(MUD / 'd/fengcheng/east_street2.c')
    for r in rooms:
        for d, t in exits(r).items():
            if t.startswith('/d/rongfu/'):
                assert exits(t.rsplit('/', 1)[1]).get(OPP[d]) == '/d/rongfu/' + r, (r, d, t)
        assert 'set("map/area", "榮府");' in read(R / (r + '.c')), r
    # 舊站「榮世國 S 2E」到丹房：大廳往南是前院，前院往東兩格是丹房。
    assert exits('hall')['south'] == '/d/rongfu/front_yard'
    assert exits('front_yard')['east'] == '/d/rongfu/east_corridor'
    assert exits('east_corridor')['east'] == '/d/rongfu/alchemy_room'


def test_room_text_layout():
    for p in R.glob('*.c'):
        t = long_of(p.stem)
        assert '\n' not in t, p.stem
        if p.stem in OLD:
            continue
        lines = wrap(t)
        assert 3 <= len(lines) <= 4, p.stem
        assert len(lines[-1]) >= 6, p.stem
    assert '但你萬全不覺得有多麼炎熱' in long_of('alchemy_room')   # 舊站原文照抄


def test_npcs():
    def npc(n):
        return read(R / 'npc' / (n + '.c'))
    r = npc('rong_shi_guo')
    assert 'set_level(60);' in r and 'set_power("A");' in r and 'set("no_slave", 1);' in r
    assert '/d/rongfu/npc/obj/serpent_cane' in r and '/d/rongfu/npc/obj/dragon_head_cane' in r
    assert 'environment(cane) != this_object()' in r
    o = npc('ou_yang_zhong')
    assert '"ou-yang zhong", "ou-yang", "ou yang", "zhong"' in o and 'set("no_slave", 1);' in o
    l = npc('li_xue_xing')
    assert '"li xue xing", "li", "xue xing", "xue", "xing"' in l and 'set_level(50);' in l and 'set_power("A");' in l
    f = npc('ro_uen_fei')
    assert '"ro uen fei", "ro", "uen fei", "uen", "fei"' in f and '"fighter.tiger"' in f
    assert 'set_level(50);' in f and 'set_power("A");' in f and 'set_race("human");' in f
    assert '/d/npc/obj/war_hat' in f and 'colosus_blade")->wield("twohanded blade")' in f
    assert 'inherit "/feature/npc/dummy";' in npc('stone_buddha')
    moved = read(MUD / 'adm/etc/moved_paths')
    for a, b in [('/custom/legacy_npc/rong_shi_guo', '/d/rongfu/npc/rong_shi_guo'),
                 ('/custom/weapon/blade/colosus_blade', '/d/rongfu/npc/obj/colosus_blade'),
                 ('/d/lee/npc/obj/war_hat', '/d/npc/obj/war_hat')]:
        assert f'{a} {b}' in moved


def test_web_maps():
    g = json.loads(read(ROOT / 'web/world_static_map.json'))
    ids = [n for n in g['nodes'] if n['id'].startswith('/d/rongfu/')]
    assert len(ids) == 14 and {n['area'] for n in ids} == {'榮府'}
    assert any(e['from'] == '/d/fengcheng/east_street2' and e['to'] == '/d/rongfu/east_road1' for e in g['edges'])
    pos = [(n['x'], n['y']) for n in ids]
    assert len(pos) == len(set(pos))
    a = json.loads(read(ROOT / 'web/world_area_map.json'))
    assert any(n['name'] == '榮府' for n in a['areas'])
    assert any(e[:2] == ['風城', '榮府'] for e in a['edges'])
