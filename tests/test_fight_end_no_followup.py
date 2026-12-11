"""比試分出勝負後，連擊類特效不能再繼續出手（2026-12-11）。

對手在比試中被打到落敗時，feature/char/combat.c 會叫雙方收招（remove_all_enemy），
並排一次 lose_fight。若連擊（例如慈顏除障手的多羅葉掌）還繼續打，每一下都會讓對手
再落敗一次，於是「你贏了這場比試」與護衛的台詞重複洗版。

所以每套有連擊、追擊的武功，在續打前都要確認雙方還在交手（me->is_fighting(對手)）。
"""
import re
from pathlib import Path

SKILL = Path(__file__).resolve().parents[1] / "source/upstream/mudlib/daemon/skill"

CAN_FOLLOW = ["au-chan_sword", "buddha_zarn", "fonxansword", "ice-fire_axe",
              "tiger_array", "chin_staff"]


def _src(name):
    return (SKILL / f"{name}.c").read_text(encoding="utf-8")


def test_can_follow_requires_still_fighting():
    for name in CAN_FOLLOW:
        m = re.search(r"int can_follow\(object me, object (\w+)\)\s*\{(.*?)\}", _src(name), re.S)
        assert m, name
        assert f"me->is_fighting({m.group(1)})" in m.group(2), name


def test_lunmay_combo_loops_stop_when_fight_ends():
    src = _src("advance_lunmay")
    assert src.count("!me->is_fighting(victim)") >= 2
    assert "!me->is_fighting(attacker) ) break;" in _src("lunmay")
