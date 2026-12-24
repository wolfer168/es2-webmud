// /d/pingyang/forest_edge.c — 平陽山：林緣。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "林緣");
    set("long", @LONG
樹木到這裡漸漸稀了，眼前豁然開朗，一座蒼青色的大山橫在北邊，山勢陡峭，半腰以上隱約可見一層層的木柵與屋簷，依著山勢疊了上去。山風從坡上吹下來，帶著淡淡的柴煙味。
LONG
    );
    set("exits", ([
        "east" : __DIR__"forest_path",
        "west" : __DIR__"s_road",
    ]));
    set("objects", ([
        __DIR__"npc/robber" : 1,
    ]));
    set("map/area", "平陽山麓");
    setup();
    replace_program(ROOM);
}
