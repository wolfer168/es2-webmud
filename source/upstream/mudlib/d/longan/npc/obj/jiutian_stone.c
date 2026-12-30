// /d/longan/npc/obj/jiutian_stone.c — 九天玄石（舊站：妖塔張黃身上的東西；林清雲為了它離開師門）。
// 劇情：本是鎮塔之物，被張黃撬下來帶在身上（docs/AREA_LONGAN.md）。舊站沒有留下用途，趙欽差任務之後另外做。

inherit ITEM;

void create()
{
    set_name("九天玄石", ({ "jiutian stone", "stone" }));
    set_weight(800);
    if( !clonep() ) {
        set("unit", "塊");
        set("value", 30000);
        set("long", "一塊巴掌大的黑石，入手冰涼，石面上隱隱有星點般的光芒在流動，像把一片夜空封在了裡頭。石背上還留著幾道鑿痕，像是從什麼地方硬撬下來的。\n");
    }
    setup();
}
