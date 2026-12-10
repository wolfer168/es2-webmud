// /d/chin/npc/obj/poison_frog_meat.c — 毒蛤肉（Poison frog meat），鬼臉蟾（J48 綠沼）擊殺後留下。不能吃。

inherit ITEM;

void create()
{
    set_name("毒蛤肉", ({ "poison frog meat", "meat" }));
    set_weight(200);
    if( !clonep() ) {
        set("unit", "塊");
        set("value", 100);
        set("long", "一塊從鬼臉蟾身上割下的肉，顏色青中帶紫，還滲著黏膩的毒液，光聞就讓人一陣作嘔，萬萬吃不得。\n");
    }
    setup();
}
