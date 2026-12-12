import re
from pathlib import Path

# 施咒前先檢查施展得出來（符紙、神、火候等）才視同下 kill；
# 施展不出來就不構成出手，不會進入戰鬥（使用者指示，2026-12-12）。
ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'
ATTACK_ARTS = ('taoism_of_purify', 'taoism_of_darkness', 'taoism_of_nature',
               'taoism-spells', 'virtual_sword', 'call-god')


def test_cast_checks_before_kill():
    s = (MUD / 'cmds/std/cast.c').read_text(encoding='utf-8')
    check = s.index('art->can_cast(me, spl, target)')
    assert check < s.index('start_kill(me, target);')


def test_attack_arts_have_can_cast():
    for name in ATTACK_ARTS:
        s = (MUD / 'daemon/skill' / (name + '.c')).read_text(encoding='utf-8')
        assert 'varargs int can_cast(object me, string spell, object target)' in s, name
        body = s[s.index('varargs int cast_spell('):]
        assert 'if( !can_cast(me, spell, target) ) return 0;' in body, name
        # 消耗（扣神、用符）都在 can_cast 之後
        pre = s[:s.index('varargs int cast_spell(')]
        can = pre[pre.index('varargs int can_cast('):]
        assert 'consume_stat' not in can and 'add_amount' not in can, name
