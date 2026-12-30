"""羅城（d/luocheng/）：李家村往東過溪的死城、六甲山，與收魂傘任務、鬼王散殃。

設計與使用者決定見 docs/AREA_LUOCHENG.md。
"""
from pathlib import Path
import json
import re

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'
L = MUD / 'd' / 'luocheng'
OPP = {'north': 'south', 'south': 'north', 'east': 'west', 'west': 'east', 'northeast': 'southwest',
       'southwest': 'northeast', 'northwest': 'southeast', 'southeast': 'northwest', 'enter': 'out', 'out': 'enter',
       'up': 'down', 'down': 'up', 'northup': 'southdown', 'southdown': 'northup', 'eastdown': 'westup',
       'westup': 'eastdown'}
NOSTART = set('﹗！？﹖，﹐。﹒、；﹔：﹕」』）】〉》…')
OLD = {'north_street', 'south_street', 'square', 'alley', 'peak_wu', 'peak_zi', 'peak_cave', 'peak_yin',
       'secret_room', 'inn', 'school', 'herb_shop', 'pawnshop'}   # 舊站原文


def read(p):
    return p.read_text(encoding='utf-8')


def rooms():
    return sorted(L.glob('*.c'))


def exits(path):
    m = re.search(r'set\("exits", \(\[(.*?)\]\)\);', read(path), re.S)
    out = {}
    for d, rel, ab in re.findall(r'"([a-z]+)" : (?:__DIR__"([^"]+)"|"(/[^"]+)")', m.group(1) if m else ''):
        out[d] = rel or ab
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


def test_room_count_and_link_from_lee():
    assert len(rooms()) == 32
    lee = read(MUD / 'd/lee/riverside_n2.c')
    assert '"east" : "/d/luocheng/bridge"' in lee
    assert exits(L / 'bridge.c')['west'] == '/d/lee/riverside_n2'


def test_exits_are_two_way():
    for p in rooms():
        for d, to in exits(p).items():
            if to.startswith('/'):
                continue
            back = exits(L / (to + '.c'))
            assert back.get(OPP[d]) == p.stem, (p.stem, d, to)


def test_room_text_rules():
    for p in rooms():
        text = long_of(p)
        assert '\n' not in text and not re.search(r'[a-zA-Z]', text), p.stem   # 房間敘述不寫指令
        lines = wrap(text)
        assert max(width(x) + (4 if i == 0 else 0) for i, x in enumerate(lines)) <= 72, p.stem
        if p.stem not in OLD:
            assert 3 <= len(lines) <= 4 and width(lines[-1]) >= 12, (p.stem, len(lines))
            assert '舊站原文' not in read(p), p.stem
        else:
            assert '舊站原文' in read(p), p.stem


def test_safe_rooms_and_altar_yard():
    for stem in ('inn', 'pawnshop', 'herb_shop', 'ruined_temple'):
        assert 'set("no_fight", 1)' in read(L / f'{stem}.c'), stem
    assert 'valid_startroom' in read(L / 'inn.c')
    assert 'no_fight' not in read(L / 'altar_yard.c')   # 鬼王在法壇小院出現，要打得起來
    # 破廟是安全區，鬼魂還陽後不會在同一格被二次殺死（使用者指示，2026-12-29）


def test_explore_actions_hint_only_in_details():
    alley, wu, yin = read(L / 'alley.c'), read(L / 'peak_wu.c'), read(L / 'peak_yin.c')
    assert 'add_action("do_search", "search")' in alley and '(search)' in alley and 'obj/school_key' in alley
    assert 'add_action("do_jump", "jump")' in wu and '(jump)' in wu and '__DIR__"peak_yin"' in wu
    assert 'add_action("do_climb", "climb")' in yin and '(climb)' in yin and '__DIR__"peak_wu"' in yin
    assert '"lock" : "luocheng_school"' in read(L / 'school.c') and '"lock" : "luocheng_school"' in read(L / 'secret_room.c')
    assert 'set("lock", "luocheng_school")' in read(L / 'obj/school_key.c')


