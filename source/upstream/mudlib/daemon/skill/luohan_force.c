/*---
description: 羅漢降魔功（luohan force）。白象寺的內功。
             設計見 docs/martial_arts/白象寺_門派設計.md 第四節（使用者定案，2026-12-23、2026-12-24）。
---*/
// 練成 5 級（累積 10000 點時練成；使用者指示，2026-12-25，原 15 級）。
// 每升一級：精、氣、神上限 +3／+3／+1；武術造詣 等級 × 10，31 級起武學之道 (等級 - 30) × 10。
// 里程碑（各只給一次）：100 級膂力 +1、根骨 +1、精氣神上限各 +20；140 級膂力 +2、根骨 +2、各 +30；
//                       180 級膂力 +2、根骨 +2、各 +50。
// 上限：善想禪要 + 10（佛武雙修，見 wele_cap.h）。
//
// exert：
//   luohan force   運功修練（打坐累積點數）
//   refresh        花 羅漢降魔功 ÷ 8 的氣，回復精 (根骨 + 羅漢降魔功) × (1 + 善想禪要 ÷ 400)
//   recover        花 羅漢降魔功 ÷ 8 的精，回復同量的氣與受損的氣上限
//   luohan-kee     運轉周天：羅漢真氣 +3 道，最多六道；花神 50，自身停頓 1 回合
//   bowl / pagoda / elephant / gate  四式（要先在羅漢陣領悟），每式用 1 道羅漢真氣

#include <ansi.h>
inherit SKILL;

#define WELE_ART_KEY    "luohan force"
#define WELE_ART_NAME   "羅漢降魔功"
#include "/daemon/skill/wele_cap.h"

#define KEE_MARK        "luohan_force/kee"          // 羅漢真氣（道數，存在 temp）
#define KEE_MAX         6
#define KEE_GAIN        3
#define KEE_SEN_COST    50
#define LEARNED         "luohan_force/styles/"      // 已領悟的四式：bowl、pagoda、elephant、gate
#define FREE_STYLE      "luohan_force/free_style"   // NPC 用：不必領悟、不耗羅漢真氣（無念大師，使用者指示 2026-12-24）
#define ELEPHANT_TIME   10                          // 騎象笑獅式：5 回合（一回合 2 秒）

private void create()
{
    seteuid(getuid());
    DAEMON_D->register_skill_daemon("luohan force");
    setup();
}

int valid_enable(string usage)
{
    return usage == "force";
}

int valid_learn(object me)
{
    if( userp(me) && me->query("custom_faction") != "bonze.wele" )
        return notify_fail("你不是白象寺弟子﹐羅漢降魔功的心法你參不透。\n");
    return 1;
}

int query_entry_level() { return 5; }
int query_entry_threshold() { return 10000; }

void skill_completed(object me, string sk)
{
    tell_object(me, HIY "你終於練成了羅漢降魔功。\n" NOR);
}

/* 每級獎勵與里程碑；growth_level 記錄已給過的等級，避免重複發放。 */
private void level_reward(object me, int lv)
{
    int *bonus;

    if( !userp(me) ) return;
    if( me->query("luohan_force/growth_level") >= lv ) return;
    me->set("luohan_force/growth_level", lv);

    me->gain_score("martial art", lv * 10);
    if( lv > 30 ) me->gain_score("martial mastery", (lv - 30) * 10);

    // 每級精、氣、神 +2／+4／+2（使用者指示，2026-12-25）。
    me->advance_stat("gin", 2);
    me->advance_stat("kee", 4);
    me->advance_stat("sen", 2);

    // 里程碑精、氣、神：100 級 20／30／10、140 級 30／50／20、180 級 50／80／30（使用者指示，2026-12-25）。
    switch( lv ) {
    case 100: bonus = ({ 20, 30, 10 }); break;
    case 140: bonus = ({ 30, 50, 20 }); break;
    case 180: bonus = ({ 50, 80, 30 }); break;
    default: return;
    }
    if( me->query("luohan_force/milestone_" + lv) ) return;
    me->set("luohan_force/milestone_" + lv, 1);
    me->set_attr("str", me->query_attr("str", 1) + (lv == 100 ? 1 : 2));
    me->set_attr("con", me->query_attr("con", 1) + (lv == 100 ? 1 : 2));
    me->advance_stat("gin", bonus[0]);
    me->advance_stat("kee", bonus[1]);
    me->advance_stat("sen", bonus[2]);
    tell_object(me, HIY "你的羅漢降魔功又精進了一層﹐周身筋骨隱隱作響。\n"
        "你的膂力增強了。\n"
        "你的根骨也更加堅實了。\n" NOR);
}

