// recruit_stone.c -- 五十斤大石（原徵兵石）, an immovable prop at 魯熙年's post that lets a
// qualifying commoner or fighter "enlist" to become a soldier. Once a
// character has left "commoner" for any class, that choice is permanent
// (see the origin-class check below) -- so this is also the one place that
// currently needs to enforce "no re-converting" at all, since no other
// class-conversion path exists in the mudlib yet.
#include <ansi.h>

inherit ITEM;

void create()
{
    set_name("五十斤大石", ({"recruit stone", "recruitstone", "recruit", "stone", "rock"}));
    set("no_get", "這塊大石深植地下，任你怎麼使力也搬不動它。\n");
    set("long", "一塊五十斤重的大石，是振武軍營新兵登記 (enlist) 的地方，也是軍士平日舉重練力的器具，可在此練習 (train) 野戰的本事。\n");
    set_weight(999999);
    setup();
}

void init()
{
    add_action("do_enlist", "enlist");
    add_action("do_train", "train");
}

// 野戰技巧練到這一級為止（使用者定案，2026-12-01）。
#define TRAIN_CAP 60

private int train_cost(object me)
{
    int divisor = me->query_attr("wis") / 7;

    if( divisor < 1 ) divisor = 1;
    return 10 - (1 + random(divisor));
}

private int train_capped(object me)
{
    return me->query_skill("survival", 1) >= TRAIN_CAP;
}

int halt_train(object me, object from, string how)
{
    message_vision("$N喘著大氣放下大石，甩了甩痠麻的手臂。\n", me);
    return 1;
}

int train_step(object me)
{
    int cost, intellect, gain;

    if( !me || environment(me) != environment(this_object()) ) return 0;
    cost = train_cost(me);
    if( train_capped(me) || me->query_stat("sen") < cost ) {
        halt_train(me, 0, 0);
        return 0;
    }
    me->consume_stat("sen", cost);
    intellect = me->query_attr("int");
    // 和讀書相同：悟性 × random(悟性)；累積點數最多到升上限那一級所需的點數。
    // 野戰技巧要 enable 在基本技能戰術兵法（strategy）上，基本技能一起累積同樣的點數。
    gain = intellect * random(intellect);
    foreach(string sk in ({ "survival", "strategy" })) {
        if( me->query_learn(sk) < me->skill_threshold(sk, TRAIN_CAP) )
            me->improve_skill_exact(sk, gain, me->skill_threshold(sk, TRAIN_CAP));
        else
            me->improve_skill_exact(sk, 1);
    }
    if( train_capped(me) ) {
        halt_train(me, 0, 0);
        return 0;
    }
    return 1;
}

int do_train(string arg)
{
    object me = this_player();

    if( !me || environment(me) != environment(this_object()) ) return 0;
    if( me->is_busy() ) return notify_fail("你正忙著其他事呢！\n");
    if( me->is_fighting() ) return notify_fail("你還是先應付眼前的敵人吧！\n");
    if( me->query("custom_faction") != "soldier.ber" )
        return notify_fail("你看不懂這塊大石有什麼門道。\n");
    if( me->query("soldier/from_fighter") )
        return notify_fail("你看不懂這塊大石有什麼門道。\n");
    // 野戰技巧不由魯熙年給，第一次在大石上練習時才開始（使用者定案，2026-12-01）。
    foreach(string sk in ({ "survival", "strategy" }))
        if( !me->query_learn(sk) ) {
            me->set_skill(sk, 1);
            me->set_learn(sk, 1);
        }
    if( train_capped(me) ) {
        tell_object(me, "這塊大石你早已舉得得心應手，再練也沒有長進了。\n");
        return 1;
    }
    if( me->query_stat("sen") < train_cost(me) )
        return notify_fail("你的神不足以繼續練習。\n");

    me->start_busy((: train_step :), (: halt_train :));
    message_vision("$N雙手抱住五十斤的大石，沉腰吐氣舉了起來。\n", me);
    return 1;
}

int do_enlist(string arg)
{
    object me, who;
    string origin_class;

    me = this_player();
    if( !me || environment(me) != environment(this_object()) ) return 0;

    origin_class = me->query_class();
    if( origin_class != "commoner" && origin_class != "fighter" )
        return notify_fail("你已經有自己的身分了，振武軍營不收你這樣的人。\n");

    if( me->query("gender") != "male" )
        return notify_fail("振武軍營目前只招募男丁入伍。\n");

    me->set_class("soldier");
    me->set("title", "振武軍營軍人");
    me->set("custom_faction", "soldier.ber");   // 振武軍營門派記號（使用者指示，2026-10-22）
    // 武者轉任的軍人：可以當軍人，但學不到軍人的特殊技能（使用者定案，2026-10-22）。
    if( origin_class == "fighter" ) me->set("soldier/from_fighter", 1);

    // Only a fresh commoner recruit gets the signature soldier skills. A
    // fighter who enlists already has their own combat background, so they
    // become a soldier without ever picking these up -- there is currently
    // no other way to learn them in the mudlib, so simply not granting them
    // here is enough to keep that permanent.
    if( origin_class == "commoner" ) {
        me->set_skill("berserk", 1);
        me->set_learn("berserk", 1);
        me->set_skill("powerblow", 1);
        me->set_learn("powerblow", 1);
        // 強力格擋改由米沛傳授（軍人、等級與戰場功勳達標時觸發劇情）。
    }

    // The rest of the welcome (魯熙年's dialogue, then the final
    // confirmation) plays out over several ticks -- see
    // lu_xinien.c:welcome_recruit().
    if( objectp(who = present("xinien", environment(this_object()))) )
        who->welcome_recruit(me);

    return 1;
}
