// /d/chin/v46.c — 驛馬車（V46）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "驛馬車");
    set("long", @LONG
一輛結實的大馬車停在路中央，車身漆成暗褐色，車篷用厚厚的油布罩著，邊角已被風塵磨得發白。拉車的馬安靜地低著頭嚼著草料，馬蹄偶爾輕刨著地面，車轅上的銅鈴也跟著叮噹作響。
LONG
    );
    set("exits", ([
        "north" : __DIR__"v44",
        "south" : __DIR__"v48",
    ]));
    set("objects", ([
        "/d/chin/npc/chin_chao_tian" : 1,
        "/d/chin/npc/liu_shang_min" : 1,
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