void skill_advanced(object me, string sk)
{
    int lv, from, i;

    if( !userp(me) ) return;
    lv = me->query_skill("luohan force", 1);
    from = me->query("luohan_force/growth_level");
    // 練成（5 級）當下給一次的量，精氣神 +2/+4/+2；之後每升一級再給（使用者指示，2026-12-25）。
    if( from < 4 ) from = 4;
    for( i = from + 1; i <= lv; i++ ) level_reward(me, i);
}

/* ------------------------------------------------------------------
 * 修練：每 tick 花氣 2（受損 1）、精 3（受損 1），累積基本內功與羅漢降魔功的點數。
 * ------------------------------------------------------------------ */
int do_exercise(object me)
{
    if( me->query_stat("kee") < 3 || me->query_stat("gin") < 4 ) {
        tell_object(me, "你覺得氣血浮動、精力難繼，已無法再運轉羅漢降魔功。\n");
        return 0;
    }
    me->consume_stat("kee", 2);
    me->damage_stat("kee", 1);
    me->consume_stat("gin", 3);
    me->damage_stat("gin", 1);
    me->improve_restored_force_tick();
    me->improve_skill_exact("luohan force",
        COMBAT_D->int_formula_exp(me) + random(me->query_attr("wis")));
    return 1;
}

int halt_exercise(object me, object owner, object from, string how)
{
    return 1;
}

/* 回復量：(根骨 + 羅漢降魔功) × (1 + 善想禪要 ÷ 400)。 */
int heal_amount(object me)
{
    int sk = me->query_skill("luohan force", 1);
    return (me->query_attr("con") + sk) * (400 + me->query_skill("absorption", 1)) / 400;
}

int do_refresh(object me)
{
    int sk, cost;

    sk = me->query_skill("luohan force", 1);
    if( sk < 1 ) return notify_fail("你的羅漢降魔功尚未練成﹐還無法運氣回精。\n");
    cost = sk / 8;
    if( me->query_stat("kee") <= cost )
        return notify_fail("你的氣不夠﹐無法運起羅漢降魔功回復精神。\n");
    me->consume_stat("kee", cost);
    me->supplement_stat("gin", heal_amount(me));
    message_vision(HIC "$N雙手合十﹐默運羅漢降魔功﹐神色漸漸清朗起來。\n" NOR, me, 0, 1);
    me->start_busy(1);
    return 1;
}

int do_recover(object me)
{
    int sk, cost, amt;

    sk = me->query_skill("luohan force", 1);
    if( sk < 1 ) return notify_fail("你的羅漢降魔功尚未練成﹐還無法運氣調息。\n");
    cost = sk / 8;
    if( me->query_stat("gin") <= cost )
        return notify_fail("你的精不夠﹐無法運起羅漢降魔功調勻氣息。\n");
    me->consume_stat("gin", cost);
    amt = heal_amount(me);
    me->heal_stat("kee", amt);
    me->supplement_stat("kee", amt);
    message_vision(HIC "$N緩緩吐納﹐一股溫厚的真氣行遍周身﹐氣色好了許多。\n" NOR, me, 0, 1);
    me->start_busy(1);
    return 1;
}

/* ------------------------------------------------------------------
 * 羅漢真氣與四式
 * ------------------------------------------------------------------ */
int query_kee(object me) { return me->query_temp(KEE_MARK); }

int do_luohan_kee(object me)
{
    if( me->query_skill("luohan force", 1) < 1 )
        return notify_fail("你的羅漢降魔功尚未練成。\n");
    if( me->query_temp(KEE_MARK) >= KEE_MAX )
        return notify_fail("你體內的羅漢真氣已然充盈﹐無須再運轉周天。\n");
    if( me->query_stat("sen") <= KEE_SEN_COST )
        return notify_fail("你心神耗損過甚﹐運轉不了周天。\n");
    me->consume_stat("sen", KEE_SEN_COST);
    me->set_temp(KEE_MARK, (query_kee(me) + KEE_GAIN) > KEE_MAX ? KEE_MAX : query_kee(me) + KEE_GAIN);
    message_vision(HIY "$N盤膝合十﹐真氣在周身緩緩運轉一周﹐臉上隱隱泛起一層寶光。\n" NOR, me, 0, 1);
    me->start_busy(1);
    return 1;
}

