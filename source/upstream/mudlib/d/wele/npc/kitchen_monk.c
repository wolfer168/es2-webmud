// /d/wele/npc/kitchen_monk.c — 白象寺 NPC：火工僧（新做，使用者確認人物名單，2026-12-24）。
// 香積廚掌勺的火工僧，賣饅頭、素齋。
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
    set_name("火工僧", ({ "kitchen monk", "kitchen", "monk" }));
    set_race("human");
    set_class("monk");
    set_level(25);
    set("gender", "male");
    set("age", 45);
    set("attitude", "peaceful");
    set("long", "一個膀大腰圓的僧人，手裡掂著一把大鐵杓，灶前灶後忙個不停，一身短褂被汗水浸得透濕。\n");
    set("custom_faction", "bonze.wele");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "say 出家人不打誑語﹐咱們香積廚的素齋﹐兆隱縣城裡可吃不到。" :),
        (: command, "emote 掀開蒸籠看了看﹐又蓋了回去。" :),
    }));
    set("merchandise", ([
        "/obj/food/manto" : 50,
        "/d/wele/npc/obj/veg_meal" : 30,
    ]));
    set_power("B");
    setup();
    carry_object("/d/wele/npc/obj/monk_robe")->wear();
}
