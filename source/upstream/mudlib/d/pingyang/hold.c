// /d/pingyang/hold.c — 「平陽密函」事件的後台房間：事件期間暫時收起原本的 NPC，結束後送回原位。
// 玩家到不了這裡（沒有出口），也不畫在地圖上（docs/AREA_PINGYANG.md）。

inherit "/std/room";

void create()
{
    set("short", "後台");
    set("long", "事件期間暫時收起來的人物待在這裡，結束後會送回原位。\n");
    set("no_fight", 1);
    set("no_magic", 1);
    setup();
}
