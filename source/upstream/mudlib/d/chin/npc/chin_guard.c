// /d/chin/npc/chin_guard.c — 青邪宮 NPC：青邪宮武士（Chin guard），N40 青邪宮。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
inherit "/custom/legacy_npc/legacy_npc";

void create()
{
    seteuid(getuid());
    set_name("青邪宮武士", ({ "chin guard", "guard" }));
    set_race("yenhold");
    set_class("fighter");
    set_level(30);
    set("gender", "male");
    set("age", 21);
    set("long", "一名青邪宮的武士，赤手空拳站在宮門兩側，身板結實，一雙眼睛滴溜溜地盯著來往的客人。\n");
    set_power("B");
    setup();
}
