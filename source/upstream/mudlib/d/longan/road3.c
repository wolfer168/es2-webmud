// /d/longan/road3.c — 龍安：荒坡官道。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "荒坡官道");
    set("long", @LONG
這一段官道穿過一片荒坡，坡上的野草長得比人腰還高，草叢裡不時傳出窸窸窣窣的聲響，也不知是野兔還是蛇。路邊倒著一座殘破的界碑，碑上的字被青苔吃去大半，只依稀辨得出「水嵐」兩字。
LONG
    );
    set("exits", ([
        "northwest" : __DIR__"road2",
        "southeast" : __DIR__"road4",
    ]));
    set("map/area", "龍安官道");
    setup();
    replace_program(ROOM);
}
