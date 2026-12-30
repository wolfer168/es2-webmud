// /d/longan/npc/waiter.c — 龍安 NPC：店小二。客棧跑堂，賣小水袋與吃食。
// 區域文件見 docs/AREA_LONGAN.md。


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
    set("title", "龍安客棧");
    set_race("human");
    set_class("commoner");
    set_level(1);
    set("gender", "male");
    set("age", 19);
    set("attitude", "peaceful");
    set("long", "龍安客棧的店小二，肩上搭著一條抹布，腳底下勤快得很，見人進門就迎上來招呼。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "say 客倌，要吃點什麼？小店的牛肉包子是鎮上一絕。" :),
        (: command, "say 想喝酒？出門往北，酒店的白酒不要錢。" :),
        (: command, "emote 拿抹布把桌子抹了一遍又一遍。" :),
    }));
    set("merchandise", ([
        "/d/npc/obj/small_waterskin" : 20,
        "/obj/food/pork" : 10,
        "/obj/food/manto" : 50,
        "/obj/food/dumpling" : 20,
    ]));
    set_power("C");
    setup();
}
