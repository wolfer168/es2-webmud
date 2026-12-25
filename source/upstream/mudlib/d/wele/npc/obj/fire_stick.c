// /d/wele/npc/obj/fire_stick.c — 火摺子：行腳商人販售的一般火摺子（10 文錢，使用者指示，2026-12-25）。
// 武威糧倉任務的線索火摺子（/d/wuwei/obj/fire_stick）帶有 wuwei_clue，不可拿來販售，所以另做這一支。

inherit ITEM;

void create()
{
    set_name("火摺子", ({ "fire stick", "stick", "tinder" }));
    set_weight(50);
    setup();
    set("unit", "支");
    set("value", 10);
    set("long", "一支細竹筒做的火摺子，拔開筒蓋吹一口氣，裡頭悶著的火絨便會燃起。\n");
}
