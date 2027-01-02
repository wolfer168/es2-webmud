// /d/rongfu/npc/maid.c — 榮府 NPC：丫鬟，在內院伺候（殺業練功的對象）。
// 區域文件見 docs/AREA_RONGFU.md；設計頁 rongfu/design/index.html（使用者確認，2027-01-02）。

#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("丫鬟", ({ "maid" }));
    set_race("human");
    set_class("commoner");
    set_level(5);
    set("gender", "female");
    set("age", 16);
    set("attitude", "peaceful");
    set("long", "一個梳著雙髻的小丫鬟，捧著茶盤輕手輕腳地走著，生怕驚動了誰。\n");
    set("chat_chance", 2);
    set("chat_msg", ({
        (: command, "emote 捧著茶盤，低著頭碎步走過。" :),
    }));
    set_power("C");
    setup();
    carry_object("/d/npc/obj/green_cloth")->wear();
}
