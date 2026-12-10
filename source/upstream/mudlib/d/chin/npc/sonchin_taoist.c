// /d/chin/npc/sonchin_taoist.c — 青邪宮 NPC：上清觀道士（Sonchin taoist），T26 賓客室側房。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
inherit "/custom/legacy_npc/legacy_npc";

void create()
{
    seteuid(getuid());
    set_name("上清觀道士", ({ "sonchin taoist", "taoist" }));
    set_race("human");
    set_class("taoist");
    set_level(30);
    set("gender", "male");
    set("age", 20);
    set("long", "一個跟隨正閒道長前來參加大會的上清觀弟子，背上斜插著一柄長劍，垂手侍立在師父身旁，神色恭謹。\n");
    set_power("B");
    setup();
    carry_object("/obj/area/obj/longsword")->wield();   // 長劍
    carry_object("/custom/armor/cloth/taoist_robe")->wear();   // 道袍
}
