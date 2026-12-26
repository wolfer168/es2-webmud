/*---
description: 太陰秘法（moon magic）。天月庵（bonze.moon）本門法術，enable 在法術（magic）上，以 conjure 施展「太陰四破」：
             first-break（破妄：法術能力值、咒術能力）、second-break（破怯：攻擊能力值、攻勢等級）、
             third-break（破昧：警覺性、行動力）三道加持可以施在自己或別人身上；
             fourth-break（破邪）是一招佛法屬性傷害，打在對手的氣上，不受防禦與抗性抵抗。
             四破沒有等級門檻，學了就能施放（使用者定案，2026-12-26：不然練不上去）。
             設計見 docs/martial_arts/天月庵_門派設計.md（使用者定案，2026-12-26）。
---*/
#include <ansi.h>

inherit SKILL;

#define FACTION         "bonze.moon"
#define BLESS_COST      30          // 一、二、三破：每次耗禪定修養 30
#define STRIKE_SEN      10          // 四破：不耗禪定修養，每次耗神 10（使用者定案，2026-12-26）
#define TICK_SECONDS    2

string type() { return "magic"; }
int valid_enable(string usage) { return usage == "magic"; }

private void create()
{
    seteuid(getuid());
    DAEMON_D->register_skill_daemon("moon magic");
    setup();
}

int valid_learn(object me)
{
    if( userp(me) && me->query("custom_faction") != FACTION )
        return notify_fail("你不是天月庵弟子﹐參不透太陰秘法的法門。\n");
    return 1;
}

/* 練成 5 級（使用者定案，2026-12-26）。 */
int query_entry_level() { return 5; }

void skill_completed(object me, string skill)
{
    tell_object(me, HIY "你練成了「太陰秘法」﹗\n" NOR);
}

/* 練成後每升一級：精 +1、氣 +1、神 +4（使用者定案，2026-12-26）。
 * 練成（5 級）當下也給一次；growth_level 記錄已給過的等級，避免重複發放。 */
void skill_advanced(object me, string skill)
{
    int lv, from, i;

    if( !userp(me) ) return;
    lv = me->query_skill("moon magic", 1);
    from = me->query("moon_magic/growth_level");
    if( from < 4 ) from = 4;
    for( i = from + 1; i <= lv; i++ ) {
        me->advance_stat("gin", 1);
        me->advance_stat("kee", 1);
        me->advance_stat("sen", 4);
    }
    if( lv > from ) me->set("moon_magic/growth_level", lv);
}

/* 施法點數（照善想禪法的寫法）：
 * 基本法術：((random(靈性)+1) × (random(靈性)+1) + random(靈性)) × (random(層級)+1)
 * 太陰秘法：((random(慧根)+1) × (random(靈性)+1) + random(靈性)) × (random(層級)+1)
 * 層級：一、二、三破 1，四破 2。 */
void magic_gain(object me, int tier)
{
    int spi, wis;

    if( !userp(me) ) return;
    spi = me->query_attr("spi");
    wis = me->query_attr("wis");
    if( spi < 1 ) spi = 1;
    if( wis < 1 ) wis = 1;
    me->improve_skill_exact("magic",
        ((random(spi) + 1) * (random(spi) + 1) + random(spi)) * (random(tier) + 1));
    me->improve_skill_exact("moon magic",
        ((random(wis) + 1) * (random(spi) + 1) + random(spi)) * (random(tier) + 1));
}

/* ------------------------------------------------------------------
 * 數值（使用者定案，2026-12-26）
 * 法術能力值＝靈性 × 悟性 ÷ 10 ＋ 神 ÷ 32 ＋ 裝備（query_ability("magic")），
 * 一律用加持前的數值：身上一破加的法術能力值要扣掉，四破不會因為一破而變強。
 * ------------------------------------------------------------------ */
int base_magic(object me)
{
    mapping b = me->query_condition("moon_break1");
    int m = me->query_ability("magic");

    if( mapp(b) ) m -= b["amount"];
    return m < 0 ? 0 : m;
}

/* 一、二破的加成；三破是它的兩倍。 */
int bless_amount(object me)
{
    return me->query_skill("moon magic", 1) / 3 + base_magic(me) / 12 + me->query_attr("wis") / 4;
}

/* 四破的傷害上限：法術能力值 × 太陰秘法 ÷ 450。 */
int strike_max(object me)
{
    int n = base_magic(me) * me->query_skill("moon magic", 1) / 450;
    return n < 1 ? 1 : n;
}

/* ------------------------------------------------------------------
 * 一、二、三破：加持（記在 condition moon_break1～3 裡，見 daemon/condition/moon_break.c）
 * ------------------------------------------------------------------ */
mapping BLESS = ([
    "first-break":  ({ "moon_break1", "$n只覺靈台澄澈﹐心中雜念盡去" }),
    "second-break": ({ "moon_break2", "$n只覺胸中一股豪氣升起﹐手上也沉穩了幾分" }),
    "third-break":  ({ "moon_break3", "$n只覺耳目一清﹐腳下也輕快了許多" }),
]);

