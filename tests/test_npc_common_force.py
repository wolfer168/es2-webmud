"""沒門派 NPC 的通用內功，與 NPC 內功精氣神（使用者指示，2027-01-02）。"""
from pathlib import Path
import re

MUD = Path(__file__).resolve().parents[1] / 'source' / 'upstream' / 'mudlib'


def read(p):
    return (MUD / p).read_text(encoding='utf-8')


def test_common_forces_per_class():
    want = {'rough-force': (3, 3, 0), 'wildfox-force': (4, 2, 0),
            'nurture-force': (2, 2, 2), 'focus-force': (1, 2, 3)}
    for sk, (g, k, s) in want.items():
        src = read(f'daemon/skill/{sk}.c')
        assert f'#define FORCE_ID    "{sk}"' in src
        assert f'#define GIN_PER     {g}' in src and f'#define KEE_PER     {k}' in src and f'#define SEN_PER     {s}' in src
        assert '#include "npc_common_force.h"' in src
    t = read('daemon/misc/npc_skill.c')
    table = t[t.index('private mapping common_force = (['):]
    table = dict(re.findall(r'"(\w+)":\s*"([\w-]+)"', table[:table.index(']);')]))
    assert table == {'fighter': 'rough-force', 'thief': 'wildfox-force', 'scholar': 'nurture-force',
                     'monk': 'nurture-force', 'alchemist': 'focus-force', 'taoist': 'focus-force'}


def test_players_cannot_learn():
    assert 'return notify_fail(' in read('daemon/skill/npc_common_force.h').split('int valid_learn')[1][:120]


def test_force_bonus_hooks():
    assert 'NPC_POWER_D->apply_force_bonus(ob);' in read('daemon/misc/npc_skill.c')
    p = read('daemon/misc/npc_power.c')
    assert 'ob->set_temp("npc_power/manual_stat", copy(manual_stat));' in p
    assert '({ "berserk", "powerblow", "heavy_parry" })' in p
    for f in ('hainmay_force', 'tiger_force', 'tidy_force', 'celestial_force', 'fonxan_force', 'huge_force',
              'flurry_force', 'sky_force', 'myst-force', 'longyeforce', 'lightswift', 'dao_force', 'sun_force',
              'polar-silkworm_force', 'nine-dragon_force', 'luohan_force', 'berserk', 'powerblow', 'heavy_parry'):
        assert 'int *npc_stat_bonus(int lv)' in read(f'daemon/skill/{f}.c'), f


def test_chinese_names():
    s = read('data/chinese.o')
    for k, v in (('rough-force', '草莽心法'), ('wildfox-force', '野狐心訣'),
                 ('nurture-force', '養氣訣'), ('focus-force', '凝神訣')):
        assert '"%s":"%s"' % (k, v) in s
