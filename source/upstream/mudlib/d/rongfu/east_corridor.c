// /d/rongfu/east_corridor.c — 榮府：東廊。敘述：新寫。
// 設計：專案設計頁 rongfu/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_RONGFU.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "東廊");
    set("long", @LONG
迴廊曲曲折折，朱紅廊柱一根接著一根，簷下垂著一排竹簾，廊外是一方小小的天井。一股苦澀的藥味從廊的盡頭飄過來，混著炭火的煙氣，越往裡越濃，隱約還聽得見爐火呼呼作響。
LONG
    );
    set("exits", ([
        "west" : "/d/rongfu/front_yard",
        "east" : "/d/rongfu/alchemy_room",
    ]));
    set("map/area", "榮府");
    setup();
    replace_program(ROOM);
}
