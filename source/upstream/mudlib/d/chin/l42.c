// /d/chin/l42.c — 青邪宮（L42）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

string extra_room_desc()
{
    return
        "                       ◢ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █ ◣ \n"
        "                           █ █ █               █ █ █ \n"
        "  ┌ ─ ┐   ┌ ─ ┐   ┌ ─ ┐   ┌ ─ ┐   ┌ ─ ┐   ┌ ─ ┐   ┌ ─ ┐   ┌ ─ ┐   ┌ ─ ┐   ┌ ─ ┐ \n"
        "─ ┘ □ └ ─ ┘ □ └ ─ ┘ □ └ ─ ┘ □ └ ─ ┘ □ └ ─ ┘ □ └ ─ ┘ □ └ ─ ┘ □ └ ─ ┘ □ └ ─ ┘ □ └ \n"
        "▇  ▇ ┌ ─ ─ ─ ─ ─ ─ ─ ┐ ▇ ▇  ╭ ═ ═ ═ ═ ═ ═ ═ ═ ═ ═ ╮  ▇ ▇ ┌ ─ ─ ─ ─ ─ ─ ─ ┐ ▇  ▇ \n"
        " ▇ ▇ │               │ ▇  ▇ ║     ╲         ╱     ║ ▇  ▇ │               │ ▇ ▇  \n"
        "▇  ▇ │    威鎮九域   │ ▇ ▇  ║      │   青  │      ║  ▇ ▇ │    氣撼四方   │ ▇  ▇ \n"
        " ▇ ▇ │     惡殘天    │ ▇  ▇ ║    ◎ │   邪  │ ◎    ║ ▇  ▇ │     螻蟻地    │ ▇ ▇  \n"
        "▇  ▇ │               │ ▇ ▇  ║      │   宮  │      ║  ▇ ▇ │               │ ▇  ▇ \n"
        "▇  ▇ └ ─ ─ ─ ─ ─ ─ ─ ┘ ▇ ▇  ║      │       │      ║  ▇ ▇ └ ─ ─ ─ ─ ─ ─ ─ ┘ ▇  ▇ \n"
        ;
}

void create()
{
    set("short", "青邪宮");
    set("long", @LONG

LONG
    );
    set("exits", ([
        "eastup" : __DIR__"n40",
        "eastdown" : __DIR__"n44",
    ]));
    set("outdoors", "chin");
    set("map/area", "青邪宮");
    setup();
}
