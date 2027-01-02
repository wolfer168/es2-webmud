import re
from pathlib import Path

# 青邪封鬼戰事與青邪宮後院（docs/AREA_CHIN_WAR.md，使用者定案 2027-01-02、2027-01-03）。
ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'
CHIN = MUD / 'd' / 'chin'
GARDEN = CHIN / 'garden'
WAR_D = (MUD / 'daemon/misc/chin_war_d.c').read_text(encoding='utf-8')
BACK = {'north': 'south', 'south': 'north', 'east': 'west', 'west': 'east',
        'northwest': 'southeast', 'southeast': 'northwest', 'northeast': 'southwest', 'southwest': 'northeast',
        'enter': 'leave', 'leave': 'enter', 'near': 'back', 'back': 'near'}


def exits(p):
    s = p.read_text(encoding='utf-8')
    m = re.search(r'set\("exits", \(\[(.*?)\]\)\);', s, re.S)
    return dict(re.findall(r'"(\w+)"\s*:\s*__DIR__"(\w+)"', m.group(1))) if m else {}


def test_garden_exits_are_two_way():
    rooms = {p.stem for p in GARDEN.glob('*.c')}
    assert len(rooms) == 17
    for p in GARDEN.glob('*.c'):
        for d, to in exits(p).items():
            assert to in rooms, (p.stem, d, to)
            assert exits(GARDEN / f'{to}.c').get(BACK[d]) == p.stem, (p.stem, d, to)


def test_main_route_from_bronze_path_to_altar():
    # 使用者畫的主線：銅人道之後 n,n,n,w,nw,n,n,w 到祭壇。
    room = 'bronze_path'
    for d in ['north', 'north', 'north', 'west', 'northwest', 'north', 'north', 'west']:
        room = exits(GARDEN / f'{room}.c')[d]
    assert room == 'altar'


def test_gate_links_n22_and_path():
    n22 = (CHIN / 'n22.c').read_text(encoding='utf-8')
    assert '"north" : "/d/chin/garden/path"' in n22 or '"north": "/d/chin/garden/path"' in n22
    assert '你必須先把石門打開﹗' in n22
    path = (GARDEN / 'path.c').read_text(encoding='utf-8')
    assert '"/d/chin/n22"' in path and 'wind_power_blade' in path


def test_spawn_rooms_exist():
    for f, room in re.findall(r'\(\{ "(\w+)", "(\w+)" \}\)', WAR_D):
        assert (CHIN / 'npc' / f'{f}.c').exists(), f
        assert (CHIN / f'{room}.c').exists(), room
    soldiers = dict(re.findall(r'"(\w+)": (\d+)', WAR_D[WAR_D.index('#define SOLDIERS'):].split('\n')[0]))
    assert sum(int(n) for n in soldiers.values()) == 20
    for room in soldiers:
        assert (CHIN / f'{room}.c').exists(), room
    assert len(re.findall(r'"white_ghost", "\w+"', WAR_D)) == 8


def test_merits_follow_user_decision():
    want = {'tiger_ghost': 500, 'ghost_four': 200, 'corpse_ghost': 250, 'heal_ghost': 1000, 'naro_ghost': 250,
            'white_ghost_leader': 300, 'owl_ghost': 250, 'hag_ghost': 300, 'uduo_ghost': 300,
            'spine_ghost': 200, 'shadow_ghost': 500, 'kuei_chieh': 1500, 'hell_soldier': 10}
    for f, merit in want.items():
        s = (CHIN / 'npc' / f'{f}.c').read_text(encoding='utf-8')
        m = re.search(r'war_ghost_setup\(\w+, (\d+),', s)
        assert m and int(m.group(1)) == merit, f
    # 太蠻馱：依倒下順序 10、20 … 80。
    assert 'query_white_down()' in (CHIN / 'npc/white_ghost.c').read_text(encoding='utf-8')


def test_ghosts_cannot_be_captured():
    h = (CHIN / 'npc/chin_war_ghost.h').read_text(encoding='utf-8')
    assert 'set("no_capture", 1);' in h and 'set("no_slave", 1);' in h
    s = (CHIN / 'npc/war_soul.c').read_text(encoding='utf-8')
    assert 'set("no_capture", 1);' in s


def test_war_log_event_name():
    s = (MUD / 'daemon/misc/war_log_d.c').read_text(encoding='utf-8')
    assert '"chin": "青邪封鬼"' in s
