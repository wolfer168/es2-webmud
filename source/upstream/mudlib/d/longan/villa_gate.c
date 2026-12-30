// /d/longan/villa_gate.c — 龍安：別院門口。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "別院門口");
    set("long", @LONG
路旁一座宅院孤零零地蓋在荒地上，白牆灰瓦，門前兩株桂樹修剪得整整齊齊，和四周的荒涼很不相稱。大門虛掩著，門楣上掛著一塊題了「聽湖」二字的匾額，字寫得秀氣，門環卻已生了一層薄鏽。
LONG
    );
    set("exits", ([
        "west" : __DIR__"southeast_road2",
        "enter" : __DIR__"villa_yard",
        "east" : __DIR__"tower_front",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
