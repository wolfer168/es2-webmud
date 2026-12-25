// /d/chin/npc/ro_sen_chao.c — 青邪宮 NPC：駱聲秋（Ro sen chao），N48 山洞出口。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
inherit "/custom/legacy_npc/legacy_npc";

void create()
{
    seteuid(getuid());
    set_name("駱聲秋", ({ "ro sen chao", "ro sen", "sen chao", "ro", "sen", "chao" }));
    set("title", "哭笑門二代弟子");
    set("nickname", "一劍秋落");
    set_race("yenhold");
    set_class("fighter");
    set_level(40);
    set("gender", "male");
    set("age", 25);
    set("long", "一個面容冷峻的年輕劍客，抱劍倚在山洞口的石壁上，是哭笑門裡少數專精用劍的二代弟子。他出劍向來只有一招，據說劍光過處如秋葉飄落，因此得了「一劍秋落」的名號。\n");
    set("custom_faction", "fighter.huge");
    set_power("A");
    setup();
    carry_object("/obj/area/obj/longsword")->wield();   // 長劍
    carry_object("/obj/area/obj/cloth")->wear();   // 布衣
}
