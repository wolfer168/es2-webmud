/*---
description: 迷羅香法（incense magic）。寶蓮寺、天月庵弟子的三選二法門之一（向無想禪師解任務學，任務另做）。
             迷羅香（d/swaylan/temple/npc/obj/incense.c）禪定修養一萬以上才點得起來；學過迷羅香法的人點的是進階香，
             另有祝禱可得迷羅香法的點數。點香本身不給點數。
             設計見 docs/martial_arts/寶蓮寺_門派設計.md「迷羅香」（使用者定案，2026-12-26）。
---*/
#include <ansi.h>

inherit SKILL;

#define TICK_SECONDS    2
#define PULSE_TICKS     3           // 每 3 tick 恢復一次
#define BASE_HEAL       5           // 基礎恢復量（精、氣、神各 5）
#define ADV_COST        180         // 進階點香耗禪定修養（舊站 180）
#define LIGHT_MIN       10000       // 點香條件：禪定修養至少要有這麼多（等於只有和尚點得起來）
#define FATIGUE_LEVEL   140         // 迷羅香法到這個火候起，恢復時兼解疲勞

private void create()
{
    seteuid(getuid());
    DAEMON_D->register_skill_daemon("incense magic");
    setup();
}

void skill_completed(object me, string skill)
{
    tell_object(me, HIG "你終於練成了迷羅香法。\n" NOR);
}

/* 迷羅香法靠解任務學，師父不直接傳授。 */
int valid_learn(object me)
{
    return notify_fail("迷羅香法須得高僧親自點化﹐不是尋常傳授學得來的。\n");
}

/* ------------------------------------------------------------------
 * 祝禱文：像打坐的心經一樣一段段出現，念完一遍再從頭來過（第 8 段接回第 1 段）。
 * 照使用者提供的香讚文體，用天朝神話（金烏、銀蟾、天靈穹氤、侮天鬼封於混沌界）重寫，使用者選定（2026-12-26）。
 * 同一炷香可以反覆祝禱，沒有回合上限（使用者定案，2026-12-26）。
 * ------------------------------------------------------------------ */
string *PRAYER = ({
    "迷羅香起。水嵐生雲。",
    "金烏銀蟾悉回照。日月護香林。",
    "一念精誠。穹氤應此心。",
    "慈悲真香。焚入九重天。",
    "弟子合掌。供在寶蓮前。",
    "煙雲所及。濁氣盡消散。",
    "願鎮侮天。永封混沌界。",
    "天朝萬民。安然免災厄。",
});

/* 祝禱文給別的物件用（迷羅香法學法任務的心香，d/swaylan/temple/npc/obj/heart_incense.c）。 */
int prayer_size() { return sizeof(PRAYER); }
string prayer_line(int i) { return PRAYER[i % sizeof(PRAYER)]; }

/* 每回合耗神：和讀書相同，10 - (1～慧根/7 隨機)。 */
int prayer_cost(object me)
{
    int d = me->query_attr("wis") / 7;
    if( d < 1 ) d = 1;
    return 10 - (1 + random(d));
}

/* 祝禱點數：讀書的悟性公式改成慧根（慧根 × random(慧根)），另寫一份，不動讀書共用的程式。 */
int prayer_gain(object me)
{
    int wis = me->query_attr("wis");
    return wis * random(wis);
}

private int knows(object me)
{
    return me->query_skill("incense magic", 1) > 0 || me->query_learn("incense magic") > 0;
}

private void end_prayer(object me)
{
    me->delete_temp("incense_prayer");
    me->delete_temp("incense_prayer_round");
    message_vision("$N祝禱已畢﹐緩緩睜開雙眼。\n", me);
}

int do_prayer(object me)
{
    object ob = me->query_temp("incense_prayer");
    int round, cost;

    if( !objectp(ob) || environment(ob) != me || ob->query("burning") ) {
        end_prayer(me);
        return 0;
    }
    cost = prayer_cost(me);
    if( me->query_stat("sen") < cost ) {
        end_prayer(me);
        return 0;
    }
    me->consume_stat("sen", cost);

    round = me->add_temp("incense_prayer_round", 1);
    tell_object(me, GRN + PRAYER[(round - 1) % sizeof(PRAYER)] + "\n" NOR);
    me->improve_skill_exact("incense magic", prayer_gain(me));
    return 1;
}

int halt_prayer(object me, object who, string how)
{
    end_prayer(me);
    return 1;
}

