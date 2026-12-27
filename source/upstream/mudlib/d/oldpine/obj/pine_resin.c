// /d/oldpine/obj/pine_resin.c — 松脂：迷羅香法學法任務的香材（老松林入口的松樹上刮下，交給無想禪師）。
// 設計見 docs/martial_arts/寶蓮寺_門派設計.md「三選二學法任務」（使用者定案，2026-12-27）。

inherit ITEM;

void create()
{
    set_name("松脂", ({ "pine resin", "resin" }));
    set_weight(30);
    if( !clonep() ) {
        set("unit", "塊");
        set("value", 0);
        set("long", "一塊琥珀色的松脂﹐摸起來有點黏手﹐透著一股清苦的松香。\n");
    }
    setup();
}
