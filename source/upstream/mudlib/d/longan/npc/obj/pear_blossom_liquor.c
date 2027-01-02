// /d/longan/npc/obj/pear_blossom_liquor.c — 梨花汾酒（裝在梨花汾酒瓶裡的酒）。

inherit LIQUID_ITEM;
inherit F_DRINK;

void create()
{
    set_name("梨花汾酒", ({ "pear-blossom wine", "wine", "liquor" }));
    if( !clonep() ) {
        set("long", "清澈透亮的汾酒，入口綿軟，帶著一股淡淡的梨花香，後勁卻足得很。\n");
        set("density", 1);
        set("alcohol", 0.4);
    }
    setup();
    set_volume(1000);
}
