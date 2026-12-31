"""巫師看的傷害值（使用者指示，2026-12-30；2026-12-31 改版）。

- 只有出手或挨打的巫師看得到。
- 一般出招：傷害值接在狀態敘述前方同一行，並寫傷害種類與實際扣掉的精氣神、形體，
  例如「【勾魂鬼：物理傷 氣 15/0 點、形體 10 點】( 勾魂鬼已經… )」。
- 巫師被打也看得到。
- 中毒發作也報損傷值。
"""
from pathlib import Path

MUD = Path(__file__).resolve().parents[1] / "source/upstream/mudlib"


def _src(rel):
    return (MUD / rel).read_text(encoding="utf-8")


def _body(src, head):
    body = src[src.index(head):]
    return body[:body.index("\n}\n")]


def test_only_wizards_involved_can_see():
    body = _body(_src("adm/daemons/combatd.c"), "object *damage_viewers(object attacker, object victim)\n{")
    # 出手的巫師與挨打的巫師（巫師被打也要看得到）
    assert "userp(attacker) && wizardp(attacker)" in body
    assert "userp(victim) && wizardp(victim)" in body
    line = _body(_src("adm/daemons/combatd.c"), "void report_damage_line(object attacker, object victim, string body)\n{")
    assert "tell_object(w," in line and "message_vision" not in line


def test_tag_format_has_kind_and_stats():
    src = _src("adm/daemons/combatd.c")
    assert '"【%s：%s】"' in src
    for name in ('"精"', '"氣"', '"神"', '"形體"'):
        assert name in src
    assert '"物理傷"' in src and '"法術傷"' in src and '"毒傷 "' in src
    # 「氣 7/0 點」：目前值扣掉的量/上限扣掉的量（使用者指示，2026-12-31）
    assert '"/" + eff' in src
    assert "（受傷 " not in src


def test_fight_puts_damage_before_status_on_same_line():
    src = _src("adm/daemons/combatd.c")
    fight = src[src.index("\nfight (object me"):]
    hold = fight.index('me->set_temp("damage_report_hold", 1);')
    snap = fight.index("dmg = stat_snapshot(victim);")
    hit = fight.index("weapon->inflict_damage(strength, victim)")
    release = fight.index('me->delete_temp("damage_report_hold");')
    shown = fight.index("message_vision( msg, me, victim, 1);")
    status = fight.index("report_status(victim, 0, damage_tags(me, victim, dmg))")
    alone = fight.index("report_damage_line(me, victim, dmg);")
    assert hold < snap < hit < release < shown < status < alone
    # 狀態敘述：有標籤的巫師看到「標籤＋狀態」，其他人只看到狀態。
    rs = _body(src, "void send_status(object ob, string msg, mapping tags)\n{")
    assert "tags[w] + other" in rs
    assert "({ ob }) + ws" in rs


def test_other_damage_is_reported_by_receive_damage():
    src = _src("feature/char/combat.c")
    rd = _body(src, "receive_damage (int damage, object from, object attacker)\n{")
    assert 'attacker->query_temp("damage_report_hold")' in rd
    assert "COMBAT_D->stat_snapshot(this_object())" in rd
    assert "COMBAT_D->queue_damage_report(attacker, this_object(), before, r);" in rd
    # 特效、法術的傷害值也盡量接在技能自己報的狀態敘述前方。
    c = _src("adm/daemons/combatd.c")
    assert "if( !mapp(tags) ) tags = take_damage_tags(ob);" in c
    assert 'call_out("flush_damage_report", 0, victim);' in c


def test_poison_reports_loss():
    for rel in ("custom/condition/weapon_poison.c",
                "daemon/condition/blue_venom.c",
                "daemon/condition/poison.c"):
        src = _src(rel)
        assert "COMBAT_D->stat_snapshot(me);" in src, rel
        assert "COMBAT_D->report_poison(me, " in src, rel
        assert src.index("COMBAT_D->stat_snapshot(me);") < src.index("COMBAT_D->report_poison(me, ")


def test_combo_hits_put_damage_before_their_own_status_lines():
    # 連擊特攻（silent、brief）先打完幾下、再由武功一行一行報狀態：
    # 每一下的傷害值依序排隊，報狀態時取最前面一筆接在同一行（使用者指示，2026-12-31）。
    src = _src("adm/daemons/combatd.c")
    fight = src[src.index("\nfight (object me"):]
    assert '(action["silent"] || action["brief"])' in fight
    assert "queue_hit(victim, damage >= 0 ? damage_tags(me, victim, dmg) : ([]));" in fight
    line = _body(src, "void show_status_line(object ob, int ratio)\n{")
    assert 'query_temp("wiz_hit_queue")' in line and "send_status(ob, status_msg(ratio), tags);" in line
    assert 'call_out("flush_hit_queue", 0, victim);' in src
    assert "COMBAT_D->show_status_line(ob, ratio);" in _src("std/martial_art.c")
    assert "COMBAT_D->show_status_line(opponent, r);" in _src("daemon/skill/ksanmando.c")


def test_each_wizard_can_turn_it_off():
    """damage on|off：各自開關，預設開啟（使用者指示，2026-12-31）。"""
    body = _body(_src("adm/daemons/combatd.c"), "object *damage_viewers(object attacker, object victim)\n{")
    assert '!attacker->query("option/HIDE_DAMAGE")' in body
    assert '!victim->query("option/HIDE_DAMAGE")' in body
    cmd = _src("cmds/wiz/damage.c")
    assert "SECURED_WIZARD_COMMAND;" in cmd
    assert 'me->set("option/HIDE_DAMAGE", 1);' in cmd
    assert 'me->delete("option/HIDE_DAMAGE");' in cmd
    # 只打 damage：顯示目前狀態，不切換
    assert "傷害值顯示目前是關閉的。" in cmd and "傷害值顯示目前是開啟的。" in cmd
    assert '!me->query("option/HIDE_DAMAGE")' not in cmd
