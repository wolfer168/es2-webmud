"""比試落敗只判定一次（2026-12-11）。

比試中一判落敗就收招，勝負等這一回合打完才宣告：同一回合剩下的招式照打照顯示，
但不再判定落敗；宣告之後不在交手中，任何招式都不再出手（2026-12-12 補充）。
由戰鬥系統統一處理，不靠每套武功各自檢查。
"""
from pathlib import Path

MUD = Path(__file__).resolve().parents[1] / "source/upstream/mudlib"


def _src(rel):
    return (MUD / rel).read_text(encoding="utf-8")


def test_lose_fight_only_while_still_fighting():
    src = _src("feature/char/combat.c")
    block = src[src.index("if(\t!kill_mode"):src.index('call_out("settle_lose_fight"')]
    assert "(!objectp(attacker) || is_fighting(attacker))" in block


def test_combatd_fight_stops_after_fight_ended():
    src = _src("adm/daemons/combatd.c")
    body = src[src.index("fight (object me, object victim"):]
    guard = '!victim->query_temp("fight_lose_pending") ) return 0;'
    assert guard in body
    assert body.index(guard) < body.index('me->set_combat_message(action["action"]);')


def test_lose_declared_after_round_with_stats_fixed():
    src = _src("feature/char/combat.c")
    assert 'set_temp("fight_lose_pending", 1);' in src
    settle = src[src.index("settle_lose_fight (object attacker)"):]
    settle = settle[:settle.index("\n}\n")]
    assert 'delete_temp("fight_lose_pending");' in settle
    assert "lose_fight(attacker);" in settle
    assert "set_stat_current(st, 0)" in settle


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


def test_pending_loser_takes_no_further_stat_loss():
    src = _src("feature/char/combat.c")
    body = src[src.index("receive_damage (int damage, object from, object attacker)"):]
    guard = 'if( !kill_mode && query_temp("fight_lose_pending") ) return damage;'
    assert guard in body
    assert body.index(guard) < body.index('consume_stat("kee", damage, attacker);')


def test_winner_keeps_fighting_others():
    src = _src("obj/user.c")
    body = src[src.index("void win_fight(object opponent)"):]
    body = body[:body.index("\n}\n")]
    assert "remove_all_enemy();" not in body.replace("remove_all_enemy()）", "")
