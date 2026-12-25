"""平陽山（d/pingyang/）：武威官道岔口往東南接出去的土匪山寨，與「平陽密函」事件。

設計與使用者決定見 docs/AREA_PINGYANG.md。
"""
from pathlib import Path
import json
import re

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'
P = MUD / 'd' / 'pingyang'
OPP = {'north': 'south', 'south': 'north', 'east': 'west', 'west': 'east', 'northeast': 'southwest',
       'southwest': 'northeast', 'northwest': 'southeast', 'southeast': 'northwest', 'enter': 'out', 'out': 'enter',
       'eastdown': 'westup', 'westup': 'eastdown', 'northup': 'southdown', 'southdown': 'northup',
       'southup': 'northdown', 'northdown': 'southup', 'eastup': 'westdown', 'westdown': 'eastup'}
NOSTART = set('﹗！？﹖，﹐。﹒、；﹔：﹕」』）】〉》…')
OLD = {'s_road', 'shop', 'inner_chamber'}   # 舊站原文
SPECIAL = {'hold'}                           # 事件後台，不是給玩家走的房間


def read(p):
    return p.read_text(encoding='utf-8')


def rooms():
    return [p for p in sorted(P.glob('*.c')) if p.stem not in SPECIAL]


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
    out, L = '', first
    for ch in s:
        cw = 2 if ord(ch) > 127 else 1
        if L + cw > w and ch not in NOSTART:
            out += '\n'
            L = 0
        out += ch
        L += cw
    return out.split('\n')


def test_room_count_and_link_from_wuwei():
    assert len(rooms()) == 33
    r8 = read(MUD / 'd/wuwei/road8.c')
    assert '"southeast" : "/d/pingyang/wild_path"' in r8
    assert '東南邊的荒草叢裡' in r8
    assert exits(P / 'wild_path.c')['northwest'] == '/d/wuwei/road8'


def test_exits_are_two_way():
    for p in rooms():
        for d, to in exits(p).items():
            if to.startswith('/'):
                continue
            back = exits(P / (to + '.c'))
            assert back.get(OPP[d]) == p.stem, (p.stem, d, to)


def test_climb_rope_both_ways():
    foot, top = read(P / 'cliff_foot.c'), read(P / 'cliff_top.c')
    assert 'add_action("do_climb", "climb")' in foot and '__DIR__"cliff_top"' in foot
    assert 'add_action("do_climb", "climb")' in top and '__DIR__"cliff_foot"' in top
    assert '(climb)' in foot and '(climb)' in top


def test_room_text_rules():
    for p in rooms():
        s = long_of(p)
        # 房間敘述不寫指令、不提等級；自寫的三到四行、標點不凸出行尾
        assert not re.search(r'\([a-z ]+\)', s), p.stem
        assert '級' not in s, p.stem
        lines = wrap(s)
        if p.stem not in OLD:
            assert 3 <= len(lines) <= 4, (p.stem, len(lines))
            assert width(lines[-1]) >= 12, p.stem
        for ln in lines[1:]:
            assert ln[0] not in NOSTART, (p.stem, ln)
    # look 的物件可以帶指令提示，格式是「字 (指令) 字」
    for p in rooms():
        for t in re.findall(r'set\("detail/[^"]+", "([^"]*)"\)', read(p)):
            for m in re.finditer(r'\(([a-z]+)\)', t):
                assert t[m.start() - 1] == ' ' and t[m.end()] == ' ', (p.stem, t)


def test_npcs_placed():
    want = {
        'drill_ground': ['tsao_shou_yi', 'bandit', 'fierce_bandit'],
        'upper_camp': ['jen_ching_fei', 'evil_bandit'],
        'war_room': ['feng_tzu_yen', 'evil_bandit'],
        'inner_chamber': ['gong_sun_yi_xiao', 'fierce_bandit', 'evil_bandit'],
        'shop': ['waiter', 'wanderer'],
        'woods': ['deer'],
    }
    for room, npcs in want.items():
        s = read(P / (room + '.c'))
        for n in npcs:
            assert f'__DIR__"npc/{n}"' in s, (room, n)
    assert 'evil_spirit_of_storm' not in ''.join(read(p) for p in P.rglob('*.c'))   # 墮落的風神不放
    for p in (P / 'npc').glob('*.c'):
        assert (P / 'npc' / p.name).exists()


