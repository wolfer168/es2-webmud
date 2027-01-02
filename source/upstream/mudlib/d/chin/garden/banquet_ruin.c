// /d/chin/garden/banquet_ruin.c — 宴臺遺址（青邪宮後花園，新寫）。設計文件：docs/AREA_CHIN_WAR.md；由 tools/build_chin_garden.py 產生。

#include <ansi.h>
#include <room.h>

inherit ROOM;

void create()
{
    set("short", "宴臺遺址");
    set("long", @LONG
這裡原本搭著一座宴臺，如今只剩幾根燒得焦黑的樑柱，歪歪斜斜地撐著半片屋頂。臺上的長案翻倒一地，酒罈的碎片混著白骨散在各處，正中一張太師椅卻擺得端端正正，椅背上釘著三柄斷劍。
LONG
    );
    set("detail/斷劍", "三柄劍都只剩半截，劍柄的樣式各不相同，劍穗早已爛光，看得出原本是三個不同門派的佩劍。");
    set("exits", ([
        "east" : __DIR__"broken_bridge",
        "northwest" : __DIR__"bamboo",
        "north" : __DIR__"pavilion",
    ]));
    set("outdoors", "chin");
    set("chin_garden", 1);    // 戰事的鬼物不進後花園
    set("map/area", "青邪宮");
    set("map/layer", "後花園");
    setup();
    replace_program(ROOM);
}
