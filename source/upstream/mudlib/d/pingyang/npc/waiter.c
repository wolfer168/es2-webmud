// /d/pingyang/npc/waiter.c — 平陽山山腳小店的店小二（舊站人物）。
// 賣舊站那六樣：骰子、化屍粉、布袋、饅頭、鹿肉、小水袋（照 d/wuwei/npc/waiter.c 的寫法）。
// 和江湖客（wanderer.c）一搭一唱，帶出平陽寨的背景。

#include <npc.h>

inherit F_VILLAGER;
inherit F_VENDOR;

void init()
{
    ::init();
    add_action("do_vendor_list", "list");
}

void create()
{
    seteuid(getuid());
    set_name("店小二", ({ "waiter" }));
    set_race("human");
    set_class("commoner");
    set_level(10);
    set("gender", "male");
    set("age", 24);
    set("long", "小店裡的店小二，手腳勤快，嘴也甜，見了客人便堆起笑臉迎上來，眼睛卻不時往門外的山道瞟。你可以用 list 看有什麼貨，用 buy 跟店小二買。\n");
    // merchandise 的數字是庫存份數，價錢是各物品自己的 value。
    set("merchandise", ([
        "/obj/area/obj/dice" : 20,
        "/obj/dust" : 5,
        "/obj/area/obj/bag" : 10,
        "/obj/food/manto" : 50,
        "/d/pingyang/npc/obj/venison" : 30,
        "/d/npc/obj/waterskin" : 20,
    ]));
    set_power("C");
    setup();
    carry_object("/d/npc/obj/coarse_cloth")->wear();
}

// 江湖客閒聊時，由他叫店小二接話。
void gossip_say(string msg)
{
    if( living(this_object()) && !is_fighting() ) command("say " + msg);
}
