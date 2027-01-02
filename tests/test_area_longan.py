"""龍安鎮（d/longan/）：寧波湖、聽湖別院、龍張兩家、七層妖塔、黑龍與九轉異龍珠、紫煙鎮快車。

設計與使用者決定見 docs/AREA_LONGAN.md。
"""
from pathlib import Path
import json
import re

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'
L = MUD / 'd' / 'longan'
T = L / 'tower'
OPP = {'north': 'south', 'south': 'north', 'east': 'west', 'west': 'east', 'northeast': 'southwest',
       'southwest': 'northeast', 'northwest': 'southeast', 'southeast': 'northwest', 'enter': 'out', 'out': 'enter',
       'up': 'down', 'down': 'up'}
NOSTART = set('﹗！？﹖，﹐。﹒、；﹔：﹕」』）】〉》…')
OLD = {'inn', 'wine_shop', 'long_hall', 'long_garden', 'shabby_house', 'dragon_slayer_study', 'secret_room',
       'guest_room', 'lakeshore', 'lake_cave', 'cave_bottom', 'f1_pool'}   # 舊站原文
CARTS = {'cart_dahe', 'cart_aliang'}


def read(p):
    return p.read_text(encoding='utf-8')


def rooms():
    return sorted(L.glob('*.c')) + sorted(T.glob('*.c'))


def rid(p):
    return '/' + p.relative_to(MUD).with_suffix('').as_posix()


def exits(path):
    m = re.search(r'set\("exits", \(\[(.*?)\]\)\);', read(path), re.S)
    out = {}
    base = rid(path).rsplit('/', 1)[0] + '/'
    for d, rel, ab in re.findall(r'"([a-z]+)" : (?:__DIR__"([^"]+)"|"(/[^"]+)")', m.group(1) if m else ''):
        out[d] = base + rel if rel else ab
    return out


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


def test_room_count_and_links():
    assert len(rooms()) == 96   # 鎮上與官道 65、妖塔 29、快車 2
    assert len(list(T.glob('*.c'))) == 29
    assert exits(MUD / 'd/wuwei/road8.c')['east'] == '/d/longan/road'
    assert exits(L / 'road.c')['west'] == '/d/wuwei/road8'
    road = ['road', 'road2', 'road3', 'road4', 'road5', 'longan_road']
    for a, b in zip(road, road[1:]):
        assert exits(L / f'{a}.c')['southeast'] == f'/d/longan/{b}'   # 照舊站 6se（使用者定案，2026-12-30）
    assert '"龍安道"' in read(L / 'longan_road.c') and '龍安路口' not in read(L / 'longan_road.c')


def test_exits_are_two_way():
    for p in rooms():
        for d, to in exits(p).items():
            if not to.startswith('/d/longan/') or rid(p) == '/d/longan/secret_room':
                continue   # 暗室靠屠龍居的機關進來，回程只有 out
            if rid(p) == '/d/longan/tower/f1_bone_passage' and d == 'south':
                continue   # 妖塔外要 push 龍頭才進得來，回程走 south（使用者指示，2027-01-01）
            back = exits(MUD / (to.lstrip('/') + '.c'))
            assert back.get(OPP[d]) == rid(p), (rid(p), d, to)


def test_room_text_rules():
    for p in rooms():
        if p.stem in CARTS:
            continue
        text = long_of(p)
        assert '\n' not in text and not re.search(r'[a-zA-Z]', text), p.stem   # 房間敘述不寫指令
        lines = wrap(text)
        assert max(width(x) + (4 if i == 0 else 0) for i, x in enumerate(lines)) <= 72, p.stem
        if p.stem in OLD:
            assert '舊站原文' in read(p), p.stem
        else:
            assert 3 <= len(lines) <= 4 and width(lines[-1]) >= 12, (p.stem, len(lines))
            assert '舊站原文' not in read(p), p.stem
    assert '寧波湖' in long_of(L / 'lake_cave.c') and '平波' not in long_of(L / 'lake_cave.c')


