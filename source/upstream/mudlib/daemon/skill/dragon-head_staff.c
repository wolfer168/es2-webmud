/*---
description: 龍頭杖法（NEW 新版武功寫法）。龍安龍府龍騰的家傳杖法，可用在單手杖與雙握杖；
             特殊能力「九轉龍吟」：一杖一杖攢起龍勢，攢滿九轉一次橫掃全場。
             設計見 docs/martial_arts/龍安_三套武功.md。
---*/
#include <ansi.h>
#include "/std/martial_art.h"

inherit "/std/martial_art";

#define SKILL_ID     "dragon-head staff"
#define LEARN_BASE   40     // 學習條件：杖法＋雙握杖法合計超過這個數（舊站）
#define TURN_MAX     9      // 九轉
#define EXTRA_MAX    50     // 一杖多積一轉的機率，練滿時 50%
#define SWEEP_PCT    150    // 龍騰九天：每個對手一記 150% 的重擊
#define TURN         "dragon_head/turn"
#define TURN_WEAPON  "dragon_head/weapon"
#define TURN_TIME    "dragon_head/time"
#define TURN_KEEP    10     // 超過這麼多秒沒出杖（離開戰鬥），龍勢就散

mapping *staff_moves = ({
    ([ "name": "龍首點睛", "attack": 6, "defense": 3, "force": 1, "bonus": 5, "damage_type": "瘀傷",
       "action": "$N一招「龍首點睛」﹐$w的龍頭杖首倏地探出﹐逕點$n的$l" ]),
    ([ "name": "捲湖", "attack": 5, "defense": 3, "force": 2, "bonus": 10, "damage_type": "瘀傷",
       "action": "$N擰腰把$w貼地一兜﹐使出「捲湖」﹐杖影翻湧著掃向$n的$l" ]),
    ([ "name": "潛淵", "attack": 7, "defense": 2, "force": 1, "bonus": 5, "damage_type": "瘀傷",
       "action": "$N身形一沉﹐$w自肘底無聲戳出﹐這一式「潛淵」直取$n的$l" ]),
    ([ "name": "騰雲", "attack": 4, "defense": 1, "force": 2, "bonus": 20, "damage_type": "瘀傷",
       "action": "$N杖尾在地上一撐﹐借勢騰身而起﹐「騰雲」自半空砸向$n的$l" ]),
    ([ "name": "鎖江", "attack": 5, "defense": 5, "force": 1, "bonus": 5, "damage_type": "瘀傷",
       "action": "$N雙手橫握$w往下一壓﹐「鎖江」封住來路﹐杖頭順勢挑向$n的$l" ]),
    ([ "name": "龍吟", "attack": 4, "defense": 2, "force": 2, "bonus": 15, "damage_type": "瘀傷",
       "action": "$N掄起$w猛地頓地﹐嗡的一聲杖身長鳴﹐「龍吟」未歇已掃向$n的$l" ]),
});

/* 龍騰九天的一擊（不進招式表，只在九轉攢滿時用）。 */
mapping sweep_move = ([ "name": "龍騰九天", "attack": 6, "defense": 0, "force": 3, "bonus": 0,
    "damage_type": "瘀傷",
    "action": "$N的$w挾著九轉龍勢橫捲而至﹐「龍騰九天」掃向$n的$l" ]);

private void create()
{
    seteuid(getuid());

    art_id    = SKILL_ID;
    art_name  = "龍頭杖法";
    art_usage = "staff";
    art_desc  = "龍安龍府的家傳杖法，杖首如龍首，招招帶著龍的意象；"
                + "一杖一杖攢起龍勢，攢足九轉時杖影如龍，橫掃四周。";
    art_bonus = 0;
    art_name_color = HIY;
    moves = staff_moves;

    art_entry        = 20;
    art_entry_reward = 1;
    art_entry_msg    = "你終於練成了龍頭杖法。\n";

    ma_coef  = 10;
    mm_start = 41;
    mm_minus = 40;
    mm_coef  = 10;

    DAEMON_D->register_skill_daemon(SKILL_ID);
    setup();
}

int valid_enable(string usage)
{
    return usage == "staff" || usage == "twohanded staff";
}