/* 四式共用的檢查：領悟過、等級夠、有真氣、在戰鬥中。傳回對手名單，不能施展時傳回 0。 */
private mixed style_ready(object me, string style, string name, int need)
{
    object *enemies;

    if( !me->query(FREE_STYLE) && !me->query(LEARNED + style) )
        return notify_fail("你還沒有領悟" + name + "。\n");
    if( me->query_skill("luohan force", 1) < need )
        return notify_fail("你的羅漢降魔功火候未到﹐還施展不了" + name + "。\n");
    if( me->skill_mapped("force") != "luohan force" )
        return notify_fail("你得先以羅漢降魔功為內功﹐才施展得出" + name + "。\n");
    if( !me->query(FREE_STYLE) && query_kee(me) < 1 )
        return notify_fail("你體內的羅漢真氣已然用盡﹐須得先運轉周天。\n");
    enemies = filter(me->query_enemy(), (: objectp($1) && environment($1) == environment($2) :), me);
    if( !sizeof(enemies) ) return notify_fail("你並未與人交手。\n");
    return enemies;
}

private void use_kee(object me)
{
    if( me->query(FREE_STYLE) ) return;
    me->add_temp(KEE_MARK, -1);
}

/* 舉缽伏虎式：所有對手受神的傷害 (羅漢降魔功 + 善想禪要) ÷ 7，最多 60。 */
int do_bowl(object me)
{
    object *enemies;
    int dmg;

    if( !arrayp(enemies = style_ready(me, "bowl", "舉缽伏虎式", 60)) ) return 0;
    use_kee(me);
    dmg = (me->query_skill("luohan force", 1) + me->query_skill("absorption", 1)) / 7;
    if( dmg > 60 ) dmg = 60;
    message_vision(HIY "$N單拳一舉﹐「舉缽伏虎式」真氣奔騰聲若虎嘯﹐四周眾人只覺心神一陣搖盪。\n" NOR, me, 0, 1);
    foreach( object ob in enemies ) {
        if( !objectp(ob) ) continue;
        ob->consume_stat("sen", dmg, me);
        if( objectp(ob) ) me->kill_ob(ob);
    }
    me->start_busy(1);
    return 1;
}

/* 托塔過江式：所有對手受氣的傷害 (羅漢降魔功 + 善想禪要) ÷ 3；有機會停頓 1 回合；已停頓的對手無效。 */
int do_pagoda(object me)
{
    object *enemies;
    int sk, dmg;

    if( !arrayp(enemies = style_ready(me, "pagoda", "托塔過江式", 100)) ) return 0;
    use_kee(me);
    sk = me->query_skill("luohan force", 1);
    dmg = (sk + me->query_skill("absorption", 1)) / 3;
    message_vision(HIY "$N雙掌一拍一合﹐使出「托塔過江式」﹐一股剛猛的純陽真氣橫掃八方。\n" NOR, me, 0, 1);
    foreach( object ob in enemies ) {
        if( !objectp(ob) ) continue;
        if( ob->is_busy() ) {
            message_vision("這股真氣衝到$n身上﹐卻像撞進一團死水﹐毫無作用。\n", me, ob, 1);
            continue;
        }
        ob->receive_damage(dmg, me, me);
        if( !objectp(ob) ) continue;
        if( random(sk + ob->query_attr("con") * 5) >= ob->query_attr("con") * 5 ) {
            message_vision(CYN "$n被這股真氣撞得氣息一窒﹐一時之間竟動彈不得！\n" NOR, me, ob, 1);
            ob->start_busy(1);
        }
    }
    me->start_busy(1);
    return 1;
}

void remove_elephant(object me, int atk, int itm)
{
    if( !objectp(me) || !me->query_temp("luohan_force/elephant") ) return;
    me->add_temp("apply/attack", -atk);
    me->add_temp("apply/intimidate", -itm);
    me->delete_temp("luohan_force/elephant");
    tell_object(me, "你丹田裡蓄著的那口真氣慢慢散了開去。\n");
}

