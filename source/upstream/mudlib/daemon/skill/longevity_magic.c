/*---
description: 長生禪法（longevity magic）。寶蓮寺、天月庵弟子的三選二法門之一（向大觀和尚解任務學，任務另做）。
             conjure link on <玩家>：與對方結下連結；conjure balance／renew：恢復自己與連結對象的精氣／神，
             連結的人不在眼前也補得到；conjure peace：止住同一處的打鬥，成功率看慧根。
             不必另外 enable：用善想禪法或太陰秘法施法時，conjure 會轉到這裡。
             設計見 docs/martial_arts/寶蓮寺_門派設計.md「長生禪法」（使用者定案，2026-12-27）。
---*/
#include <ansi.h>

inherit SKILL;

#define HEAL_COST       5           // balance、renew 每次耗禪定修養
#define PEACE_COST      30          // peace 每次耗禪定修養（使用者定案，2026-12-27）
#define LINK_KEY        "longevity/link"

private void create()
{
    seteuid(getuid());
    DAEMON_D->register_skill_daemon("longevity magic");
    setup();
}

/* 長生禪法靠解任務學，師父不直接傳授。 */
int valid_learn(object me)
{
    return notify_fail("長生禪法須得高僧親自點化﹐不是尋常傳授學得來的。\n");
}

int query_entry_level() { return 1; }

void skill_completed(object me, string skill)
{
    tell_object(me, HIG "你終於練成了長生禪法。\n" NOR);
}

/* 善想禪法、太陰秘法的 conjure 遇到不認得的法術名稱會來問。 */
int handles(string spell)
{
    return member_array(spell, ({ "link", "peace", "balance", "renew" })) >= 0;
}

int knows(object me)
{
    return me->query_skill("longevity magic", 1) > 0 || me->query_learn("longevity magic") > 0;
}

/* 施法點數：照善想禪法的寫法，慧根與靈性。連結也給（使用者定案）。 */
void magic_gain(object me)
{
    int spi, wis;

    if( !userp(me) ) return;
    spi = me->query_attr("spi");
    wis = me->query_attr("wis");
    if( spi < 1 ) spi = 1;
    if( wis < 1 ) wis = 1;
    me->improve_skill_exact("magic", (random(spi) + 1) * (random(spi) + 1) + random(spi));
    me->improve_skill_exact("longevity magic",
        ((random(wis) + 1) * (random(spi) + 1) + random(spi)) * (random(2) + 1));
}

private int in_arena(object who)
{
    object env = environment(who);
    return objectp(env) && function_exists("arena_defeat", env) ? 1 : 0;
}

/* 目前連結的人：要還在線上、活著。 */
object query_link(object me)
{
    object who = me->query_temp(LINK_KEY);

    if( !objectp(who) || !interactive(who) || !living(who) ) return 0;
    return who;
}

/* ------------------------------------------------------------------
 * 連結：只能連一位玩家，新的取代舊的；不扣禪定，但一樣給點數（使用者定案）。
 * ------------------------------------------------------------------ */
int do_link(object me, object target)
{
    object old;

    if( !target )
        return notify_fail("你要與誰結下連結﹖\n");
    if( target == me )
        return notify_fail("自己本來就在長生禪法的護持之中。\n");
    if( !userp(target) || !living(target) || environment(target) != environment(me) )
        return notify_fail("長生禪法的連結只能結在眼前的江湖同道身上。\n");

    old = query_link(me);
    if( old == target )
        return notify_fail("你與" + target->name() + "早已心神相連。\n");
    if( objectp(old) )
        tell_object(old, HIG "你心頭微微一空﹐與" + me->name() + "之間的那縷牽繫斷了。\n" NOR);
    me->set_temp(LINK_KEY, target);
    message_vision(HIG "$N合十閉目﹐低聲誦念長生經文﹐一縷清氣悠悠繞上$n眉心﹐隱沒不見。\n" NOR,
        me, target);
    tell_object(target, HIG "你只覺心頭多了一縷暖意﹐彷彿與" + me->name() + "有了牽繫。\n" NOR);
    magic_gain(me);
    return 1;
}

/* ------------------------------------------------------------------
 * 恢復：只補自己與連結的對象，連結的人不在眼前也補得到；擂台上的人補不到。
 * balance：精、氣各＝長生禪法 ＋ 善想禪要 ÷ 4
 * renew：  神＝長生禪法 ＋ 善想禪要 ÷ 8
 * ------------------------------------------------------------------ */