int do_bless(object me, string spell, object target)
{
    int sk, amount;
    string cnd;

    if( !target ) target = me;
    if( !living(target) || !target->is_character() || environment(target) != environment(me) )
        return notify_fail("太陰秘法只能施在活人身上。\n");
    sk = me->query_skill("moon magic", 1);
    if( me->query_score("cultivation") < BLESS_COST )
        return notify_fail("你的禪定修為不足﹐催不動太陰秘法。\n");
    me->gain_score("cultivation", -BLESS_COST);

    cnd = BLESS[spell][0];
    amount = bless_amount(me);
    if( cnd == "moon_break3" ) amount *= 2;
    if( amount < 1 ) amount = 1;

    if( target == me )
        message_vision(HIC "$N雙手合十﹐低聲誦念太陰心訣﹐一縷清輝落在自己眉心。\n" NOR, me);
    else
        message_vision(HIC "$N雙手合十﹐低聲誦念太陰心訣﹐一縷清輝落在$n眉心。\n" NOR, me, target);
    message_vision(HIC + (target == me ? replace_string(BLESS[spell][1], "$n", "$N")
        : BLESS[spell][1]) + "。\n" NOR, me, target);

    // 同一破只有一層：重施就以新的數值、新的時間取代（set_condition 會先撤掉舊的）。
    target->set_condition(cnd, ([
        "amount": amount,
        "until":  time() + (sk > 0 ? sk : 1) * TICK_SECONDS,
        "serial": time() * 1000 + random(1000),
    ]));
    magic_gain(me, 1);
    return 1;
}

/* ------------------------------------------------------------------
 * 四破「破邪」：佛法屬性傷害，直接打在氣上，不看防禦與各屬性抗性。
 * 出手的規矩照 cast 的攻擊咒文（cmds/std/cast.c）：禁止戰鬥的房間不能用；
 * 不在戰鬥中出手視同下 kill；已經在比試中就維持比試。
 * ------------------------------------------------------------------ */
void start_kill(object me, object obj)
{
    me->kill_ob(obj);
    if( obj->is_fighting(me) && obj->is_killing(me) ) return;
    if( userp(obj) ) {
        obj->fight_ob(me);
        tell_object(obj, HIR "如果你要和" + me->name()
            + "性命相搏，請你也對這個人下一次 kill 指令。\n" NOR);
    } else {
        if( function_exists("accept_kill", obj)
        &&  !obj->is_killing(me)
        &&  obj->accept_kill(me) )
            return;
        if( !obj->is_killing(me) ) obj->kill_ob(me);
        else if( !obj->is_fighting(me) ) obj->fight_ob(me);
    }
}

int do_strike(object me, object target)
{
    int dmg;

    if( !objectp(target) && sizeof(me->query_enemy()) ) target = me->query_enemy()[0];
    if( !objectp(target) || target == me )
        return notify_fail("破邪要對著敵人施展。\n");
    if( !living(target) || !target->is_character() || environment(target) != environment(me) )
        return notify_fail("這裡沒有這個對手。\n");
    if( environment(me)->query("no_fight") )
        return notify_fail("這裡禁止戰鬥。\n");
    if( me->query_stat("sen") < STRIKE_SEN )
        return notify_fail("你心神不濟﹐催不動太陰秘法。\n");
    if( me->query_stat_current("kee") <= 0 )
        return notify_fail("你氣力已盡，沒有餘力再施展法術。\n");
    if( target->query_stat_maximum("kee") > 0 && target->query_stat_current("kee") <= 0
    &&  !me->is_killing(target) && !target->is_killing(me) )
        return notify_fail(target->name() + "已經落敗，無力再戰了。\n");
    if( !me->is_fighting(target) ) {
        if( wizardp(target) || target->query("no_fight") ) return notify_fail("不行。\n");
        if( userp(target) && !interactive(target) ) return notify_fail("這人現在不在線上。\n");
        me->set_temp("pending/hidden", 0);
        start_kill(me, target);
    }

    me->consume_stat("sen", STRIKE_SEN);
    dmg = 1 + random(strike_max(me));
    message_vision(HIW "$N雙掌一合一分﹐一道冷冽的月華直射$n的胸口。\n" NOR, me, target);
    message_vision(HIW "$n被月華透體而過﹐身子劇震﹐臉色登時慘白。\n" NOR, me, target);
    target->receive_damage(dmg, me, me);
    if( objectp(target) ) COMBAT_D->report_status(target);
    magic_gain(me, 2);
    return 1;
}

/* 和尚進階法門（大悲咒、長生禪法）不另外 enable：用本門法術施法時，認不得的法術名稱轉過去。 */
string *ADV_MAGIC = ({ "mercy magic", "longevity magic" });

int conjure_adv(object me, string spell, object target)
{
    foreach(string sk in ADV_MAGIC)
        if( SKILL_D(sk)->handles(spell) ) return SKILL_D(sk)->conjure_magic(me, spell, target);
    return -1;
}

int conjure_magic(object me, string spell, object target)
{
    int r;

    if( !me->query_skill("moon magic", 1) && !me->query_learn("moon magic") )
        return notify_fail("你還沒學會太陰秘法。\n");
    // 不擋未練成：還沒練成也能施法，靠施法累積點數練上去（使用者定案，2026-12-26）。
    // conjure 把法術名稱的空白換成底線；兩種寫法都認。
    spell = replace_string(spell, "_", "-");
    switch( spell ) {
    case "first-break":
    case "second-break":
    case "third-break":  return do_bless(me, spell, target);
    case "fourth-break": return do_strike(me, target);
    default:
        if( (r = conjure_adv(me, spell, target)) >= 0 ) return r;
        return notify_fail("指令格式﹕conjure first-break｜second-break｜third-break [on <對象>]﹐"
            "conjure fourth-break [on <敵人>]\n");
    }
}
