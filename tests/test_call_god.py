import re
from pathlib import Path

# 引神篇（call-god）：上清觀神術咒術，僅供 NPC 使用（使用者定案，2026-12-11；docs/martial_arts/上清觀_引神篇.md）。
ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'


def read(p):
    return re.sub(r'\x1b\[[0-9;]*m', '', (MUD / p).read_text(encoding='utf-8'))


def test_six_chapters():
    s = read('daemon/skill/call-god.c')
    assert 'register_skill_daemon("call-god")' in s
    assert '({ "hungry", "beast", "hell", "ashura", "bodhisattva", "buddha" })' in s
    assert '#define SPELL_LEVEL ({ 0, 20, 40, 60, 80, 100 })' in s
    assert '#define SPELL_PCT   ({ 10, 15, 30, 35, 60, 75 })' in s
    assert '#define SPELL_STAT  ({ "sen", "kee", "gin", "kee", "kee", "kee" })' in s
    assert '#define SPELL_DELAY ({ 1, 1, 2, 2, 2, 3 })' in s
    assert '#define COST_SEN    ({ 10, 10, 20, 30, 50, 75 })' in s
    assert 'if( rank >= 4 ) dmg = dmg * (90 + random(21)) / 100;' in s
    # 只扣上限，不吃抗性
    assert 'target->damage_stat(st, dmg, me);' in s
    assert 'armor_vs' not in s
    assert 'valid_learn' not in s   # 不收徒


def test_npcs_use_call_god():
    m = read('d/chin/npc/taoist_master.c')
    assert 'set_level(70);' in m and 'set_power("S");' in m
    assert 'map_skill("spells", "call-god");' in m and 'set_skill("call-god", 200);' in m
    t = read('d/chin/npc/sonchin_taoist.c')
    assert 'map_skill("spells", "call-god");' in t and 'set_skill("call-god", 90);' in t


def test_help_file():
    h = read('docs/help/call-god.txt')
    assert h.startswith('◎ 引神篇（call-god）')
    for spell in ('hungry', 'beast', 'hell', 'ashura', 'bodhisattva', 'buddha'):
        assert 'cast ' + spell in h