def test_quest_npcs():
    t, b = read(L / 'npc/taoist_sui_yuan.c'), read(L / 'npc/bonze_kong_kong.c')
    assert '"taoist sui-yuan", "taoist", "sui-yuan", "sui yuan"' in t and 'set("no_slave", 1)' in t
    assert '"bonze kong-kong", "bonze", "kong-kong", "kong kong"' in b and 'set("no_slave", 1)' in b
    assert '"monk"' not in b.split('set_name')[1].split(')')[0]   # ID 用 bonze，不用 monk
    assert 'apply/vision_of_ghost' in t   # 看得見鬼才搭話
    h = read(L / 'npc/soul_umbrella.h')
    assert '#define UMB_YIN_NEED    49' in h and '#define UMB_YANG_NEED   81' in h
    for n, tier in ((7, 0), (8, 1), (15, 1), (16, 2), (25, 2), (26, 3), (49, 3), (50, 4), (62, 4), (63, 5), (80, 5), (81, 6)):
        lim = [8, 16, 26, 50, 63, 81]
        assert sum(n >= x for x in lim) == tier
    for x in ('n < 8', 'n < 16', 'n < 26', 'n < 50', 'n < 63', 'n < 81', '63 + random(19)'):
        assert x in h, x
    gear = re.search(r'UMB_RACE_GEAR = \(\{(.*?)\}\);', h, re.S).group(1)
    names = re.findall(r'"([a-z_]+)"', gear)
    assert len(names) == 12
    for n in names:
        s = read(L / 'npc/obj' / f'{n}.c')
        assert 'query_race() != "' in s and 'F_UNIQUE' not in s, n


def test_umbrella_capture_rule():
    u = read(L / 'npc/obj/soul_umbrella.c')
    assert 'add_action("do_capture", "capture")' in u and '(capture)' in u
    # inherits() 要共用檔在記憶體裡才準，比對前一定要先載入
    assert 0 < u.find('load_object(GHOST_BASE);') < u.find('inherits(GHOST_BASE, ob)')
    assert 'inherits(GHOST_BASE, ob)' in u and 'no_capture' in u and '"life_form") == "ghost"' in u
    assert 'apply/vision_of_ghost' in u and 'no_fight' not in u.split('int do_capture')[1]
    assert '收魂傘內共有 " + ghosts + " 隻孤魂野鬼。' in u
    assert 'query_autoload' in u and 'query_autoload' in read(L / 'npc/obj/grey_umbrella.c')
    # 最多 81 隻，滿了就收不進去：檢查要在鬼被收走之前（使用者指示，2026-12-30）
    cap = u.split('int do_capture')[1]
    assert '#define MAX_GHOSTS 81' in u
    assert cap.index('ghosts >= MAX_GHOSTS') < cap.index('destruct(ob)')
    assert '收魂傘微微顫動著﹐似乎已經無法再容納更多的鬼魂了。' in cap
    assert 'set("no_capture", 1)' in read(MUD / 'd/npc/ghost/ghost_child.c')
    assert 'add_action("do_recall", "recall")' in read(L / 'npc/obj/hearth_scroll.c')


def test_boss_and_generals():
    s = read(L / 'npc/san_yang.c')
    assert 'set_level(70)' in s and 'set_power("S")' in s and 'set_class("soldier")' in s
    assert '#define SAN_GIN     2500' in s and '#define SAN_KEE     4000' in s and 'set_attr("con", 80)' in s and '#define SAN_SEN     1200' in s
    assert 'summon_all' in s and 'GENERAL_NAMES' in s and 'victim_name' in s
    g = read(L / 'npc/ghost_general.h')
    assert 'set_level(60)' in g and 'set_recovery(1)' in g and 'start_busy(2)' in g
    assert '#define GENERAL_GIN     1500' in g and '#define GENERAL_KEE     2000' in g and '#define GENERAL_SEN     1000' in g
    for src in (s, g):
        assert 'berserking && type == "kee"' in src   # 狂擊不扣氣
    dmg = {'break_wheel_axe': (4, 18, 150, 27), 'hellfire_blade': (3, 25, 90, 8), 'phosphor_sword': (3, 18, 80, 6),
           'soul_guide_staff': (4, 8, 80, 10), 'soul_crusher_hammer': (5, 21, 166, 45)}
    lo_hi = {'break_wheel_axe': (31, 99), 'hellfire_blade': (11, 83), 'phosphor_sword': (9, 60),
             'soul_guide_staff': (14, 42), 'soul_crusher_hammer': (50, 150)}
    for f, (m, r, st, roll) in dmg.items():
        w = read(L / 'npc/obj' / f'{f}.c')
        assert f'init_damage({m}, {r}, {st}, {roll},' in w, f
        assert (m + roll, m * r + roll) == lo_hi[f], f
        assert 'F_UNIQUE' not in w
    assert 'query_attr("str") < 45' in read(L / 'npc/obj/soul_crusher_hammer.c')


