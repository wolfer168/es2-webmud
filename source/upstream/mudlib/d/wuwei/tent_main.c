// /d/wuwei/tent_main.c — 武威軍營：中軍大帳。房間敘述見 docs/AREA_WUWEI.md 第十節。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "中軍大帳");
    set("long", @LONG
大帳以粗布與牛皮撐成，帳頂高高聳起，正中擺著一張寬大的虎皮帥案，案上攤著幾卷軍報與一枚銅印。帳壁懸著一幅舊地圖，邊角被摩挲得起了毛。帳內肅靜，連呼吸都不由放輕，想來每一道軍令都是由此發出。
LONG
    );
    set("exits", ([
        "south" : __DIR__"road_c",
        "east" : __DIR__"tent_staff",
        "up" : __DIR__"tower",
    ]));
    set("objects", ([
        "/d/wuwei/npc/tsung_dingyuan" : 1,
    ]));
    set("map/area", "武威軍營");
    setup();
    replace_program(ROOM);
}