def test_tower_pyramid():
    """一層 2×4 共 8 格，往上逐層少一格、寬度變窄（使用者指示，2026-12-30）。"""
    count = {}
    for p in T.glob('f*.c'):
        fl = int(p.stem[1])
        count[fl] = count.get(fl, 0) + 1
        s = read(p)
        assert '#include "tower.h"' in s and 'set("map/area", "妖塔");' in s
        assert f'set("map/layer", "{"一二三四五六七"[fl - 1]}層");' in s
    assert count == {1: 8, 2: 6, 3: 5, 4: 4, 5: 3, 6: 2, 7: 1}
    h = read(T / 'tower.h')
    assert '"life_form") == "ghost"' in h and 'tower_guard' in h
    assert 'query_leader()' in h   # 塔裡的 NPC 出不了塔門，只有跟著玩家的隨從能出去（2026-12-31）
    front = read(L / 'tower_front.c')
    assert 'arg != "龍頭"' in front and 'north' not in exits(L / 'tower_front.c')   # push 龍頭才進塔，鬼魂與 NPC 進不去
    for f in ('ghost_of_kills', 'wronged_soul', 'soul_hook_ghost', 'mo_yun', 'chang_huang'):
        assert 'set("no_slave", 1);' in read(L / 'npc' / f'{f}.c'), f
    for f in ('wronged_soul', 'soul_hook_ghost', 'mo_yun', 'chang_huang'):
        assert 'set("tower_guard", 1);' in read(L / 'npc' / f'{f}.c'), f
    for f in ('lin_qing_yun', 'chao_jun_hao', 'ghost_of_kills'):
        assert 'tower_guard' not in read(L / 'npc' / f'{f}.c'), f


def test_tower_people_and_ghosts():
    where = {'f1_pool': 'ghost_of_kills', 'f2_pillar_cell': 'wronged_soul', 'f3_soul_hook_hall': 'soul_hook_ghost',
             'f4_banner_hall': 'mo_yun', 'f5_mirror_room': 'lin_qing_yun', 'f6_seal_altar': 'chang_huang',
             'f7_top_chamber': 'chao_jun_hao'}
    for room, npc in where.items():
        assert f'/d/longan/npc/{npc}"' in read(T / f'{room}.c'), room
        s = read(L / 'npc' / f'{npc}.c')
        assert 'set_race("human");' in s and 'std_ghost' not in s, npc   # 名字帶鬼的也是人形（2026-12-30）
    ghosts = re.findall(r'/d/npc/ghost/(\w+)"', ''.join(read(p) for p in T.glob('*.c')))
    assert sorted(ghosts) == sorted(['akasita', 'kosamebou', 'poltergeist', 'kyoukotu', 'hikesibaba', 'kamioni',
                                     'ungaikyou', 'iyaya', 'tennjyouname', 'osakabe'])
    for g in ('akasita', 'kyoukotu', 'kamioni', 'osakabe'):
        assert 'inherit "/d/npc/ghost/std_ghost";' in read(MUD / 'd/npc/ghost' / f'{g}.c'), g


def test_tower_gear_originals():
    gear = {'ghost_of_kills': ['bone_staff'], 'wronged_soul': ['black_suit'], 'soul_hook_ghost': ['god_whip'],
            'mo_yun': ['dragon_killer_axe', 'hell_dragon_armor', 'blood_stained_cloth', 'fire_gauntlets', 'chaos_pearl'],
            'lin_qing_yun': ['hundreds_poison_sword', 'white_cloth', 'pearl_ring'],
            'chang_huang': ['whirlwind_blunt', 'black_gauntlets', 'ghosts_girdle', 'jiutian_stone'],
            'chao_jun_hao': ['pure_dragon_sword', 'pure_phonix_sword', 'white_dragon_plate', 'snowy_bracers', 'silk_cloth']}
    for npc, items in gear.items():
        s = read(L / 'npc' / f'{npc}.c')
        for it in items:
            assert f'/{it}"' in s, (npc, it)


def test_puzzles():
    study = read(L / 'dragon_slayer_study.c')
    for verb in ('study', 'press', 'search', 'pull'):
        assert f'add_action("do_{verb}", "{verb}")' in study
    assert '(study)' in study and '(pull)' in study and '__DIR__"secret_room"' in study
    assert exits(L / 'secret_room.c') == {'out': '/d/longan/dragon_slayer_study'}
    pool = read(T / 'f1_pool.c')
    assert 'add_action("do_jump", "jump")' in pool and '(jump)' in pool and '/d/longan/lake_cave' in pool
    cave = read(L / 'lake_cave.c')
    assert 'add_action("do_swim", "swim")' in cave and '(swim)' in cave and 'lakeshore' in cave


