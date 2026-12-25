// /d/chin/npc/feng_qi_yu.c — 青邪宮 NPC：封七慾（Feng qi yu），八穴鬼徑最後一關廉泉室。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
inherit "/custom/legacy_npc/legacy_npc";

void create()
{
    seteuid(getuid());
    set_name("封七慾", ({ "feng qi yu", "feng qi", "qi yu", "feng", "qi", "yu" }));
    set("title", "「少陰門」門主");
    set_race("human");
    set_class("fighter");
    set_level(60);
    set("gender", "male");
    set("age", 30);
    set("long", "一個面色蒼白的年輕人，眉宇間透著一股說不出的陰鬱，嘴角卻總掛著似笑非笑的神情。他是少陰門的門主，八穴鬼徑的最後一關由他親自坐鎮，身後那面石牆據說藏著通往死牢的暗門。\n");
    set_power("A");
    setup();
}
