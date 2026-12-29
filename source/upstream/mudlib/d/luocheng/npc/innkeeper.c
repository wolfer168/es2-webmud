// /d/luocheng/npc/innkeeper.c — 羅城 NPC：掌櫃（Innkeeper，舊站人物），在羅城客棧（d/luocheng/inn.c）。
// 賣饅頭與小水袋。區域文件見 docs/AREA_LUOCHENG.md。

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
    set_name("掌櫃", ({ "innkeeper" }));
    set_race("human");
    set_class("commoner");
    set_level(5);
    set("gender", "male");
    set("age", 52);
    set("long", "一個瘦瘦乾乾的中年人﹐守著櫃檯撥算盤﹐算盤珠子撥得慢吞吞的﹐好像也不在乎算出來是多少。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 撥了兩下算盤﹐又停下來發呆。" :),
        (: command, "say 城裡就剩我這一家還開著﹐不開又能去哪兒呢。" :),
        (: command, "emote 往門外望了一眼﹐搖搖頭﹐低頭擦起櫃檯。" :),
        (: command, "say 客官在街上聽見有人叫你﹐千萬別回頭。" :),
    }));
    set("merchandise", ([
        "/obj/food/manto" : 30,
        "/d/luocheng/npc/obj/small_waterskin" : 20,
    ]));
    set_power("C");
    setup();
}
