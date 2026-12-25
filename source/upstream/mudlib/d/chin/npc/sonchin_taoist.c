// /d/chin/npc/sonchin_taoist.c — 青邪宮 NPC：上清觀道士（Sonchin taoist），T26 賓客室側房。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
inherit "/custom/legacy_npc/legacy_npc";

void create()
{
    seteuid(getuid());
    set_name("上清觀道士", ({ "sonchin taoist", "sonchin", "taoist" }));
    set_race("human");
    set_class("taoist");
    set_level(30);
    set("gender", "male");
    set("age", 20);
    set("long", "一個跟隨正閒道長前來參加大會的上清觀弟子，背上斜插著一柄長劍，垂手侍立在師父身旁，神色恭謹。\n");
    // 引神篇（docs/martial_arts/上清觀_引神篇.md）：技能照 NPC 主修公式（等級 × 3），練到第五篇。
    set_skill("call-god", 90);
    set_skill("spells", 90);
    map_skill("spells", "call-god");
    set("chat_chance_combat", 30);
    set("chat_msg_combat", ({
        (: command, "cast 1" :),
        (: command, "cast 2" :),
        (: command, "cast 3" :),
        (: command, "cast 4" :),
        (: command, "cast 5" :),
    }));
    set_power("B");
    setup();
    carry_object("/obj/area/obj/longsword")->wield();   // 長劍
    carry_object("/custom/armor/cloth/taoist_robe")->wear();   // 道袍
}
