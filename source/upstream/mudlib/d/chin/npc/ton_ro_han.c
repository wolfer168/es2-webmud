// /d/chin/npc/ton_ro_han.c — 青邪宮 NPC：四尊銅羅漢（Ton ro han），八穴鬼徑第二關太赫房。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
inherit "/custom/legacy_npc/legacy_npc";

void create()
{
    seteuid(getuid());
    set_name("四尊銅羅漢", ({ "ton ro han", "ton ro", "ro han", "ton", "ro", "han" }));
    set_race("ashura");
    set_class("fighter");
    set_level(50);
    set("gender", "male");
    set("age", 100);
    set("long", "四尊通體泛著青銅光澤的羅漢背靠背立成一陣，怒目圓睜，筋肉糾結，分不清是人是像。傳說中的「四大羅漢」戰魂就附在這具軀殼裡，只要有人踏進血陣，四張面孔便會一齊轉過來。\n");
    set_power("A");
    setup();
}