def test_ids_english_and_surnames():
    names = {
        'gong_sun_yi_xiao': '"gong-sun yi xiao"', 'jen_ching_fei': '"jen ching-fei"',
        'feng_tzu_yen': '"feng tzu-yen"', 'tsao_shou_yi': '"tsao shou-yi"', 'kuo_lieh': '"kuo lieh"',
    }
    for f, idv in names.items():
        assert idv in read(P / 'npc' / (f + '.c')), f
    for p in list((P / 'npc').rglob('*.c')) + list((P / 'obj').glob('*.c')):
        for ids in re.findall(r'set_name\([^,]+, \(\{ ([^}]*) \}\)', read(p)):
            assert re.fullmatch(r'[a-z0-9 ,"\-]+', ids), (p.name, ids)


def test_unique_blade_and_gear():
    b = read(P / 'npc/obj/duanqi_blade.c')
    assert 'inherit F_UNIQUE;' in b and 'set("wield_as", "blade");' in b   # 只能右手
    assert 'init_damage(4, 19, 125, 6, "blade")' in b
    k = read(P / 'npc/kuo_lieh.c')
    assert 'duanqi_blade' in k and 'environment(blade) != this_object()' in k and 'ring_blade' in k
    gear = ['ring_blade', 'willow_blade', 'mountain_axe', 'steel_pike', 'chain_armor', 'tiger_helm',
            'war_coat', 'iron_bracers', 'swallow_leggings', 'rhino_belt']
    for g in gear:
        s = read(P / 'npc/obj' / (g + '.c'))
        assert 'F_UNIQUE' not in s, g


def test_event_daemon():
    d = read(MUD / 'daemon/misc/pingyang_war_d.c')
    assert '#define FOUND_CHANCE    67' in d
    assert '#define WAR_LIMIT       (900 * TICK)' in d and '#define TICK            2' in d and '#define LETTER_LIMIT    1800' in d
    for msg in ['平陽山上號角連聲，一寨接一寨地響了開去。', '公孫一笑朗聲道：封了寨門！敢闖寨就把小命擱在這吧！',
                '武威軍營外一支響箭破空而起，尖嘯聲拖得老長，久久不散。', '平陽寨突襲武威軍營！',
                '公孫一笑在轅門前厲聲喝道：定遠奸賊！納命來！', '武威軍營的大軍漫山殺上，要一舉掃平平陽寨！',
                '廝殺聲漸漸停歇，平陽寨上經此一役元氣大傷。', '平陽寨這一役元氣大傷，所有計畫只能按下不發。']:
        assert msg in d, msg
    # 全頻廣播一行不斷行
    for m in re.findall(r'shout\(\w+, "([^"]*)"\)', d):
        assert '\\n' not in m
    # 三位當事人都把密函交給事件程式判斷
    for f in ['d/pingyang/npc/gong_sun_yi_xiao.c', 'd/wuwei/npc/jiang_changying.c', 'd/wuwei/npc/tsung_dingyuan.c']:
        assert 'PINGYANG_WAR_D->letter_given(this_object(), who, ob)' in read(MUD / f), f
    # 參戰的 NPC 都掛上事件掛鉤（分身提升、NPC 之間只打暈）
    for f in ['tsung_dingyuan', 'fan_tieshan', 'lu_zhaoyuan', 'jiang_changying', 'captain', 'soldier', 'gate_guard']:
        s = read(MUD / 'd/wuwei/npc' / (f + '.c'))
        assert '#include "/d/pingyang/war_npc.h"' in s and 'PINGYANG_WAR_BOOST;\n    WUWEI_PIKE;\n    setup();' in s, f
        # 武威的人平時就配武威槍法（使用者指示，2026-12-22）
        assert '#include "/d/wuwei/wuwei_pike.h"' in s, f
    assert 'gate_locked()' in read(P / 'gate.c')
    assert 'knock' in read(P / 'obj/war_drum.c') and '(knock)' in read(P / 'obj/war_drum.c')


