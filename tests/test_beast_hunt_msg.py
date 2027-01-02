"""野獸的記仇敘述（CLAUDE.md「野獸的記仇敘述」，使用者指示 2027-01-02）。"""
from pathlib import Path
import re

MUD = Path(__file__).resolve().parents[1] / 'source' / 'upstream' / 'mudlib'
NAMED = ['chin/npc/fire_elephant', 'chin/npc/ghost_toad', 'chin/npc/huge_monkey', 'chin/npc/nightmare_tiger',
         'chin/npc/old_ox', 'longan/npc/black_dragon', 'luocheng/npc/yonghe', 'mengjia/npc/white_tiger',
         'xueshan/npc/python', 'shuiyue/npc/leopard', 'sanyan/npc/cave_beast']


def test_combatd_uses_beast_messages():
    s = (MUD / 'adm/daemons/combatd.c').read_text(encoding='utf-8')
    assert 'catch_hunt_msg[random(sizeof(catch_hunt_msg))], me, obj' not in s
    assert s.count('message_vision( hunt_msg(me), me, obj);') == 3
    block = s[s.index('string *beast_hunt_msg'):s.index('string hunt_msg(object me)')]
    assert len(re.findall(r'HIW "', block)) == 3 and '﹕' not in block and '毛' not in block


def test_named_beasts_have_own_line():
    for f in NAMED:
        s = (MUD / 'd' / (f + '.c')).read_text(encoding='utf-8')
        m = re.search(r'set\("hunt_msg", "([^"]+)"\)', s)
        assert m and m.group(1).startswith('$N') and '$n' in m.group(1), f
        assert '認出' not in m.group(1) and '毛' not in m.group(1), f
        assert 'set_race("beast")' in s, f