/* 騎象笑獅式：接下來 5 回合攻擊能力值 + 技能 ÷ 2、攻勢等級 + 技能 ÷ 4。 */
int do_elephant(object me)
{
    int sk, atk, itm;

    if( me->query_temp("luohan_force/elephant") )
        return notify_fail("你正蓄著騎象笑獅式的真氣。\n");
    if( !arrayp(style_ready(me, "elephant", "騎象笑獅式", 120)) ) return 0;
    use_kee(me);
    sk = me->query_skill("luohan force", 1);
    atk = sk / 2;
    itm = sk / 4;
    me->add_temp("apply/attack", atk);
    me->add_temp("apply/intimidate", itm);
    me->set_temp("luohan_force/elephant", 1);
    message_vision(HIY "$N大喝一聲「騎象笑獅式」﹐氣沉丹田﹐周身骨節格格輕響。\n" NOR, me, 0, 1);
    call_out("remove_elephant", ELEPHANT_TIME, me, atk, itm);
    return 1;
}

/* 歡喜看門式：脫離戰鬥；對手停頓 1 回合。 */
int do_gate(object me)
{
    object *enemies;

    if( !arrayp(enemies = style_ready(me, "gate", "歡喜看門式", 140)) ) return 0;
    use_kee(me);
    message_vision(HIY "$N哈哈一笑﹐「歡喜看門式」袍袖一捲揚起漫天飛砂﹐等塵埃落定已不見人影。\n" NOR, me, 0, 1);
    me->remove_all_killer();
    foreach( object ob in enemies ) {
        if( !objectp(ob) ) continue;
        ob->remove_killer(me);
        ob->start_busy(1);
    }
    me->set_temp("pending/hidden", 1 + random(me->query_skill("luohan force", 1)));
    return 1;
}

varargs int exert_function(object me, string func, object target)
{
    switch( func ) {
    case "luohan force":
    case "luohan-force":
        if( me->is_fighting() ) return notify_fail("你正在跟人交手﹐靜不下心來運功。\n");
        message_vision(HIY "$N盤膝坐定﹐雙手結印﹐依照羅漢降魔功的心法運轉內息。\n" NOR, me, 0, 1);
        me->start_busy((: do_exercise, me :), (: halt_exercise, me :));
        return 1;
    case "refresh":     return do_refresh(me);
    case "recover":     return do_recover(me);
    case "luohan-kee":
    case "luohan kee":  return do_luohan_kee(me);
    case "bowl":        return do_bowl(me);
    case "pagoda":      return do_pagoda(me);
    case "elephant":    return do_elephant(me);
    case "gate":        return do_gate(me);
    default:
        return notify_fail("羅漢降魔功沒有這種功能。\n");
    }
}

/* 羅漢陣：擊退成對的兩尊銅羅漢後領悟一式（d/wele/maze 呼叫）。只有白象寺弟子領悟得到。 */
int learn_style(object me, string style)
{
    mapping name = ([ "bowl": "舉缽伏虎式", "pagoda": "托塔過江式",
                      "elephant": "騎象笑獅式", "gate": "歡喜看門式" ]);

    if( !userp(me) || undefinedp(name[style]) ) return 0;
    if( me->query("custom_faction") != "bonze.wele" ) return 0;
    if( me->query(LEARNED + style) ) return 0;
    me->set(LEARNED + style, 1);
    tell_object(me, HIY "你看著兩尊銅羅漢收勢的架子﹐心中豁然開朗﹐領悟了羅漢降魔功的「" + name[style] + "」。\n" NOR);
    return 1;
}

/* NPC 不經過一級一級的修練，由 /daemon/misc/npc_power.c 依內功等級一次算出
 * 玩家練到同一級應得的精、氣、神上限（隨機的部分取平均）。傳回 ({ 精, 氣, 神 })。 */
int *npc_stat_bonus(int lv)
{
    int n = lv - 4, gin, kee, sen;   // 5 級起每級：精 +2、氣 +4、神 +2，另有三個里程碑

    if( n < 1 ) return ({ 0, 0, 0 });
    gin = n * 2;
    kee = n * 4;
    sen = n * 2;
    if( lv >= 100 ) { gin += 20; kee += 30; sen += 10; }
    if( lv >= 140 ) { gin += 30; kee += 50; sen += 20; }
    if( lv >= 180 ) { gin += 50; kee += 80; sen += 30; }
    return ({ gin, kee, sen });
}
