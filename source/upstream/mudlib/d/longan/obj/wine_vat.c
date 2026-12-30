// /d/longan/obj/wine_vat.c — 龍安酒店的大酒缸：免費的白酒，客人自己舀來喝（舊站〈酒店（龍安）〉）。
// 寫法照雪亭鎮的大水缸 /d/snow/obj/pot.c。

inherit ITEM;

#define VAT_VOLUME 150000

void create()
{
    object wine;

    seteuid(getuid());
    set_name("大酒缸", ({ "wine vat", "vat" }));
    set_max_encumbrance(300000);
    set("long", "一口半人高的大酒缸，缸口蓋著木蓋，掀開來酒香撲鼻。裡頭是不要錢的白酒，客人可以自己舀來喝 (drink)。\n");
    set("no_get", 1);
    set("liquid_container", 1);
    setup();
    if( clonep() ) {
        wine = new("/d/npc/obj/baijiu");
        wine->set_volume(VAT_VOLUME);
        wine->move(this_object());
    }
}

varargs int accept_object(object me, object ob)
{
    if( ob )
        if( !userp(ob) )
            return 1;
    else return notify_fail("你不能將玩家放到容器裡面。\n");
}

// 喝乾了就重新放一份，房間每次重生時補滿。
void refill()
{
    object liquid;

    if( !(liquid = present("baijiu", this_object())) ) {
        seteuid(getuid());
        liquid = new("/d/npc/obj/baijiu");
        liquid->move(this_object());
    }
    liquid->set_volume(VAT_VOLUME);
}

void reset()
{
    refill();
}
