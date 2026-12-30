// /d/longan/npc/obj/wujiapi.c — 五加皮（裝在五加皮酒罈裡的酒）。

inherit LIQUID_ITEM;
inherit F_DRINK;

void create()
{
    set_name("五加皮", ({ "wujiapi", "liquor" }));
    if( !clonep() ) {
        set("long", "泡過藥材的酒，顏色紅褐，聞起來帶著一股藥香，入口微苦，回味卻甘。\n");
        set("density", 1);
        set("alcohol", 0.3);
    }
    setup();
    set_volume(1000);
}
