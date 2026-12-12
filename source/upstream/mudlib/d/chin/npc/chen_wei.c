// /d/chin/npc/chen_wei.c — 青邪宮 NPC：陳韋（Chen wei），F14 哭笑門傳武廳。設計：docs/AREA_CHIN.md、docs/maps/太乙觀至青邪宮路線.md（使用者，2026-12-12）。
inherit "/custom/legacy_npc/legacy_npc";

void create()
{
    seteuid(getuid());
    set_name("陳韋", ({ "chen wei", "chen", "wei" }));
    set_race("human");
    set_class("fighter");
    set_level(30);
    set("gender", "male");
    set("age", 35);
    set("long", "一個腰懸長劍的中年漢子，一身洗得發白的布衣，守在這間久無人跡的傳武廳裡。他看似漫不經心地踱著步，眼角卻總往北邊那面牆瞟，像是怕有人打擾了牆後的什麼東西。\n");
    // 擊殺者獲得戰場功勳。
    set("bounty", ([ "military service": 400 ]));
    set_power("A");
    setup();
    carry_object("/obj/area/obj/longsword")->wield();   // 長劍
    carry_object("/obj/area/obj/cloth")->wear();   // 布衣
}
