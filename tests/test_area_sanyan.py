"""三煙谷（d/sanyan/）、靈雲觀（d/lingyun/）、星光指環（岩心）任務與茅山步法。

設計與使用者決定見 docs/AREA_SANYAN.md。
"""
from pathlib import Path
import json
import re

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'
OPP = {'north': 'south', 'south': 'north', 'east': 'west', 'west': 'east', 'northeast': 'southwest',
       'southwest': 'northeast', 'northwest': 'southeast', 'southeast': 'northwest', 'enter': 'out', 'out': 'enter',
       'eastup': 'westdown', 'westdown': 'eastup'}
NOSTART = set('﹗！？﹖，﹐。﹒、；﹔：﹕」』）】〉》…')
OLD = {'sanyan', 'smoke_vent', 'post_house', 'ly_library', 'ly_storeroom'}   # 舊站原文
ODD = {('smoke_vent', 'southwest'), ('sanyan', 'enter')}   # 從三煙谷 enter 山縫進煙口，舊站原文說出口在西南


def read(p):
    return p.read_text(encoding='utf-8')


def rooms():
    return sorted((MUD / 'd/sanyan').glob('*.c')) + sorted((MUD / 'd/lingyun').glob('*.c'))


def exits(path):
    m = re.search(r'set\("exits", \(\[(.*?)\]\)\);', read(path), re.S)
    return dict(re.findall(r'"([a-z]+)" : "(/[^"]+)"', m.group(1)))


def long_of(path):
    return re.search(r'@LONG\n(.*?)\nLONG', read(path), re.S).group(1)


def width(s):
    return sum(2 if ord(c) > 127 else 1 for c in s)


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


def test_room_count_and_link_from_kangping():
    assert len(list((MUD / 'd/sanyan').glob('*.c'))) == 15
    assert len(list((MUD / 'd/lingyun').glob('*.c'))) == 9
    assert exits(MUD / 'd/kangping/valley_mouth.c')['north'] == '/d/sanyan/valley_road1'
    assert exits(MUD / 'd/sanyan/valley_road1.c')['south'] == '/d/kangping/valley_mouth'


def test_exits_are_two_way():
    for p in rooms():
        here = '/' + p.relative_to(MUD).with_suffix('').as_posix()
        for d, to in exits(p).items():
            if not to.startswith(('/d/sanyan/', '/d/lingyun/')):
                continue
            back = exits(MUD / (to[1:] + '.c'))
            assert here in back.values(), (p.stem, d, to)
            if (p.stem, d) not in ODD:
                assert back.get(OPP[d]) == here, (p.stem, d, to)


def test_route_the_user_drew():
    want = [('valley_road1', 'north', 'valley_road2'), ('valley_road2', 'northwest', 'valley_road3'),
            ('valley_road3', 'north', 'valley_road4'), ('valley_road4', 'north', 'valley_bottom'),
            ('valley_bottom', 'northwest', 'sanyan'), ('valley_bottom', 'east', 'mountain_road'),
            ('mountain_road', 'eastup', '/d/lingyun/ly_steps')]
    for a, d, b in want:
        assert exits(MUD / f'd/sanyan/{a}.c')[d] == (b if b.startswith('/') else '/d/sanyan/' + b)
    wolves = {'valley_road2': 3, 'valley_road3': 3, 'valley_road4': 5}
    for r, n in wolves.items():
        assert f'"/d/sanyan/npc/wild_wolf" : {n},' in read(MUD / f'd/sanyan/{r}.c')
    assert 'wild_wolf' not in read(MUD / 'd/sanyan/valley_road1.c')


def test_room_text_rules():
    for p in rooms():
        text = long_of(p)
        assert '\n' not in text and not re.search(r'[a-zA-Z]', text), p.stem   # 房間敘述不寫指令
        lines = wrap(text)
        assert max(width(x) + (4 if i == 0 else 0) for i, x in enumerate(lines)) <= 72, p.stem
        if p.stem not in OLD:
            assert 3 <= len(lines) <= 4 and width(lines[-1]) >= 12, (p.stem, len(lines))
        s = read(p)
        assert 'docs/AREA_SANYAN.md' in s


