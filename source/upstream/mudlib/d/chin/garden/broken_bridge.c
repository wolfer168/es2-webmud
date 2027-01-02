// /d/chin/garden/broken_bridge.c — 斷橋（青邪宮後花園，新寫）。設計文件：docs/AREA_CHIN_WAR.md；由 tools/build_chin_garden.py 產生。

#include <ansi.h>
#include <room.h>

inherit ROOM;

void create()
{
    set("short", "斷橋");
    set("long", @LONG
一座九曲石橋從中斷成兩截，橋下的荷池早已乾涸，池底的淤泥龜裂成一塊塊硬殼。裂縫之間插著不少刀劍，有的只剩半截，有的連柄帶鞘，東倒西歪地指著天，像一池收不回去的殘荷。
LONG
    );
    set("exits", ([
        "south" : __DIR__"waste_garden",
        "west" : __DIR__"banquet_ruin",
    ]));
    set("outdoors", "chin");
    set("chin_garden", 1);    // 戰事的鬼物不進後花園
    set("map/area", "青邪宮");
    set("map/layer", "後花園");
    setup();
    replace_program(ROOM);
}
