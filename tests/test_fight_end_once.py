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


def test_engine_skips_status_only_for_blocked_hits():
    src = _src("std/martial_art.c")
    hit = src[src.index("varargs int special_hit("):]
    hit = hit[:hit.index("return COMBAT_D->fight")]
    assert "!me->is_fighting(victim) && !me->is_killing(victim)" in hit
    assert "blocked_victim = victim;" in hit
    ratio = src[src.index("int kee_ratio(object ob)"):]
    assert "if( ob == blocked_victim ) return -1;" in ratio[:ratio.index("}")]


def test_burn_goes_out_when_fight_ends():
    src = _src("daemon/skill/taoism-spells.c")
    tick = src[src.index("void burn_tick(object target)"):]
    tick = tick[:tick.index("say_burn(target,")]
    assert "!by->is_fighting(target) && !by->is_killing(target)" in tick
    assert 'target->delete_temp("taoism/burn");' in tick
