// /d/longan/lakeside_path.c — 龍安：湖畔小路。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "湖畔小路");
    set("long", @LONG
出了牌坊，小路沿著湖岸斜斜往東南去，路邊的蘆葦長得比人還高，把湖面遮得若隱若現。蘆葦叢裡不時有水鳥驚起，撲棱棱飛過頭頂，叫聲在空曠的湖面上傳得老遠，久久不散。
LONG
    );
    set("exits", ([
        "northwest" : __DIR__"south_street2",
        "southeast" : __DIR__"lakeside_path2",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
