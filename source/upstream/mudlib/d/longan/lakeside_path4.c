// /d/longan/lakeside_path4.c — 龍安：湖灣。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "湖灣");
    set("long", @LONG
湖岸在這裡往西凹進去一大片，形成一個小小的水灣，灣裡的水色比別處深了許多，黑沉沉的看不見底。岸邊幾塊大石被水沖得光滑，石上刻著些祈願的字句，有的求豐收，有的求平安，有的只寫了一個「龍」字。
LONG
    );
    set("exits", ([
        "north" : __DIR__"lakeside_path3",
        "south" : __DIR__"lakeside_path5",
        "west" : __DIR__"lakeshore",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
