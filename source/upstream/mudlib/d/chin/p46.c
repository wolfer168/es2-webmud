// /d/chin/p46.c — 山洞前廣場（P46）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "山洞前廣場");
    set("long", @LONG
這是一塊很寬闊的大廣場，廣場的四周散布著一些零零散散的小石塊。你見到許多的門派聚集在這，來往的人群如車水馬龍般絡繹不絕，大隊的人馬沿著上山的小路快步走著，各門各派各幫各寨的掌門、龍頭、幫主、嘍囉、弟子的臉上都露出興奮的表情，好像對於這場青邪宮三十年的禁地約，有著某種很深切的期待！
LONG
    );
    set("exits", ([
        "northup" : __DIR__"p44",
        "east" : __DIR__"r46",
        "southwest" : __DIR__"n48",
    ]));
    set("objects", ([
        "/d/chin/npc/jia_qiu_yu" : 1,
        "/d/chin/npc/hsu_xiao_er" : 1,
    ]));
    set("outdoors", "chin");
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
