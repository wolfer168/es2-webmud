// /d/pingyang/gully1.c — 平陽山：乾河溝。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "乾河溝");
    set("long", @LONG
溝底比兩岸低一人多高，土壁擋住了四下的視線，只聽得風從溝口灌進來，嗚嗚地響。腳下全是磨圓了的河卵石，踩上去喀啦作響，北邊的土壁上有幾個踩出來的腳窩。
LONG
    );
    set("exits", ([
        "northup" : __DIR__"rock_ridge",
        "south" : __DIR__"gully2",
    ]));
    set("detail/腳窩", "土壁上踩出來的幾個腳窩，踩著往北爬 (northup) 便回到亂石崗上。");
    set("map/area", "平陽山麓");
    setup();
    replace_program(ROOM);
}
