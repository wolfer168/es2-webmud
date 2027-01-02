// /d/chin/garden/garden_gate.c — 後花園入口（青邪宮後花園，新寫）。設計文件：docs/AREA_CHIN_WAR.md；由 tools/build_chin_garden.py 產生。

#include <ansi.h>
#include <room.h>

inherit ROOM;

void create()
{
    set("short", "後花園入口");
    set("long", @LONG
一道月洞門塌了半邊，門楣上的磚雕花鳥被削去了頭，只剩一截截細腳還攀在枝上。門後原是青邪宮的後花園，如今荒草沒膝，草間隱約露出翻倒的石凳與散落的杯盤，彷彿一場宴席散得極其倉促。
LONG
    );
    set("exits", ([
        "south" : __DIR__"bronze_path",
        "north" : __DIR__"waste_garden",
    ]));
    set("outdoors", "chin");
    set("chin_garden", 1);    // 戰事的鬼物不進後花園
    set("map/area", "青邪宮");
    set("map/layer", "後花園");
    setup();
    replace_program(ROOM);
}
