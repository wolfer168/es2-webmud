// /d/pingyang/rock_ridge.c — 平陽山：亂石崗。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "亂石崗");
    set("long", @LONG
一片光禿禿的石崗，大大小小的亂石散了滿地，石縫裡只長得出幾叢枯黃的硬草。崗子南邊陡然低了下去，是道乾涸的河溝，溝沿有一段土坡被人踩塌了，碎土一路滑到溝底。
LONG
    );
    set("exits", ([
        "west" : __DIR__"wild_path",
        "southdown" : __DIR__"gully1",
    ]));
    set("detail/土坡", "溝沿的土被踩塌了一大片，碎土一路滑到溝底，順著坡往下溜 (southdown) 倒也不難。");
    set("map/area", "平陽山麓");
    setup();
    replace_program(ROOM);
}
