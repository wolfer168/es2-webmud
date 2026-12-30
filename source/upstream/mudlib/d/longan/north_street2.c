// /d/longan/north_street2.c — 龍安：北街。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "北街");
    set("long", @LONG
北街到了這裡漸漸冷清，兩旁人家的門多半半掩著，簷下掛著一串串曬乾的魚，腥味混著柴煙，是湖邊小鎮過日子的味道。牆根蹲著幾隻瘦貓，盯著魚串一動也不動，看來等了不止一天。
LONG
    );
    set("exits", ([
        "south" : __DIR__"north_street",
        "east" : __DIR__"lane",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
