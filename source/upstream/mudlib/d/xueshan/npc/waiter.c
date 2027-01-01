// /d/xueshan/npc/waiter.c — 雪嶺村 NPC：雪山客棧的店小二。賣熱食與水袋。
// 設計：專案設計頁 snowmt/design/index.html；區域文件 docs/AREA_XUESHAN.md（使用者定案，2027-01-01）。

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
    set("title", "雪山客棧");
    set_race("human");
    set_class("commoner");
    set_level(1);
    set("gender", "male");
    set("age", 17);
    set("attitude", "peaceful");
    set("long", "雪山客棧的店小二，頭上戴著一頂舊皮帽，兩頰凍出了紅斑，手腳倒是麻利，見人進門就端上一碗熱湯。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "say 客倌坐近火盆些，外頭的風颳得人骨頭都疼。" :),
        (: command, "emote 提著銅壺在桌間穿梭，給每個碗裡都添滿了熱水。" :),
    }));
    set("merchandise", ([
        "/d/npc/obj/small_waterskin" : 20,
        "/obj/food/pork" : 20,
        "/obj/food/manto" : 50,
    ]));
    set_power("C");
    setup();
}
