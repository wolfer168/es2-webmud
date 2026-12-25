/*---
description: 野戰技巧（survival，NEW 新版武功寫法）。振武軍營的戰術技能，enable 在「戰術兵法」（strategy）上，
             用 tactic 指令施展兩招：急救（first_aid）、虎襲（charge）。
             在振武校場的五十斤大石 train 練習。設計見 docs/martial_arts/振武_野戰技巧.md。
---*/
#include <ansi.h>
#include "/std/martial_art.h"

inherit "/std/martial_art";

#define FACTION "soldier.ber"
#define TICK_SECS 2             // 1 tick = 2 秒
#define AID_COST 50             // 急救耗神
#define CHARGE_MIN_PCT 20       // 虎襲：精、氣都要在最大值的 20% 以上
#define CHARGE_COST_PCT 5       // 虎襲：精、氣各耗最大值的 5%

private void create()
{
    seteuid(getuid());

    art_id    = "survival";
    art_name  = "野戰技巧";
    art_usage = "strategy";
    art_desc  = "振武軍營的戰場求生之術。傷重時能退下來包紮傷口，"
                + "近身時也能憑一股蠻勁撞亂對手的腳步。";
    art_bonus = 0;

    /* tactic 招式不走一般出手，這裡只放一個占位的招式。 */
    moves = ({
        ([ "name": "蠻力衝撞", "lvl": 0, "attack": 5, "defense": 2, "force": 1, "bonus": 0, "damage_type": "瘀傷",
           "action": "$N低頭沉肩﹐直撞向$n的$l" ]),
    });

    art_entry = 1;

    ma_coef  = 10;
    mm_start = 41;
    mm_minus = 40;
    mm_coef  = 10;

    /* 中文名稱登記到字典：skills 等指令顯示中文（字典沒載到新的 data/chinese.o 時也不會顯示英文）。 */
    if( to_chinese("survival") == "survival" ) CHINESE_D->add_translate("survival", "野戰技巧");
    if( to_chinese("strategy") == "strategy" ) CHINESE_D->add_translate("strategy", "戰術兵法");

    DAEMON_D->register_skill_daemon("survival");
    setup();
}

int valid_enable(string usage) { return usage == "strategy"; }

/* 學習條件：振武軍營、平民入伍的軍人。入伍時由徵兵石給 1 級，之後在五十斤大石 train。 */
int valid_learn(object me)
{
    if( !is_faction(me, FACTION) )
        return notify_fail("你不是振武軍營的軍人﹐這套野戰的本事你學不來。\n");
    if( me->query("soldier/from_fighter") )
        return notify_fail("你不是從平民入伍的﹐這套野戰的本事你學不來。\n");
    return 1;
}

private int check_member(object me)
{
    return is_faction(me, FACTION) && !me->query("soldier/from_fighter");
}

/* 經驗（使用者指示，2026-12-12）：急救、虎襲每次成功施展，野戰技巧與戰術兵法各加一次
 * 基本公式（悟性公式 COMBAT_D->int_formula_exp，同戰鬥中武功與虎賁陣訣的算法）的點數。
 * 這是實際使用得到的經驗，不受大石 train 的上限限制；個人上限照系統規則。 */
private void gain_exp(object me)
{
    me->improve_skill_exact("survival", COMBAT_D->int_formula_exp(me));
    me->improve_skill_exact("strategy", COMBAT_D->int_formula_exp(me));
}

/* 急救：戰鬥中不能用；耗 50 神，自己停頓 1 tick；精 += dex × 戰術兵法等級 / 50，氣 += con × 戰術兵法等級 / 20（使用者指示，2026-12-04）。 */
private int do_first_aid(object me)
{
    int lv, gin, kee;

    if( me->is_fighting() )
        return notify_fail("敵人就在眼前﹐你哪有空閒包紮傷口。\n");
    if( me->query_stat("sen") <= AID_COST )
        return notify_fail("你的神不足﹐沒法靜下心來處理傷口。\n");

    lv  = me->query_skill("strategy", 1);   // 戰術兵法（基本技能）的等級
    gin = me->query_attr("dex") * lv / 50;
    kee = me->query_attr("con") * lv / 20;

    me->consume_stat("sen", AID_COST);
    message_vision(HIY "$N週身傷痕纍纍﹐無奈只好暫時退卻﹐緊急處理自己的傷口。\n" NOR, me, 0, 1);
    if( gin > 0 ) { me->heal_stat("gin", gin); me->supplement_stat("gin", gin); }
    if( kee > 0 ) { me->heal_stat("kee", kee); me->supplement_stat("kee", kee); }
    me->start_busy(1);
    gain_exp(me);
    return 1;
}

/* 虎襲：戰鬥中；精、氣各耗最大值 5%（目前值要在最大值 20% 以上）；必定命中，對手停頓 1 tick；冷卻 1 tick。 */
private int do_charge(object me, object target)
{
    object victim, *foes, *awake;
    int gmax, kmax;

    if( !me->is_fighting() )
        return notify_fail("你必須在戰鬥中才能施展虎襲。\n");
    /* 沒指定目標時，先撞用 charge 指令選定的首要攻擊目標，沒有就從同房間、
     * 正在交手的對手裡隨機挑一個，還醒著的優先（使用者指示，2026-12-25）。 */
    foes = filter(me->query_enemy(), (: objectp($1) && environment($1) == environment($(me)) :));
    if( objectp(target) ) {
        if( member_array(target, foes) == -1 )
            return notify_fail("你並未與這個人交手。\n");
        victim = target;
    } else if( objectp(victim = me->query_charging()) && member_array(victim, foes) >= 0 ) {
        // 首要攻擊目標還在眼前交手，就撞他。
    } else {
        awake = filter(foes, (: living($1) :));
        if( sizeof(awake) ) foes = awake;
        if( !sizeof(foes) )
            return notify_fail("對手不在眼前。\n");
        victim = foes[random(sizeof(foes))];
    }
    if( me->query_temp("survival/cd") > time() )
        return notify_fail("你的氣息尚未平復﹐還撲不出虎襲。\n");

    gmax = me->query_stat_maximum("gin");
    kmax = me->query_stat_maximum("kee");
    if( me->query_stat("gin") * 100 < gmax * CHARGE_MIN_PCT
    ||  me->query_stat("kee") * 100 < kmax * CHARGE_MIN_PCT )
        return notify_fail("你精疲力竭﹐使不出虎襲。\n");

    me->consume_stat("gin", gmax * CHARGE_COST_PCT / 100);
    me->consume_stat("kee", kmax * CHARGE_COST_PCT / 100);
    me->set_temp("survival/cd", time() + TICK_SECS);

    message_vision(HIC "$N低吼一聲﹐沉肩弓背如猛虎撲食般撞向$n。\n" NOR, me, victim, 1);
    message_vision(CYN "$n被這一撞震得氣血翻湧﹐腳步踉蹌著站不穩身形。\n" NOR, me, victim, 1);
    victim->start_busy(1);
    gain_exp(me);
    return 1;
}

/* tactic 指令（cmds/std/tactic.c）呼叫：act 是 first_aid 或 charge。 */
int tactic_action(object me, string act, object target)
{
    if( !check_member(me) )
        return notify_fail("你不是振武軍營的軍人﹐使不出這套野戰技巧。\n");
    switch( act ) {
    case "first_aid": return do_first_aid(me);
    case "charge":    return do_charge(me, target);
    }
    return notify_fail("野戰技巧沒有這個招式。\n");
}
