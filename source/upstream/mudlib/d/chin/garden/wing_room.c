// /d/chin/garden/wing_room.c — 廂房（青邪宮後花園，新寫）。設計文件：docs/AREA_CHIN_WAR.md；由 tools/build_chin_garden.py 產生。

#include <ansi.h>
#include <room.h>

inherit ROOM;

void create()
{
    set("short", "廂房");
    set("long", @LONG
一排廂房沿著院牆排開，門窗全被打爛，屋裏的床榻桌椅翻倒一地。門框上留著幾道又深又長的爪痕，從門楣一直拖到門檻，每一道都比人的手掌還寬，看得出抓它的不是尋常野獸。
LONG
    );
    set("detail/爪痕", "爪痕很深，一道一道刮進了木頭裏，邊緣焦黑，像是被什麼滾燙的東西抓過。");
    set("exits", ([
        "south" : __DIR__"stone_yard",
        "west" : __DIR__"altar",
        "east" : __DIR__"side_yard",
    ]));
    set("outdoors", "chin");
    set("chin_garden", 1);    // 戰事的鬼物不進後花園
    set("map/area", "青邪宮");
    set("map/layer", "後花園");
    setup();
    replace_program(ROOM);
}
