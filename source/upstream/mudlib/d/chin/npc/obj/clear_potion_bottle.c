// /d/chin/npc/obj/clear_potion_bottle.c — 天清玉露的瓶子。
// 潘焦賣天清玉露時用這個瓶子裝（clear_potion.c 的 default_container），
// 玩家身上看到的就是「天清玉露」，而不是預設的玻璃瓶。喝光後變成空的玻璃瓶（使用者定案，2026-12-11）。
// 設計：docs/AREA_CHIN.md（使用者，2026-12-10）。

inherit ITEM;

void create()
{
    set_name("天清玉露", ({ "clear potion", "potion", "bottle" }));
    set_weight(200);
    set_max_encumbrance(3000);   // 和 /obj/bottle 一樣，空瓶可以拿去裝水
    if( !clonep() ) {
        set("unit", "瓶");
        set("container_unit", "瓶");
        set("value", 100);
        set("liquid_container", 1);
        set("long", "一個透明的玻璃瓶，瓶口以軟木塞封得嚴實，裡頭盛著澄澈如水的天清玉露，湊近一聞，清冽的香氣直透腦門。\n");
    }
    setup();
}

// 玉露喝光時由 clear_potion.c 呼叫：瓶子留著，變成和 /obj/bottle 一樣的空玻璃瓶。
void set_empty()
{
    set_name("玻璃瓶", ({ "glass bottle", "bottle" }));
    set("unit", "個");
    set("long", "一個透明的玻璃瓶。\n");
}

int accept_object(object me, object ob)
{
    if( ob->weight() > 500 && !function_exists("set_volume", ob) )
        return notify_fail("玻璃瓶口太小了﹐裝不進" + ob->name() + "。\n");
    return 1;
}
