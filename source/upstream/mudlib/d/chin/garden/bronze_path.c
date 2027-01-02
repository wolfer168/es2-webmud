// /d/chin/garden/bronze_path.c — 銅人道（青邪宮後花園，新寫）。設計文件：docs/AREA_CHIN_WAR.md；由 tools/build_chin_garden.py 產生。

#include <ansi.h>
#include <room.h>

inherit ROOM;

void create()
{
    set("short", "銅人道");
    set("long", @LONG
兩尊破舊的銅人一左一右立在路中，身上的漆早已剝盡，胸口各有一個被硬生生打穿的窟窿。銅人原本面朝北方，不知被什麼力道扭了半圈，如今直瞪著來路，像是當年守不住，回頭要把人攔下。
LONG
    );
    set("detail/銅人", "一尊銅鑄的武人，胸口被打穿了一個拳頭大的窟窿，窟窿邊緣的銅片全往外翻，像是被什麼東西從裡面硬生生撐開的。");
    set("exits", ([
        "south" : __DIR__"wild_path",
        "north" : __DIR__"garden_gate",
    ]));
    set("outdoors", "chin");
    set("chin_garden", 1);    // 戰事的鬼物不進後花園
    set("map/area", "青邪宮");
    set("map/layer", "後花園");
    setup();
    replace_program(ROOM);
}
