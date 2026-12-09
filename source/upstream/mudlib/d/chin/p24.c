// /d/chin/p24.c — 哭笑門賓客房（P24）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "哭笑門賓客房");
    set("long", @LONG
這是哭笑門用來接待賓客的華麗客房，你走進這只見客房的四周美麗奢侈到令你瞠目結舌！你聽著那群身著薄衫的妙齡婢女輕吟著令你心醉的江南小調，你簡直有點樂不思蜀了……客房的左側有個樓梯通往二樓及三樓的寢室……
LONG
    );
    set("exits", ([
        "west" : __DIR__"n24",
        "east" : __DIR__"r24",
        "up" : __DIR__"h24",
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