def test_web_map():
    g = json.loads(read(ROOT / 'web/world_static_map.json'))
    ids = [n for n in g['nodes'] if n['id'].startswith('/d/pingyang/')]
    assert len(ids) == 33
    pos = [(n['area'], n['x'], n['y'], n.get('layer')) for n in ids]
    assert len(pos) == len(set(pos))
    assert any(e['from'] == '/d/wuwei/road8' and e['to'] == '/d/pingyang/wild_path' for e in g['edges'])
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
        assert (b['x'] - a['x'], b['y'] - a['y']) == vec[base], (e['from'], d, e['to'])


def test_pozhen_arms():
    """破陣兵技：刀、槍、斧通用；只配給平陽寨的十種人（使用者同意名單，2026-12-22）。"""
    sk = read(MUD / 'daemon/skill/pozhen-arms.c')
    assert 'art_id    = "pozhen-arms"' in sk
    for u in ('"blade"', '"twohanded pike"', '"twohanded axe"', '"secondhand blade"'):
        assert u in sk
    assert (MUD / 'docs/help/pozhen-arms.txt').exists()
    assert (ROOT / 'docs/martial_arts/平陽寨_破陣兵技.md').exists()
    users = {'bandit', 'robber', 'fierce_bandit', 'evil_bandit', 'vanguard', 'axeman', 'lackey',
             'jen_ching_fei', 'kuo_lieh', 'tsao_shou_yi'}
    for f in (P / 'npc').glob('*.c'):
        assert ('PINGYANG_POZHEN(' in read(f)) == (f.stem in users), f.stem


def test_feng_tzu_yen_sky_sect():
    """封子硯：玄天派、會施展玄天劍訣的四種絕招、身法一流，綽號瘋子燕。"""
    t = read(P / 'npc/feng_tzu_yen.c')
    assert 'set("custom_faction", "scholar.sky")' in t
    assert 'set("nickname", "瘋子燕")' in t
    for a in ('hold', 'kee-break', 'gin-break', 'sen-break'):
        assert f'perform sword:{a}' in t
    assert 'longsword")->wield()' in t


def test_deer_three_per_room():
    """有動物的格子一律三隻同種動物（使用者指示，2026-12-22）。"""
    for f in rooms():
        for n in re.findall(r'__DIR__"npc/deer" : (\d+)', read(f)):
            assert n == '3', f.stem


def test_one_letter_per_reset():
    """密函每次軍議堂重置只有一封（使用者指示，2026-12-24）。"""
    r = read(P / 'war_room.c')
    assert 'delete_temp("letter_taken")' in r and 'set_temp("letter_taken", 1)' in r
    d = read(MUD / 'daemon/misc/pingyang_war_d.c')
    assert 'int take_letter(object me, object room)' in d


def test_attack_waves():
    """乙線、丙線攻方分三波進場，每波間隔 30 tick；只和 NPC 交手的照樣移動（使用者指示，2026-12-25）。"""
    d = read(MUD / 'daemon/misc/pingyang_war_d.c')
    assert '#define WAVE_GAP        (30 * TICK)' in d
    assert 'void yi_wave()' in d and 'void bing_wave()' in d
    for msg in ('營門外塵頭又起，平陽寨的第二路人馬殺到了！', '平陽寨帥旗壓陣，公孫一笑親率最後一路人馬殺進武威軍營！',
                '山腳下戰鼓又響，武威軍營的第二路官兵往平陽寨殺上來了！', '武威帥旗上山，宗定遠親率最後一路官兵直撲平陽寨！'):
        assert msg in d
    assert '(line == "yi" && wave < 3)' in d and '(line == "bing" && wave < 3)' in d
    assert 'ob->remove_all_enemy();' in d
