// /d/rongfu/npc/obj/ice_heart_pill.c — 九轉冰心丹：榮府歐陽鐘用蛇膽煉成，冷梅莊劍士進階的任務物品。
// 只能交給梅夫人，不能吃（使用者定案，2027-01-02；docs/martial_arts/冷梅莊_劍士進階.md）。

inherit ITEM;

void create()
{
    set_name("九轉冰心丹", ({ "ice heart pill", "pill" }));
    set_weight(30);
    if( !clonep() ) {
        set("unit", "粒");
        set("value", 0);
        set("long", "一粒龍眼大小的丹丸，通體雪白，捏在指間沁涼入骨，湊近了有一股清冽的藥香。\n");
    }
    set("ice_heart_pill", 1);   // 梅夫人認這個記號
    setup();
}

void init()
{
    add_action("do_eat", "eat");
}

int do_eat(string arg)
{
    if( !arg || present(arg, this_player()) != this_object() ) return 0;
    write("這是給梅夫人治病的藥，你可不能自己吃了。\n");
    return 1;
}
