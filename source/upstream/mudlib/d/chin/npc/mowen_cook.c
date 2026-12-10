// /d/chin/npc/mowen_cook.c — 青邪宮 NPC：老莫（Mowen cook），T22 大廚房。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
inherit "/custom/legacy_npc/legacy_npc";

void create()
{
    seteuid(getuid());
    set_name("老莫", ({ "mowen cook", "mowen", "cook" }));
    set_race("human");
    set_class("fighter");
    set_level(40);
    set("gender", "male");
    set("age", 55);
    set("long", "青邪宮的大廚，一雙粗手剁起肉來又快又穩，經他手的菜餚無不色香味俱全，連挑嘴的江湖豪客都讚不絕口。他一生追求菜餚的極致，此刻卻皺著眉頭望著空空的砧板，似乎正為某樣難得的食材發愁。\n");
    set_skill("sevencook", 120);
    map_skill("unarmed", "sevencook");
    set_power("A");
    setup();
}