int heal_amount(object me, string spell)
{
    int sk = me->query_skill("longevity magic", 1), ab = me->query_skill("absorption", 1);

    if( spell == "renew" ) return sk + ab / 8;
    return sk + ab / 4;
}

/* 恢復時也補回受損的上限：上限恢復量＝現在值恢復量的 1/4（至少 1），
 * 先補上限再補現在值，現在值才補得到新的上限。 */
private void restore_stat(object who, string stat, int n)
{
    if( n <= 0 ) return;
    who->heal_stat(stat, n / 4 > 0 ? n / 4 : 1);
    who->supplement_stat(stat, n);
}

private void heal_one(object who, string spell, int n)
{
    if( spell == "renew" ) restore_stat(who, "sen", n);
    else {
        restore_stat(who, "gin", n);
        restore_stat(who, "kee", n);
    }
}

int do_heal(object me, string spell, object target)
{
    object link = query_link(me);
    int n;

    if( objectp(target) && target != me && target != link )
        return notify_fail("長生禪法只能護持自己與結下連結的人。\n");
    if( in_arena(me) )
        return notify_fail("擂台上的勝負﹐佛法不便插手。\n");
    if( me->query_score("cultivation") < HEAL_COST )
        return notify_fail("你的禪定修為不足﹐運轉不了長生禪法。\n");
    me->gain_score("cultivation", -HEAL_COST);

    n = heal_amount(me, spell);
    heal_one(me, spell, n);
    if( spell == "renew" )
        message_vision(HIG "$N垂目合十﹐默運長生禪法﹐眉宇間的倦色慢慢褪去。\n" NOR, me);
    else
        message_vision(HIG "$N垂目合十﹐默運長生禪法﹐一口綿長的氣息走遍周身。\n" NOR, me);

    if( objectp(link) && !in_arena(link) ) {
        heal_one(link, spell, n);
        if( environment(link) == environment(me) )
            message_vision(HIG "$n身上也泛起一層淡淡清氣﹐神色跟著舒展開來。\n" NOR, me, link);
        else
            tell_object(link, HIG "你心頭那縷牽繫忽地一暖﹐一股清氣不知從何處而來﹐流遍了全身。\n" NOR);
    }
    magic_gain(me);
    return 1;
}

/* ------------------------------------------------------------------
 * 止鬥：同一處正在打鬥的人全都停手；成功率＝慧根 %。擂台上無效。
 * （舊站只記「機率看慧根」；全場停手，使用者定案 2026-12-27。）
 * ------------------------------------------------------------------ */
int do_peace(object me)
{
    object env = environment(me);
    object *fighters;

    if( !objectp(env) ) return 0;
    if( in_arena(me) )
        return notify_fail("擂台上的勝負﹐佛法不便插手。\n");
    fighters = filter(all_inventory(env), (: living($1) && $1->is_fighting() :));
    if( !sizeof(fighters) )
        return notify_fail("這裡沒有人在動手。\n");
    if( me->query_score("cultivation") < PEACE_COST )
        return notify_fail("你的禪定修為不足﹐運轉不了長生禪法。\n");
    me->gain_score("cultivation", -PEACE_COST);

    message_vision(HIG "$N雙手合十﹐高宣一聲佛號﹐聲音不大﹐卻清清楚楚傳進每個人耳中。\n" NOR, me);
    magic_gain(me);
    if( random(100) >= me->query_attr("wis") ) {
        message_vision("眾人手上略一遲疑﹐隨即又鬥在了一處。\n", me);
        me->set_temp("conjure/failed", 1);
        return 1;
    }
    foreach(object ob in fighters)
        if( objectp(ob) ) ob->remove_all_killer();
    message_vision(HIG "眾人心頭一靜﹐不約而同收住了手。\n" NOR, me);
    return 1;
}

int conjure_magic(object me, string spell, object target)
{
    if( !knows(me) ) return notify_fail("你還沒學會長生禪法。\n");
    switch( spell ) {
    case "link":    return do_link(me, target);
    case "balance":
    case "renew":   return do_heal(me, spell, target);
    case "peace":   return do_peace(me);
    default:
        return notify_fail("指令格式﹕conjure link on <玩家>﹐conjure balance｜renew｜peace\n");
    }
}
