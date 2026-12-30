// /d/longan/npc/obj/wujiapi_wine.c — 五加皮（龍安酒店王秀才販售，舊站）：一只酒罈，買到時裝 1 公升五加皮。

inherit CONTAINER_ITEM;

#define BOTTLE_CAPACITY 1000

void create()
{
    seteuid(getuid());
    set_name("五加皮", ({ "wujiapi" }));
    set_weight(400);
    set_max_encumbrance(BOTTLE_CAPACITY);
    set("liquid_container", 1);
    if( !clonep() ) {
        set("unit", "罈");
        set("value", 500);
        set("long", "一只褐色的小酒罈，罈口用油紙封著，紙上蓋了個紅印，寫著「五加皮」三字。\n");
    }
    setup();
    if( clonep() ) {
        object w = new("/d/longan/npc/obj/wujiapi");
        w->set_volume(BOTTLE_CAPACITY);
        w->move(this_object());
    }
}
