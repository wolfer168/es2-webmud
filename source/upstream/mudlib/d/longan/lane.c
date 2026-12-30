// /d/longan/lane.c — 龍安：小巷。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "小巷");
    set("long", @LONG
一條窄巷夾在兩排屋子之間，頭頂的屋簷幾乎碰在一起，抬頭只見一線窄窄的縫。巷子裡堆著破簍爛筐，地上濕漉漉的，踩下去便濺起帶著魚鱗的泥水。不知誰家的窗縫裡傳出幾聲咳嗽，隨即又沒了動靜。
LONG
    );
    set("exits", ([
        "west" : __DIR__"north_street2",
        "north" : __DIR__"lane2",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
