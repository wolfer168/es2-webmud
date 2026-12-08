// /d/chin/r28.c — 哭笑門側道（R28）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "哭笑門側道");
    set("long", @LONG
過道走到這頭漸漸安靜下來，牆上的粉漆斑駁剝落，露出底下深色的磚。這一帶多是安置外來賓客的側房，門板厚實，隔著門隱約能聽見低低的說話聲，卻聽不真切在談些什麼。
LONG
    );
    set("exits", ([
        "north" : __DIR__"r26",
        "east" : __DIR__"t28",
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