/* 學習條件（舊站）：杖法＋雙握杖法合計超過 40。 */
int valid_learn(object me)
{
    if( me->query_skill("staff", 1) + me->query_skill("twohanded staff", 1) <= LEARN_BASE )
        return notify_fail("你的杖法根基尚淺﹐還接不住這套杖法。\n");
    return 1;
}

/* 龍勢散去：換了兵器、離開戰鬥。 */
private void clear_turn(object me)
{
    me->delete_temp(TURN);
    me->delete_temp(TURN_WEAPON);
    me->delete_temp(TURN_TIME);
}

/* 龍騰九天：對場上每個對手各掃一記，之後龍勢歸零。 */
private int dragon_sweep(object me, object weapon)
{
    object *enemies, *targets = ({}), ob, env;

    env = environment(me);
    enemies = me->query_enemy();
    if( arrayp(enemies) )
        foreach(ob in enemies)
            if( objectp(ob) && environment(ob) == env && living(ob) ) targets += ({ ob });
    if( !sizeof(targets) ) return 0;    // 場上沒有對手（例如比試剛結束），龍勢留著
    clear_turn(me);
    message_vision("\n" HIY "$N把" + (weapon ? weapon->name() : "杖") + HIY
        "往地上一頓﹐九轉龍勢一齊傾瀉﹐杖影如一條黑龍捲過全場！\n\n" NOR, me);
    foreach(ob in targets) {
        if( !objectp(me) || !living(me) ) return 1;
        if( !objectp(ob) || environment(ob) != env || !living(ob) ) continue;
        special_hit(me, ob, weapon, sweep_move, SWEEP_PCT, 100, HIT_NO_PARRY);
    }
    return 1;
}

void attack_using(object me, object opponent, object weapon)
{
    mapping m;
    int damage, turn, add;

    if( !opponent ) return;
    if( !objectp(weapon) ) weapon = 0;

    /* 換了兵器、或離開戰鬥好一陣子，之前攢的龍勢就散了。 */
    if( me->query_temp(TURN_WEAPON) != weapon
    ||  time() - me->query_temp(TURN_TIME) > TURN_KEEP ) clear_turn(me);
    me->set_temp(TURN_TIME, time());

    turn = me->query_temp(TURN);
    if( turn >= TURN_MAX && dragon_sweep(me, weapon) ) return;

    m = pick_move(me);
    damage = COMBAT_D->fight(me, opponent, SKILL_ID, make_action(m, 100), weapon);
    if( !objectp(me) || !living(me) || damage <= 0 || turn >= TURN_MAX ) return;

    /* 九轉龍吟：打中一杖積一轉，練得越深越常多積一轉；打空不積。 */
    add = 1;
    if( random(100) < scaled_chance(me, EXTRA_MAX) ) add++;
    turn += add;
    if( turn > TURN_MAX ) turn = TURN_MAX;
    me->set_temp(TURN, turn);
    me->set_temp(TURN_WEAPON, weapon);
    if( turn >= TURN_MAX )
        message_vision(HIY "$N手中" + (weapon ? weapon->name() : "杖") + HIY
            "的龍首高高昂起﹐杖身嗡鳴不絕﹐九轉龍勢已然攢足﹗\n" NOR, me);
    else if( turn / 3 != (turn - add) / 3 )
        message_vision(YEL "$N手中" + (weapon ? weapon->name() : "杖") + YEL
            "的龍首微微一昂﹐杖身嗡嗡作響﹐龍勢又盛了一分。\n" NOR, me);
}

void skill_advanced(object me, string skill)
{
    int lv;

    ::skill_advanced(me, skill);
    if( !userp(me) ) return;
    lv = me->query_skill(SKILL_ID, 1);

    /* 練成時膂力 +1，100 級根骨 +1；各只給一次。 */
    if( lv >= 20 && !me->query("martial_art/dragon-head staff/bonus_20") ) {
        me->set("martial_art/dragon-head staff/bonus_20", 1);
        me->set_attr("str", me->query_attr("str", 1) + 1);
        tell_object(me, HIY "你的膂力提高了。\n" NOR);
    }
    if( lv >= 100 && !me->query("martial_art/dragon-head staff/bonus_100") ) {
        me->set("martial_art/dragon-head staff/bonus_100", 1);
        me->set_attr("con", me->query_attr("con", 1) + 1);
        tell_object(me, HIY "你的根骨提高了。\n" NOR);
    }
}
