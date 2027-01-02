// /d/xueshan/npc/chang_cheng.c — 雪嶺村 NPC：小屋的店主張誠（Zhang cheng → 姓氏照表拼 chang）。
// 舊站 es2tips〈小屋 雪山 雪嶺〉：進門招呼「今天真冷﹐烤烤火吃點東西吧」，賣的東西與價錢照舊站清單。
// 設計：專案設計頁 snowmt/design/index.html；區域文件 docs/AREA_XUESHAN.md（使用者定案，2027-01-01）。

#include <npc.h>
#include <ansi.h>

inherit F_VILLAGER;
inherit F_VENDOR;

void create()
{
    seteuid(getuid());
    set_name("張誠", ({ "chang cheng", "chang", "cheng" }));
    set_race("human");
    set_class("commoner");
    set_level(5);
    set("gender", "male");
    set("age", 46);
    set("attitude", "peaceful");
    set("long", "一個臉膛黑紅的中年漢子，袖口捲到手肘，守著這間雪嶺上唯一的小店，替上山採藥、打獵的人張羅熱湯熱飯。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 往火塘裡添了兩根松柴，火苗劈劈啪啪地竄了起來。" :),
        (: command, "emote 掀開鍋蓋瞧了瞧，一股肉香跟著白氣冒了出來。" :),
    }));
    set("merchandise", ([
        "/obj/alchemist/heat_reactor" : 5,
        "/obj/food/pork" : 20,
        "/obj/area/obj/knife" : 10,
        "/obj/food/mooncake" : 30,
        "/d/npc/obj/small_waterskin" : 20,
        "/obj/alchemist/heat_firewood" : 50,
    ]));
    set_power("C");
    setup();
}

void init()
{
    ::init();
    add_action("do_vendor_list", "list");
    if( userp(this_player()) && !this_player()->is_fighting() )
        call_out("greet", 1, this_player());
}

void greet(object who)
{
    if( !objectp(who) || environment(who) != environment() || is_fighting() ) return;
    message_vision("$N笑著說﹕" HIG "今天真冷﹐烤烤火吃點東西吧。" NOR "\n", this_object());
}