def test_dragon_and_pearl():
    d = read(L / 'npc/black_dragon.c')
    assert 'set_beast(10);' in d and 'pearl_in_world()' in d and 'set("attitude", "aggressive");' in d
    assert d.index('set_attr("con", 80)') < d.index('setup();')
    # 加強（使用者同意，2026-12-30）：野獸技能 150（要在 setup() 之後才不會被 set_beast 蓋掉）、臂力 50、法術 30%、回氣兩次
    assert d.index('setup();') < d.index('set_skill("beast", 150);')
    assert d.index('set_attr("str", 50);') < d.index('setup();')
    assert 'set("chat_chance_combat", 30);' in d and 'set_recovery(2);' in d and 'recovery_msg' in d
    p = read(MUD / 'd/npc/obj/dragon_pearl.c')   # 龍安、水月村兩區都用，2026-12-30 搬到 /d/npc/obj/
    assert '"dragon pearl", "pearl"' in p and 'add_action("do_roll", "roll")' in p and '/d/longan/lakeshore' in p
    assert '/d/longan/lake_cave' in p and '/d/longan/cave_bottom' in p


def test_safe_rooms_and_town_people():
    assert 'inherit INN;' in read(L / 'inn.c') and 'valid_startroom' in read(L / 'inn.c')
    for stem in ('inn', 'wine_shop'):
        assert 'set("no_fight", 1)' in read(L / f'{stem}.c'), stem
    for f in ('scholar_wang', 'old_man', 'long_teng', 'long_qing', 'chang_li', 'chang_tian_yun', 'liu_jing_hua',
              'uncle_mo', 'masked_man', 'ying_xiao_tian', 'lin_qing_yun', 'chao_jun_hao'):
        assert 'set("no_slave", 1);' in read(L / 'npc' / f'{f}.c'), f
    assert '"long teng", "long", "teng"' in read(L / 'npc/long_teng.c')   # 龍拼 long（2026-12-30）
    assert '"uncle mo", "uncle", "mo"' in read(L / 'npc/uncle_mo.c')       # 莫拼 mo（2026-12-30）
    assert '/custom/legacy_npc/ying_xiao_tian /d/longan/npc/ying_xiao_tian' in read(MUD / 'adm/etc/moved_paths')
    assert not (MUD / 'custom/legacy_npc/ying_xiao_tian.c').exists()


def test_express_cart():
    """紫煙鎮渡口的大何、龍安道的阿良，快車往返（使用者定案，2026-12-30：快車保留）。"""
    assert '/d/longan/npc/da_he' in read(MUD / 'd/ziyan/ferry.c')
    assert 'npc/a_liang' in read(L / 'longan_road.c')
    for f in ('da_he', 'a_liang'):
        s = read(L / 'npc' / f'{f}.c')
        assert 'inherit "/d/wutang/npc/rickshaw";' in s and '"/d/ziyan/ferry", "/d/longan/longan_road"' in s
        assert 'start_rickshaw();' in s
    for c in CARTS:
        assert 'set("no_fight", 1);' in read(L / f'{c}.c') and '"exits"' not in read(L / f'{c}.c')


def test_static_map():
    g = json.loads(read(ROOT / 'web/world_static_map.json'))
    nodes = [n for n in g['nodes'] if n['id'].startswith('/d/longan/')]
    assert len(nodes) == len(rooms())
    pos = [(n['area'], n.get('layer'), n['x'], n['y']) for n in nodes]
    assert len(pos) == len(set(pos))
    assert any(e['from'] == '/d/wuwei/road8' and e['to'] == '/d/longan/road' for e in g['edges'])
    vec = {'north': (0, -1), 'south': (0, 1), 'east': (1, 0), 'west': (-1, 0),
           'northeast': (1, -1), 'northwest': (-1, -1), 'southeast': (1, 1), 'southwest': (-1, 1)}
    node = {n['id']: n for n in nodes}
    for e in g['edges']:
        a, b = node.get(e['from']), node.get(e['to'])
        if not a or not b or a.get('area') != b.get('area') or a.get('layer') != b.get('layer'):
            continue
        if e['direction'] in vec:
            assert (b['x'] - a['x'], b['y'] - a['y']) == vec[e['direction']], (e['from'], e['direction'])
    over = json.loads(read(ROOT / 'web/world_area_map.json'))
    box = [a for a in over['areas'] if a['name'] == '龍安鎮'][0]
    assert set(box['areas']) == {'龍安鎮', '龍安官道', '快車'}
    tower = [a for a in over['areas'] if a['name'] == '妖塔'][0]   # 妖塔在全區圖上獨立一格（使用者指示，2027-01-01）
    assert tower['areas'] == ['妖塔'] and tower['x'] > box['x']
