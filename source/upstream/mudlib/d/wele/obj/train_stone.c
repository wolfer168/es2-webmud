// /d/wele/obj/train_stone.c — 藏經塔底的試煉石（舊站 Train stone，照舊站放）。
// 舊站的試煉石能練拆招卸力、偷襲暗算；練功的作用舊資料不全，這次先只放石頭本身。
inherit ITEM;

void create()
{
    set_name("試煉石", ({ "train stone", "stone" }));
    set("unit", "塊");
    set("long", "一塊半人高的青黑巨石，石面上布滿了深淺不一的掌印與刀痕，也不知是多少年來多少人在這裡留下的。\n");
    set("no_get", 1);
    set_weight(5000000);
    setup();
}
