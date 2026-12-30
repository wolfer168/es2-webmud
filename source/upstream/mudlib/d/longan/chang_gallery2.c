// /d/longan/chang_gallery2.c — 龍安：張府側廊。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "張府側廊");
    set("long", @LONG
長廊兩側的木窗都釘死了，只從板縫裡漏進幾絲光，照見地上一層薄薄的灰塵。灰塵上有一行新鮮的腳印，步子又碎又急，一路往廊的深處去，不像是主人家，倒像是怕被人撞見。
LONG
    );
    set("exits", ([
        "east" : __DIR__"chang_gallery",
        "west" : __DIR__"chang_gallery3",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
