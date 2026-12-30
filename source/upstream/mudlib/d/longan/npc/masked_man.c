// /d/longan/npc/masked_man.c — 龍安 NPC：蒙面人（舊站人物）。在屠龍居的暗室裡守著斷魂槍，見人就打。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("蒙面人", ({ "masked man", "man" }));
    set_race("human");
    set_class("fighter");
    set_level(50);
    set("gender", "male");
    set("age", 40);
    set("attitude", "aggressive");
    set("long", "一個黑布蒙面的漢子，只露出一雙眼睛，冷冷地盯著你。他守在燭光後頭，手裡一桿長槍，槍頭在燭火下閃著寒光。\n");
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 盯著暗門的方向，一動也不動。" :),
    }));
    set("chat_chance_combat", 10);
    set("chat_msg_combat", ({
        (: command, "say 偷槍的小賊，拿命來！" :),
    }));
    set_power("A");
    setup();
    carry_object("/d/longan/npc/obj/spear_of_slaying")->wield("pike");
    carry_object("/d/npc/obj/ghosts_girdle")->wear();
    carry_object("/d/longan/npc/obj/raw_iron_armor")->wear();
}
