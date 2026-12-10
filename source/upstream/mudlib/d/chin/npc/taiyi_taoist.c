// /d/chin/npc/taiyi_taoist.c — 青邪宮 NPC：太乙觀道士（Taoist），F24 賓客宿房。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
inherit "/custom/legacy_npc/legacy_npc";

void create()
{
    seteuid(getuid());
    set_name("太乙觀道士", ({ "taoist" }));
    set_race("human");
    set_class("taoist");
    set_level(30);
    set("gender", "male");
    set("age", 20);
    set("long", "一個隨觀主前來赴會的年輕道士，灰衣道袍漿洗得乾乾淨淨，腰背挺得筆直，一舉一動都規規矩矩。\n");
    set("custom_faction", "taoist.freeze");
    set("chat_chance_combat", 30);
    set("chat_msg_combat", ({
        (: command, "cast 1" :),
        (: command, "cast 2" :),
    }));
    set_power("B");
    setup();
    carry_object("/obj/area/obj/longsword")->wield();   // 長劍
    carry_object("/custom/armor/cloth/gray_taoist_robe")->wear();   // 灰衣道袍
}
