// /d/wele/obj/arhat_statue.c — 羅漢陣裡被擊退的銅羅漢：退回壁龕、不會動的銅像（npc/arhat.c 換上）。
// 不留屍體、拿不走（使用者定案，2026-12-24）。
inherit ITEM;

void create()
{
    set_name("銅羅漢像", ({ "statue" }));
    set("unit", "尊");
    set("long", "一尊收了勢的銅羅漢﹐靜靜地立在壁龕裡﹐銅身冰冷﹐再也不動了。\n");
    set("no_get", 1);
    set_weight(500000);
    setup();
}

void set_statue(string name, string id)
{
    set_name(name + "銅像", ({ id + " statue", "statue" }));
    set("long", "一尊收了勢的" + name + "﹐靜靜地立在壁龕裡﹐銅身冰冷﹐再也不動了。\n");
}
