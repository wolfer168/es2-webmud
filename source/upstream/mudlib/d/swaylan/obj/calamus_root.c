// /d/swaylan/obj/calamus_root.c — 菖蒲根：迷羅香法學法任務的香材（水嵐縣舊渡口泥灘上拔起，交給無想禪師）。
// 設計見 docs/martial_arts/寶蓮寺_門派設計.md「三選二學法任務」（使用者定案，2026-12-27）。

inherit ITEM;

void create()
{
    set_name("菖蒲根", ({ "calamus root", "root" }));
    set_weight(40);
    if( !clonep() ) {
        set("unit", "截");
        set("value", 0);
        set("long", "一截節節分明的菖蒲根﹐還沾著河泥﹐掐斷處有股辛香。\n");
    }
    setup();
}
