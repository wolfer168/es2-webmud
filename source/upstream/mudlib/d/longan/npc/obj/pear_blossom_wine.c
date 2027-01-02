// /d/longan/npc/obj/pear_blossom_wine.c — 梨花汾酒（王秀才收了古文書後送的酒，雨花劍法任務，舊站）：一只酒瓶，裝 1 公升梨花汾酒。
// 設計見 docs/martial_arts/龍安_三套武功.md。

inherit CONTAINER_ITEM;

#define BOTTLE_CAPACITY 1000

void create()
{
    seteuid(getuid());
    set_name("梨花汾酒", ({ "pear-blossom wine", "wine" }));
    set_weight(400);
    set_max_encumbrance(BOTTLE_CAPACITY);
    set("liquid_container", 1);
    set("longan_pear_wine", 1);     // 老漢認這瓶酒
    if( !clonep() ) {
        set("unit", "瓶");
        set("value", 800);
        set("long", "一只白瓷酒瓶，瓶身畫著幾枝梨花，瓶口封得嚴嚴實實，隔著封泥都聞得到一股清冽的酒香。\n");
    }
    setup();
    if( clonep() ) {
        object w = new("/d/longan/npc/obj/pear_blossom_liquor");
        w->set_volume(BOTTLE_CAPACITY);
        w->move(this_object());
    }
}
