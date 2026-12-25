// recruit_stone.c — 徵兵石：武威軍營徵兵處的固定道具，平民或武者在這裡入伍（enlist）成為軍人。
// 條件（使用者定案，2026-11-26、11-30）：男性、根骨與悟性（裸身，不含裝備）都要有 18；
// 原本是軍人（含振武軍營的軍人）不收。設計見 docs/AREA_WUWEI.md 第四節。
#include <ansi.h>
#include "/d/wuwei/wuwei.h"

inherit ITEM;

#define CON_NEEDED 18
#define INT_NEEDED 18

void create()
{
    set_name("徵兵石", ({ "recruit stone", "recruit", "stone" }));
    set("no_get", "徵兵石深植地下，任你怎麼使力也搬不動它。\n");
    set("long", "武威軍營徵兵處，可在此登記 (enlist) 成為軍人。\n");
    set_weight(999999);
    setup();
}

void init()
{
    add_action("do_enlist", "enlist");
}

int do_enlist(string arg)
{
    object me, who;
    string origin_class;

    me = this_player();
    if( !me || environment(me) != environment(this_object()) ) return 0;

    origin_class = me->query_class();
    if( origin_class == "soldier" )
        return notify_fail("你已經是軍人了﹐武威軍營不收從別營來的人。\n");
    if( origin_class != "commoner" && origin_class != "fighter" )
        return notify_fail("你已經有自己的身分了﹐武威軍營不收你這樣的人。\n");

    if( me->query("gender") != "male" )
        return notify_fail("武威軍營只收男兒。\n");

    if( me->query_attr("con", 1) < CON_NEEDED || me->query_attr("int", 1) < INT_NEEDED )
        return notify_fail("營中要學的東西多﹐吃的苦也多﹐你這身板與腦袋還差些火候。\n");

    me->set_class("soldier");
    me->set("custom_faction", FACTION);
    // 武者轉任的軍人：可以當軍人、有軍階、領餉、領軍槍，但學不到武威軍營的技能（使用者定案，2026-11-26）。
    if( origin_class == "fighter" ) me->set("soldier/from_fighter", 1);
    me->set("wuwei/pay_age", me->query("age"));   // 入伍那一歲不發餉
    RANK_D->refresh_title(me);

    // 平民入伍習得重擊術（比照振武）；槍法向槍術教頭請教。
    if( origin_class == "commoner" ) {
        me->set_skill("powerblow", 1);
        me->set_learn("powerblow", 1);
    }

    // 入伍的歡迎詞由徵兵官接著說。
    if( objectp(who = present("zhaoyuan", environment(this_object()))) )
        who->welcome_recruit(me);

    return 1;
}
