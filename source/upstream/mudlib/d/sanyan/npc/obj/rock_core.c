// /d/sanyan/npc/obj/rock_core.c — 岩心：三煙谷岩獸的心，解巨鳥飛涎的毒。
// 星光指環（岩心）任務交給廢棄驛館的李璐雯；之後邪骨指環、榮府歐陽鐘的任務也要用。
// 老和尚淨化萬骨枯心留下的岩心另設 bonze_core（咒文葫蘆第四道，衛國鎮那邊做好再接），李璐雯收了給蝶舞。

inherit ITEM;

void create()
{
    set_name("岩心", ({ "rock core", "rock", "core" }));
    set_weight(300);
    if( !clonep() ) {
        set("unit", "顆");
        set("value", 0);
        set("long", "一顆拳頭大小的暗紅色石塊，摸上去溫溫熱熱的，石心裡隱約有一點火光在跳動，湊近一聞還帶著淡淡的硫磺味。\n");
    }
    set("sanyan_rock_core", 1);
    setup();
}
