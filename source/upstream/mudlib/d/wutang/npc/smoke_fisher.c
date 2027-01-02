// /d/wutang/npc/smoke_fisher.c — 五堂鎮 NPC：煙波釣叟（依五堂鎮設計表）。
// 追風劍任務（使用者定案，2027-01-01；docs/AREA_XUESHAN.md）：楊子陵指點後跟他提「楊子陵」，
// 他送你青絲釣竿。對話照舊站 es2tips〈青絲釣竿 + 追風劍 + 霹靂雷火彈〉。
// 青絲釣竿改成任務獎勵，他自己手上改拿竹釣竿。

#include <npc.h>
inherit F_FIGHTER;

#define TICK 2
#include "/d/npc/storm_chaser.h"

#define SILK_STICK "/d/wutang/npc/obj/silk_fishing_stick"

void create()
{
    seteuid(getuid());
    set_name("煙波釣叟", ({ "fisher" }));
    set_race("human");
    set_class("fighter");
    set_level(40);
    set("age", 70);
    set("long", @LONG
看起來在這裡但感覺不到他在這裡，只見一翁一竿在草船上坐著，彷彿時間就這樣停止了。
LONG
    );
    set_skill("unarmed", 100);
    set_skill("dodge", 100);
    set_skill("parry", 100);
    set_skill("whip", 100);
    // 任務 NPC：不可被通靈之術附身（使用者指示，2026-12-21）。
    set("no_slave", 1);
    set_power("S");
    setup();
    carry_object("/d/wutang/npc/obj/bamboo_fishing_rod")->wield();
    carry_object("/d/wutang/npc/obj/straw_cloth")->wear();
    carry_object("/d/npc/obj/spider_boots")->wear();
}

void relay_say(object who, string msg)
{
    if( !userp(who) || sc_busy(who) || is_fighting() ) return;
    if( sc_stage(who) != 4 || !sc_has(msg, "楊子陵") ) return;
    sc_start_lines(who, ({
        ({ "act", "點了點頭說道﹕既然是楊大俠的恩人，那就是老夫的恩人。", 1 }),
        ({ "act", "繼續說道﹕來，這個你拿去吧。", 0 }),
        ({ "call", "give_stick", 1 }),
        ({ "act", "笑道﹕希望閣下日後天天都能釣到肥美的大河魚唷。", 0 }),
    }));
}

void give_stick(object who)
{
    object stick;

    if( sc_stage(who) != 4 ) return;
    sc_set_stage(who, 5);
    stick = new(SILK_STICK);

    if( stick->move(who) )
        message_vision("$N交給$n一支青絲釣竿。\n", this_object(), who);
    else {
        stick->move(environment());
        message_vision("$N把一支青絲釣竿擱在船板上。\n", this_object());
    }
}
