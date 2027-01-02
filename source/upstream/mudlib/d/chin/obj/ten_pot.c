// /d/chin/obj/ten_pot.c — 十戒濁缸（Ten-precaution pot），哭笑門外小徑（/d/chin/garden/path）路旁的水缸。
// 舊站小徑的房間敘述與物品紀錄（使用者提供的舊站紀錄，2027-01-03）。搬不動，只能看。設計見 docs/AREA_CHIN_WAR.md。

inherit ITEM;

void create()
{
    set_name("十戒濁缸", ({ "ten-precaution pot", "pot" }));
    set_weight(300000);
    if( !clonep() ) {
        set("unit", "個");
        set("long", "一個半人高的粗陶水缸﹐缸身貼著一張泛黃的大乘十戒符﹐符紙邊角早已捲起。缸裡的水渾得看不見底﹐水面上浮著一堆又肥又大的水蛭﹐慢吞吞地蠕動著。\n");
        set("no_get", 1);
    }
    setup();
}
