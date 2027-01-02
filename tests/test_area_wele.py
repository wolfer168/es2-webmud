"""白象寺（d/wele/）：武威官道岔口往西南、兆隱縣境內的和尚門派 bonze.wele。

設計與使用者決定見 docs/martial_arts/白象寺_門派設計.md，區域說明見 docs/AREA_WELE.md。
"""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'
W = MUD / 'd' / 'wele'
OPP = {'north': 'south', 'south': 'north', 'east': 'west', 'west': 'east', 'northeast': 'southwest',
       'southwest': 'northeast', 'northwest': 'southeast', 'southeast': 'northwest', 'up': 'down', 'down': 'up'}
SKILLS = ['luohan_force', 'buddha_hands', 'chi-yung_blaze_blade', 'anima_staff', 'chi-yung_steps']


def read(p):
    return p.read_text(encoding='utf-8')


def rooms():
    return sorted(W.glob('*.c'))


def maze_rooms():
    return [p for p in sorted((W / 'maze').glob('*.c')) if p.stem != 'entry']


def exits(path):
    m = re.search(r'set\("exits", \(\[(.*?)\]\)\);', read(path), re.S)
    out = {}
    for d, rel, ab in re.findall(r'"([a-z]+)" : (?:__DIR__"([^"]+)"|"(/[^"]+)")', m.group(1) if m else ''):
        out[d] = rel or ab
    return out


def long_of(path):
    return re.search(r'@LONG\n(.*?)\nLONG', read(path), re.S).group(1)


def test_room_count_and_link_from_wuwei():
    # 寺外官道與寺內 22 間＋藏經塔底，羅漢陣 18 間石室（加上官道岔口共 42 間）
    assert len(rooms()) == 23
    assert len(maze_rooms()) == 18
    r8 = read(MUD / 'd/wuwei/road8.c')
    assert '"southwest" : "/d/wele/road_s1"' in r8
    assert '南方的兆隱縣' in r8
    assert exits(W / 'road_s1.c')['northeast'] == '/d/wuwei/road8'


def test_exits_are_two_way():
    for p in rooms():
        if p.stem == 'tower':
            continue
        for d, to in exits(p).items():
            # 方丈室只能從小涼亭 enter 竹林進去（房間指令），out 是單向回去
            if to.startswith('/') or (p.stem, d) == ('abbot', 'out') or to.startswith('maze/'):
                continue
            back = exits((W / to).with_suffix('.c'))
            assert back.get(OPP[d]) == p.stem, (p.stem, d, to)
    for p in maze_rooms():
        for d, to in exits(p).items():
            if to.startswith('/'):
                continue
            back = exits(W / 'maze' / (to + '.c'))
            assert back.get(OPP[d]) == p.stem, (p.stem, d, to)


def test_tower_and_maze_ends():
    # 藏經塔底大家共用、不能打鬥，只有 leave 回大雄寶殿
    tower = read(W / 'tower.c')
    assert exits(W / 'tower.c') == {'leave': 'hall'}
    assert 'set("no_fight", 1)' in tower
    assert exits(W / 'maze/jingzuo.c')['up'] == '/d/wele/backyard'
    assert exits(W / 'maze/chensi.c')['east'] == '/d/wele/tower'
    assert exits(W / 'backyard.c')['down'] == 'maze/entry'
    # 羅漢陣裡不能施法、不能吃喝
    maze = read(W / 'maze/maze.h')
    assert 'set("no_magic", 1)' in maze
    assert 'add_action("do_no_food", ({ "eat", "drink" }))' in maze


def test_room_text_rules():
    for p in rooms() + maze_rooms():
        s = long_of(p)
        assert not re.search(r'\([a-z ]+\)', s), p.stem
        assert '級' not in s, p.stem
    for p in rooms():
        for t in re.findall(r'set\("detail/[^"]+", "([^"]*)"\)', read(p)):
            for m in re.finditer(r'\(([a-z]+(?: [^)]+)?)\)', t):
                assert t[m.start() - 1] == ' ', (p.stem, t)


def test_ids_english():
    for p in list((W / 'npc').rglob('*.c')) + list((W / 'obj').glob('*.c')):
        for m in re.finditer(r'set_name\("[^"]*", \(\{([^}]*)\}\)', read(p)):
            for i in re.findall(r'"([^"]*)"', m.group(1)):
                assert re.fullmatch(r'[a-z][a-z \-]*', i), (p.name, i)


def test_master_and_quest_npcs():
    abbot = read(W / 'npc/abbot_wu_nian.c')
    assert 'set("no_slave", 1)' in abbot
    assert 'accept_apprentice' in abbot
    assert '"headless"' in abbot and '"yaksa"' in abbot and '"ashura"' in abbot
    assert not (MUD / 'custom/legacy_npc/abbot_wu_nian.c').exists()
    assert '/custom/legacy_npc/abbot_wu_nian /d/wele/npc/abbot_wu_nian' in read(MUD / 'adm/etc/moved_paths')


def test_skills_and_help():
    for s in SKILLS:
        assert (MUD / 'daemon/skill' / (s + '.c')).exists(), s
        h = read(MUD / 'docs/help' / (s + '.txt'))
        assert h.startswith('\x1b[1;33m') and '◎' not in h, s
    faction = read(MUD / 'docs/help/bonze.wele.txt')
    for s in SKILLS:
        assert 'help ' + s.replace('_', ' ') in faction, s
    chinese = read(MUD / 'data/chinese.o')
    for k, v in {'luohan force': '羅漢降魔功', 'buddha hands': '千葉掌法', 'chi-yung blaze blade': '杞庸火焰刀',
                 'anima staff': '區冥杖法', 'chi-yung steps': '杞庸步法'}.items():
        assert f'"{k}":"{v}"' in chinese, k


def test_learn_messages_one_sentence():
    for s in SKILLS:
        for msg in re.findall(r'"(你終於練成了[^"]*)"', read(MUD / 'daemon/skill' / (s + '.c'))):
            assert re.fullmatch(r'你終於練成了[^。﹐，]+。(\\n)?', msg), (s, msg)


def test_nuhmu_open_to_all_monks():
    """怒目低眉開放給各寺和尚、惡徒調弱（使用者同意，2026-12-29）。"""
    abbot = read(W / 'npc/abbot_wu_nian.c')
    assert 'if( me->query_class() == "monk" ) call_out("check_quest", 1, me);' in abbot
    assert 'if( me->query("custom_faction") != FACTION ) return 1;' in abbot   # 別寺沒有本門武功的限制
    assert 'void guest_hint_line(object me, int i)' in abbot
    robber = read(W / 'npc/robber.c')
    assert 'set_level(30);' in robber and 'set_power("C");' in robber
