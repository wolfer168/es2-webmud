// /d/chin/l50.c — 山洞內（L50）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "山洞內");
    set("long", @LONG
洞壁愈往裏愈窄，濕冷的石面上凝著一層細密的水珠，腳下偶爾踢到一兩塊碎石，空洞的回聲便在黑暗裏滾出老遠。濃重的青霉味沉沉地壓在鼻尖，岔開的狹縫似乎通往更深更暗之處。
LONG
    );
    set("exits", ([
        "northwest" : __DIR__"j48",
        "southeast" : __DIR__"n52",
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
