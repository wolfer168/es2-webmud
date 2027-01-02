// /d/rongfu/front_yard.c — 榮府：前院。敘述：新寫。
// 設計：專案設計頁 rongfu/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_RONGFU.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "前院");
    set("long", @LONG
前院以青石鋪地，打掃得一塵不染，兩側幾株羅漢松修剪得齊齊整整。東西各有一道迴廊通往府中深處，家丁捧著物事在廊下匆匆來去，腳步雖急，卻聽不見半點喧嘩。正北一座大廳飛簷高挑，廳前石階足有九級。
LONG
    );
    set("exits", ([
        "south" : "/d/rongfu/gate",
        "north" : "/d/rongfu/hall",
        "east" : "/d/rongfu/east_corridor",
        "west" : "/d/rongfu/west_corridor",
    ]));
    set("objects", ([
        "/d/rongfu/npc/manor_servant" : 2,
    ]));
    set("map/area", "榮府");
    setup();
    replace_program(ROOM);
}
