// /d/pingyang/watchtower.c — 平陽山：望樓。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>
#include "/d/pingyang/pingyang.h"

inherit ROOM;

varargs string look_firewood(mixed unused)
{
    if( PINGYANG_WAR_D->query_line() == "jia" )
        return "柴堆已經點著了，烈焰竄起一丈多高，黑煙滾滾直上半空，整座山寨都看得見。";
    return "澆過油的乾柴堆得半人高，一點就著，是報警用的烽火。";
}

void create()
{
    set("short", "望樓");
    set("long", @LONG
望樓高高地挑在崖邊，樓頂砌著一座石台，台上堆滿了澆過油的乾柴，柴堆旁擱著火鐮火石。極目北望，官道細得像一根灰線，線的盡頭隱約插著一面黑底紅邊的軍旗。
LONG
    );
    set("exits", ([
        "east" : __DIR__"upper_camp",
    ]));
    set("detail/柴堆", (: look_firewood :));
    set("detail/烽火", (: look_firewood :));
    set("map/area", "平陽寨");
    set("map/layer", "上寨");
    setup();
}