def test_items_moved_out_of_custom():
    moved = read(MUD / 'adm/etc/moved_paths')
    for old in ('/custom/weapon/sword/red_of_sword', '/custom/armor/neck/malik_necklace', '/custom/armor/leg/dingling_legs',
                '/custom/armor/finger/woochan_ring', '/custom/armor/feet/jiaojao_boots',
                '/custom/armor/waist/girdle_of_headless', '/custom/armor/hand/yenhold_gauntlets'):
        name = old.rsplit('/', 1)[1]
        assert f'{old} /d/luocheng/npc/obj/{name}' in moved
        assert not (MUD / (old.lstrip('/') + '.c')).exists()
        assert (L / 'npc/obj' / f'{name}.c').exists()


def test_static_map():
    g = json.loads(read(ROOT / 'web/world_static_map.json'))
    ids = [n for n in g['nodes'] if n['id'].startswith('/d/luocheng/')]
    assert len(ids) == 32
    pos = [(n['x'], n['y'], n.get('layer')) for n in ids]
    assert len(pos) == len(set(pos))
    assert any(e['from'] == '/d/lee/riverside_n2' and e['to'] == '/d/luocheng/bridge' for e in g['edges'])
    vec = {'north': (0, -1), 'south': (0, 1), 'east': (1, 0), 'west': (-1, 0),
           'northeast': (1, -1), 'northwest': (-1, -1), 'southeast': (1, 1), 'southwest': (-1, 1)}
    node = {n['id']: n for n in ids}
    for e in g['edges']:
        a, b = node.get(e['from']), node.get(e['to'])
        if not a or not b or a.get('area') != b.get('area') or a.get('layer') != b.get('layer'):
            continue
        d = e['direction']
        base = d[:-2] if d.endswith('up') else d[:-4] if d.endswith('down') else d
        if base not in vec:
            continue
        assert (b['x'] - a['x'], b['y'] - a['y']) == vec[base], (e['from'], d)


def test_ruined_temple_town_god():
    """破廟有城隍爺讓鬼魂還陽（使用者指示，2026-12-29）；城隍爺不給收魂傘收。"""
    room = read(L / 'ruined_temple.c')
    assert 'npc/town_god' in room and '"破廟"' in room and 'east_gate' in room
    assert 'ruined_temple' in read(L / 'east_gate.c')
    yard = read(L / 'altar_yard.c')
    assert 'taoist_sui_yuan' in yard and 'town_god' not in yard and '"法壇小院"' in yard
    god = read(L / 'npc/town_god.c')
    assert 'do_register' in god and 'no_capture' in god
    assert 'small_waterskin' in read(L / 'npc/innkeeper.c')


def test_oolong_pill():
    """烏龍丸：比烏心丹強一倍（精氣各 30）、飲水食物減半（水 15、食物 3）（使用者指示，2026-12-29）。"""
    p = read(L / 'npc/obj/oolong_pill.c')
    for s in ('"gin", 30', '"kee", 30', '"water", 15', '"food", 3'):
        assert s in p
    assert 'npc/obj/oolong_pill' in read(L / 'npc/old_huang.c')


def test_boss_devour_order_and_last_words():
    """散殃先吞屍體再吞活鬼將、只在房間重置時退場；一僧一道臨死互相調侃（使用者指示，2026-12-29）。"""
    boss = read(L / 'npc/san_yang.c')
    assert boss.index('victim_name') < boss.index('luocheng_general") && !ob->is_corpse()')
    assert 'idle_check' not in boss
    assert 'retreat()' in read(L / 'altar_yard.c')
    h = read(L / 'npc/soul_umbrella.h')
    assert 'LAST_WORDS' in h and 'unconcious' in h and ' ... ' in h
    # 一下子被打到昏倒、斷氣或爆形體，只要場上還有鬼將（含屍體）就先吞（2026-12-29）
    assert 'varargs void unconcious' in boss and 'devour() ) return;' in boss and '"HP"' in boss
    # 出場：四名鬼將一次叫出來，舔嘴唇那句拿掉
    assert 'summon_all' in boss and '舔了舔嘴唇' not in h and '一個也別想走！' in h
    g = read(L / 'npc/ghost_general.h')
    # 根骨要在 setup() 之前設，形體上限才會照根骨 x 5 算（散殃 400、鬼將 300）
    assert boss.index('set_attr("con", 80)') < boss.index('setup();')
    assert g.index('set_attr("con", 60)') < g.index('void general_after_setup')
    assert 'set_attr("con", 60)' in g and 'general_eat_pill' in g and 'yin_burst();' in g
