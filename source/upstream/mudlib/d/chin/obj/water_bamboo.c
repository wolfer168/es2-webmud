// /d/chin/obj/water_bamboo.c — 引水竹（Bamboo，青邪宮上山小路 P44）：固定在房間裡、容量 200 升清水，喝完會補滿。
// 做法同 d/shuiyue/obj/tea_pot.c（使用者指示，2026-12-09：容量 200）。

inherit ITEM;

#define BAMBOO_VOLUME 200000   // 液體 volume 單位：1000 = 1 升，200000 = 200 升

void create()
{
    object water;

    seteuid(getuid());   // 產生時要放清水，需要有效 UID 才能 new()
    set_name("引水竹", ({ "bamboo", "water bamboo" }));
    set_max_encumbrance(300000);
    set("long", "一截剖開的長竹從山壁間斜斜架過來，把山泉水順著竹槽引到路旁，底下接著一口半人高的大缸，水聲潺潺，缸裡的水清涼見底。上山的人口渴了，都可以舀水來喝 (drink)。
");
    set("no_get", 1);
    set("liquid_container", 1);
    setup();
    if( clonep() ) {
        water = new("/obj/water");
        water->set_volume(BAMBOO_VOLUME);
        water->move(this_object());
    }
}

varargs int accept_object(object me, object ob)
{
    if( ob )
        if( !userp(ob) )
            return 1;
    else return notify_fail("你不能將玩家放到容器裡面。\n");
}

// 補滿：清水被喝光時液體物件會消失，不見了就重新放一份，再補到滿；房間每次重生（reset）時也會呼叫。
void refill()
{
    object liquid;

    if( !(liquid = present("water", this_object())) ) {
        seteuid(getuid());
        liquid = new("/obj/water");
        liquid->move(this_object());
    }
    liquid->set_volume(BAMBOO_VOLUME);
}

void reset()
{
    refill();
}
