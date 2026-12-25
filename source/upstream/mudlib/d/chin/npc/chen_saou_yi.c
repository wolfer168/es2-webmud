// /d/chin/npc/chen_saou_yi.c — 青邪宮 NPC：褰邵衣（Chen saou yi），八穴鬼徑第一關橫骨房。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
inherit "/custom/legacy_npc/legacy_npc";

void create()
{
    seteuid(getuid());
    set_name("褰邵衣", ({ "chen saou yi", "chen saou", "saou yi", "chen", "saou", "yi" }));
    set_race("human");
    set_class("fighter");
    set_level(40);
    set("gender", "male");
    set("age", 40);
    set("long", "一個身形精瘦的中年漢子，雙手空空，靜靜立在八角大廳的正中央，地上那幅詭異的圖畫就在他腳下。他的目光比四周的霧氣還冷，彷彿早已在這裡守了許多年，只等著有人闖進來。\n");
    // 擊殺者獲得戰場功勳。
    set("bounty", ([ "military service": 250 ]));
    set_power("A");
    setup();
}
