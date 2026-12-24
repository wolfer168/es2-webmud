// /d/pingyang/upper_camp.c — 平陽山：上寨。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "上寨");
    set("long", @LONG
上寨的屋舍全用山石砌成，牆厚窗小，比下兩層氣派得多。院子當中立著一根高高的旗杆，杆頂的大旗獵獵作響，旗上一個「義」字。從這裡往下看，整座山寨層層疊疊，盡在腳下。
LONG
    );
    set("exits", ([
        "eastdown" : __DIR__"plank_road",
        "north" : __DIR__"hall",
        "west" : __DIR__"watchtower",
    ]));
    set("detail/大旗", "大旗上一個「義」字，旗邊已經洗得發白，看得出用了許多年。");
    set("objects", ([
        __DIR__"npc/jen_ching_fei" : 1,
        __DIR__"npc/evil_bandit" : 1,
    ]));
    set("map/area", "平陽寨");
    set("map/layer", "上寨");
    setup();
    replace_program(ROOM);
}
