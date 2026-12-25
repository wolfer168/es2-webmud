// /d/wele/npc/bonze.c — 白象寺 NPC：小和尚（新做，使用者確認人物名單，2026-12-24）。
// 觀景台的小和尚（舊站人物），賣饅頭、山豬果、灰草菇、黃山對弈譜與兩部經書。
// 區域文件見 docs/AREA_WELE.md。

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
    set_name("小和尚", ({ "bonze", "monk" }));
    set_race("human");
    set_class("monk");
    set_level(5);
    set("gender", "male");
    set("age", 14);
    set("attitude", "peaceful");
    set("long", "一個圓頭圓腦的小和尚，守著觀景台的一張小桌，桌上擺著幾本經書和些零嘴，眼睛滴溜溜地轉。\n");
    set("custom_faction", "bonze.wele");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "say 去年有個很可怕的老伯伯來這裡住過喔……" :),
        (: command, "emote 偷偷往嘴裡塞了一顆山豬果。" :),
    }));
    set("merchandise", ([
        "/obj/food/manto" : 30,
        "/obj/medication/boar_berry" : 10,
        "/obj/medication/gray_mushroom" : 10,
        "/obj/books/yellow_mountain_chess_manual" : 5,
        "/obj/books/book_of_almsdeed_story" : 5,
        "/obj/books/book_of_buddha" : 5,
    ]));
    set_power("C");
    setup();
    carry_object("/d/wele/npc/obj/monk_robe")->wear();
}