int start_prayer(object me, object ob)
{
    if( !knows(me) )
        return notify_fail("你不曾修習迷羅香法﹐不知該如何祝禱。\n");
    if( ob->query("burning") )
        return notify_fail("香已點燃﹐祝禱須在點香之前。\n");
    if( environment(ob) != me )
        return notify_fail("你得先把迷羅香捧在手上。\n");
    if( me->is_fighting() )
        return notify_fail("刀光劍影之中﹐如何靜得下心來祝禱？\n");
    if( me->is_busy() )
        return notify_fail("你正忙著別的事﹐靜不下心來。\n");
    if( me->query_stat("sen") < 10 )
        return notify_fail("你心神太過疲憊﹐一時靜不下來祝禱。\n");

    me->set_temp("incense_prayer", ob);
    me->set_temp("incense_prayer_round", 0);
    message_vision("$N手捧一炷迷羅香﹐垂目合十﹐低聲祝禱起來。\n", me);
    me->start_busy((: do_prayer, me :), (: halt_prayer, me :));
    return 1;
}

/* ------------------------------------------------------------------
 * 點香
 * 每次恢復精、氣、神各：5 + 點香者善想禪要 ÷ 25 + 迷羅香法 ÷ 10（使用者定案，2026-12-26）。
 * 點香條件：禪定修養一萬以上，所以實際上只有和尚點得起來（使用者定案，2026-12-26）。
 * 沒學過迷羅香法的人點一般香，不扣禪定，只有基礎量與善想禪要加成。
 * 學過迷羅香法的人點的是進階香：每炷耗禪定修養 180，另加迷羅香法加成與解疲勞。
 * 迷羅香法 140 起：每次恢復兼解疲勞，140～159 解 2、160～179 解 3、180～199 解 4、200 解 5。
 * ------------------------------------------------------------------ */
int fatigue_relief(int sk)
{
    if( sk < FATIGUE_LEVEL ) return 0;
    if( sk >= 200 ) return 5;
    return 2 + (sk - FATIGUE_LEVEL) / 20;
}

private object burning_incense(object env)
{
    foreach(object ob in all_inventory(env))
        if( ob->query("burning") ) return ob;
    return 0;
}

int light_incense(object me, object ob)
{
    object env = environment(me);
    int heal, sk, advanced;

    if( environment(ob) != me )
        return notify_fail("你得先把迷羅香拿在手上。\n");
    if( ob->query("burning") )
        return notify_fail("這炷香已經點著了。\n");
    if( !objectp(env) ) return 0;
    if( function_exists("arena_defeat", env) )
        return notify_fail("擂台之上﹐不是焚香的地方。\n");
    if( me->is_fighting() )
        return notify_fail("你還是先應付眼前的敵人吧﹗\n");
    if( me->is_busy() )
        return notify_fail("你正忙著別的事。\n");
    if( burning_incense(env) )
        return notify_fail("這裡已經供著一炷迷羅香了。\n");

    heal = BASE_HEAL + me->query_skill("absorption", 1) / 25;
    if( me->query_score("cultivation") < LIGHT_MIN )
        return notify_fail("你的禪定修為不足﹐點不起這炷迷羅香。\n");
    sk = me->query_skill("incense magic", 1);
    if( sk > 0 ) advanced = 1;

    if( !ob->move(env) ) return 0;
    if( advanced ) {
        me->gain_score("cultivation", -ADV_COST);
        heal += sk / 10;
    }
    ob->start_burning(heal, advanced ? fatigue_relief(sk) : 0,
        8 + random(3), PULSE_TICKS * TICK_SECONDS);
    message_vision("$N點燃一炷迷羅香﹐供在地上﹐一縷青煙裊裊升起。\n", me);
    return 1;
}

/* 恢復時也補回受損的上限：上限恢復量＝現在值恢復量的 1/4（至少 1），
 * 先補上限再補現在值，現在值才補得到新的上限。 */
private void restore_stat(object who, string stat, int n)
{
    if( n <= 0 ) return;
    who->heal_stat(stat, n / 4 > 0 ? n / 4 : 1);
    who->supplement_stat(stat, n);
}

/* 每次恢復：房間裡的玩家都補，NPC 不補。 */
void incense_pulse(object ob, int heal, int relief)
{
    object env = environment(ob);
    int f;

    if( !objectp(env) ) return;
    foreach(object who in all_inventory(env)) {
        if( !userp(who) || !living(who) ) continue;
        restore_stat(who, "gin", heal);
        restore_stat(who, "kee", heal);
        restore_stat(who, "sen", heal);
        if( relief > 0 ) {
            f = who->query_stat("fatigue") - relief;
            who->set_stat_current("fatigue", f < 0 ? 0 : f);
        }
        tell_object(who, HIG "迷羅香的清煙在四周緩緩散開﹐你只覺心神一寬﹐疲乏漸消。\n" NOR);
    }
}
