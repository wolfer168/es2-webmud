"""比試落敗只判定一次（2026-12-11）。

比試中一判落敗就收招；之後雙方不在交手中，連擊剩下的招式不出手、不再判定落敗，
也不顯示體力狀態。由戰鬥系統統一處理，不靠每套武功各自檢查。
"""
from pathlib import Path

MUD = Path(__file__).resolve().parents[1] / "source/upstream/mudlib"


def _src(rel):
    return (MUD / rel).read_text(encoding="utf-8")


def test_lose_fight_only_while_still_fighting():
    src = _src("feature/char/combat.c")
    block = src[src.index("if(\t!kill_mode"):src.index('call_out("lose_fight"')]
    assert "(!objectp(attacker) || is_fighting(attacker))" in block


def test_combatd_fight_stops_after_fight_ended():
    src = _src("adm/daemons/combatd.c")
    body = src[src.index("fight (object me, object victim"):]
    guard = "if( !me->is_fighting(victim) && !me->is_killing(victim) ) return 0;"
    assert guard in body
    assert body.index(guard) < body.index('me->set_combat_message(action["action"]);')


def test_show_status_silent_after_fight_ended():
    src = _src("std/martial_art.c")
    body = src[src.index("void show_status(object ob, int ratio)"):]
    body = body[:body.index("}")]
    assert "ob->is_fighting() || ob->is_killing()" in body
