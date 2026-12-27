// /d/swaylan/temple/obj/incense_dust.c — 陳年香屑：迷羅香法學法任務的香材（寶蓮寺側殿佛龕底下掃起，交給無想禪師）。
// 設計見 docs/martial_arts/寶蓮寺_門派設計.md「三選二學法任務」（使用者定案，2026-12-27）。

inherit ITEM;

void create()
{
    set_name("陳年香屑", ({ "incense dust", "dust" }));
    set_weight(20);
    if( !clonep() ) {
        set("unit", "撮");
        set("value", 0);
        set("long", "一撮灰褐色的香屑﹐是佛前多年落下的香末﹐聞起來還帶著淡淡的檀香。\n");
    }
    setup();
}
