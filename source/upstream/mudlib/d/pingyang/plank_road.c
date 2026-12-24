// /d/pingyang/plank_road.c — 平陽山：棧道。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "棧道");
    set("long", @LONG
棧道是一塊塊木板釘在崖壁木樁上鋪成的，寬不過兩尺，踩上去吱呀作響。外側是空蕩蕩的深谷，山風從谷底捲上來，吹得人衣袂翻飛。棧道到了盡頭，又往西攀上一段斜坡。
LONG
    );
    set("exits", ([
        "southdown" : __DIR__"mid_camp",
        "westup" : __DIR__"upper_camp",
    ]));
    set("map/area", "平陽寨");
    set("map/layer", "中寨");
    setup();
    replace_program(ROOM);
}
