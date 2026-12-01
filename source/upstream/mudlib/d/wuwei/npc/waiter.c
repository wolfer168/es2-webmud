// waiter.c — 武威驛亭的店小二：賣饅頭、白切肉、麵、滷牛肉（照 d/swaylan/npc/waiter.c 的寫法）。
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
    set("title", "驛亭");
    set_race("human");
    set_class("commoner");
    set_level(10);
    set("gender", "male");
    set("age", 30);
    set("long", @LONG
驛亭裡的店小二，肩上搭著一條抹布，手腳俐落，見了過路的客人便堆起笑臉迎上來。你可以用 list 看有什麼吃的，用 buy 跟店小二買。
LONG
    );
    // merchandise 的數字是庫存份數，價錢是各物品自己的 value。
    set("merchandise", ([
        "/obj/food/manto" : 50,
        "/obj/food/pork" : 50,
        "/d/wuwei/npc/obj/noodle" : 30,
        "/d/wuwei/npc/obj/braised_beef" : 30,
    ]));
    set_power("C");
    setup();
    carry_object("/d/npc/obj/coarse_cloth")->wear();
}