def test_only_library_is_safe():
    safe = [p.stem for p in rooms() if 'no_fight' in read(p)]
    assert safe == ['ly_library']


def test_quest_npcs_no_slave_and_hooks():
    npcs = ['snow/npc/oldman', 'snow/npc/girl', 'xueshan/npc/young_lady', 'wutang/npc/yang_zlin',
            'swaylan/lunmay/npc/may_lan_wu', 'longan/npc/ying_xiao_tian', 'longan/npc/liu_jing_hua',
            'longan/npc/long_qing', 'lee/npc/nee_cheng', 'lee/npc/lee_yong', 'sanyan/npc/lee_lu_wen',
            'lingyun/npc/chang_zheng_xuan', 'lingyun/npc/chang_zhen', 'lingyun/npc/lin_zheng_yang']
    for n in npcs:
        s = read(MUD / 'd' / (n + '.c'))
        assert 'set("no_slave", 1);' in s, n
        if n.startswith(('lingyun', 'sanyan')):
            continue
        assert '#include "/d/sanyan/npc/star_quest.h"' in s, n
    assert 'sanyan_hairpin' in read(MUD / 'd/shuiyue/npc/yu_tian_shan.c')
    lady = read(MUD / 'd/sanyan/npc/lee_lu_wen.c')
    assert 'random(2)' in lady and 'bonze_core' in lady and '消失在山徑盡頭' in lady and '消失在夜色' not in lady


def test_moved_items():
    moved = read(MUD / 'adm/etc/moved_paths')
    for a, b in [('/custom/armor/finger/star_ring', '/d/sanyan/npc/obj/star_ring'),
                 ('/custom/weapon/blade/butterfly_kris', '/d/sanyan/npc/obj/butterfly_kris'),
                 ('/custom/armor/head/old_silver_hairpin', '/d/sanyan/npc/obj/old_silver_hairpin'),
                 ('/custom/armor/finger/zhuoyu_ring', '/d/snow/npc/obj/zhuoyu_ring'),
                 ('/custom/armor/head/hanba_hairpin', '/d/shuiyue/npc/obj/hanba_hairpin'),
                 ('/d/mengjia/npc/lin_zheng_yang', '/d/lingyun/npc/lin_zheng_yang'),
                 ('/d/wuwei/npc/stake', '/d/npc/stake')]:
        assert f'{a} {b}' in moved, a
    assert 'lin_zheng_yang' not in read(MUD / 'd/mengjia/inn.c')


def test_mao_shan_steps():
    s = read(MUD / 'daemon/skill/mao-shan_steps.c')
    assert 'register_skill_daemon("mao-shan steps")' in s and '你終於練成了茅山步法。' in s
    assert 'usage == "dodge"' in s
    h = read(MUD / 'docs/help/mao-shan_steps.txt')
    assert h.startswith('\x1b[1;33m茅山步法（mao-shan steps）') and '\n【任務背景】' in h
    for f in ['mao-shan.cloud', 'mao-shan.fog', 'mao-shan.wind']:
        assert 'help mao-shan steps' in read(MUD / f'docs/help/{f}.txt'), f
    lib = read(MUD / 'd/lingyun/ly_library.c')
    assert 'add_action("do_organize", "organize")' in lib and '整理 (organize) 一番' in lib


def test_web_maps():
    g = json.loads(read(ROOT / 'web/world_static_map.json'))
    for pre, area, n in [('/d/sanyan/', '三煙谷', 15), ('/d/lingyun/', '靈雲觀', 9)]:
        ids = [x for x in g['nodes'] if x['id'].startswith(pre)]
        assert len(ids) == n and {x['area'] for x in ids} == {area}
        pos = [(x['x'], x['y']) for x in ids]
        assert len(pos) == len(set(pos))
    assert any(e['from'] == '/d/kangping/valley_mouth' and e['to'] == '/d/sanyan/valley_road1' for e in g['edges'])
    a = json.loads(read(ROOT / 'web/world_area_map.json'))
    assert any(e[:2] == ['康平村', '三煙谷'] for e in a['edges'])
    assert any(e[:2] == ['三煙谷', '靈雲觀'] for e in a['edges'])
