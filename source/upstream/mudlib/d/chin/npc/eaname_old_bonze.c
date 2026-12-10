// /d/chin/npc/eaname_old_bonze.c — 青邪宮 NPC：二念老僧（Eaname old-bonze），八穴鬼徑第三關氣穴房。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
inherit "/custom/legacy_npc/legacy_npc";

void create()
{
    seteuid(getuid());
    set_name("二念老僧", ({ "eaname old-bonze", "old-bonze", "bonze" }));
    set("title", "清境寺住持");
    set_race("human");
    set_class("monk");
    set_level(60);
    set("gender", "male");
    set("age", 60);
    set("long", "一位鬚眉皆白的老和尚，盤膝坐在牆下，一手輕敲木魚，口中低誦大悲咒，臉上滿是慈和之色。他是清境寺的住持，不知為何會在這陰森的鬼徑中結廬而居，周身卻不沾半分殺氣。\n");
    set_power("S");
    setup();
    carry_object("/obj/area/obj/cloth")->wear();   // 布衣
}
