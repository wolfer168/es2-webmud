// /d/pingyang/mountain_path.c — 平陽山：山道。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "山道");
    set("long", @LONG
山道是在山壁上硬鑿出來的，石階高低不一，有的地方只是幾道淺淺凹痕，得側著身子才踩得穩。碎石不時從上方滾落，一路跳著掉進坡下的草叢，好半天才聽見落地的聲響。
LONG
    );
    set("exits", ([
        "southdown" : __DIR__"s_road",
        "northwest" : __DIR__"scree",
    ]));
    set("map/area", "平陽山");
    setup();
    replace_program(ROOM);
}
