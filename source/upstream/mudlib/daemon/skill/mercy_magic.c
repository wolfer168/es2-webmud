/*---
description: 大悲咒（mercy magic）。寶蓮寺、天月庵弟子的三選二法門之一（向無慾師太解任務學，任務另做）。
             conjure mercy [on <對象>]：一次恢復對方的精、氣、神與形體，戰鬥中也能連續施展。
             不必另外 enable：用善想禪法或太陰秘法施法時，conjure 會轉到這裡。
             設計見 docs/martial_arts/寶蓮寺_門派設計.md「大悲咒」（使用者定案，2026-12-27）。
---*/
#include <ansi.h>

inherit SKILL;

#define MERCY_COST      30          // 每次耗禪定修養（佛化中減半）

private void create()
{
    seteuid(getuid());
    DAEMON_D->register_skill_daemon("mercy magic");
    setup();
}

/* 大悲咒靠解任務學，師父不直接傳授。 */
int valid_learn(object me)
{
    return notify_fail("大悲咒須得高僧親自點化﹐不是尋常傳授學得來的。\n");
}

/* 學會就能施展（使用者定案：一級即可用）。 */
int query_entry_level() { return 1; }

void skill_completed(object me, string skill)
{
    tell_object(me, HIG "你終於練成了大悲咒。\n" NOR);
}

/* 這門法術認得的法術名稱：善想禪法、太陰秘法的 conjure 遇到不認得的名稱會來問。 */
int handles(string spell) { return spell == "mercy"; }

int knows(object me)
{
    return me->query_skill("mercy magic", 1) > 0 || me->query_learn("mercy magic") > 0;
}

/* 恢復量（使用者定案）：
 * 精、氣、神各＝善想禪要 ÷ 5 ＋ 大悲咒 ÷ 4；形體＝善想禪要 ÷ 20 ＋ 大悲咒 ÷ 10（最少 1）。 */
int mercy_amount(object me, string stat)
{
    int ab = me->query_skill("absorption", 1), sk = me->query_skill("mercy magic", 1), n;

    if( stat == "HP" ) n = ab / 20 + sk / 10;
    else n = ab / 5 + sk / 4;
    return n < 1 ? 1 : n;
}

/* 佛化中禪定消耗減半（使用者定案）。 */
int mercy_cost(object me)
{
    return me->query_condition("fohua") ? MERCY_COST / 2 : MERCY_COST;
}

/* 施法點數：照善想禪法的寫法，慧根與靈性。 */
void magic_gain(object me)
{
    int spi, wis;

    if( !userp(me) ) return;
    spi = me->query_attr("spi");
    wis = me->query_attr("wis");
    if( spi < 1 ) spi = 1;
    if( wis < 1 ) wis = 1;
    me->improve_skill_exact("magic", (random(spi) + 1) * (random(spi) + 1) + random(spi));
    me->improve_skill_exact("mercy magic",
        ((random(wis) + 1) * (random(spi) + 1) + random(spi)) * (random(2) + 1));
}

/* 恢復時也補回受損的上限：上限恢復量＝現在值恢復量的 1/4（至少 1），
 * 先補上限再補現在值，現在值才補得到新的上限。 */
private void restore_stat(object who, string stat, int n)
{
    if( n <= 0 ) return;
    who->heal_stat(stat, n / 4 > 0 ? n / 4 : 1);
    who->supplement_stat(stat, n);
}

int do_mercy(object me, object target)
{
    object env;
    int cost;

    if( !target ) target = me;
    if( !living(target) || !target->is_character() || environment(target) != environment(me) )
        return notify_fail("大悲咒只能施在眼前的活人身上。\n");
    // 比武場裡的人補不到（同善想禪法）。
    env = environment(target);
    if( objectp(env) && function_exists("arena_defeat", env) )
        return notify_fail("擂台上的勝負﹐佛法不便插手。\n");
    cost = mercy_cost(me);
    if( me->query_score("cultivation") < cost )
        return notify_fail("你的禪定修為不足﹐念不動大悲咒。\n");
    me->gain_score("cultivation", -cost);

    foreach(string stat in ({ "gin", "kee", "sen", "HP" }))
        restore_stat(target, stat, mercy_amount(me, stat));

    // 戰鬥中會連續施展，敘述只用一句。
    if( target == me )
        message_vision(HIY "$N單掌當胸低誦大悲咒﹐一圈金光自掌心化開﹐將自己籠在其中。\n" NOR, me);
    else
        message_vision(HIY "$N單掌當胸低誦大悲咒﹐一圈金光自掌心化開﹐落在$n身上。\n" NOR, me, target);
    magic_gain(me);
    return 1;
}

int conjure_magic(object me, string spell, object target)
{
    // 學法任務：無慾師太答應傳授後，還沒學會也能對官道上的嘍囉念大悲咒（使用者定案，2026-12-27）。
    if( spell == "mercy" && !knows(me) && objectp(target)
    &&  me->query("bonze_adv/mercy_magic") == 1 && function_exists("quest_mercy", target) )
        return target->quest_mercy(me);
    if( !knows(me) ) return notify_fail("你還沒學會大悲咒。\n");
    if( spell == "mercy" ) return do_mercy(me, target);
    return notify_fail("指令格式﹕conjure mercy [on <對象>]\n");
}
