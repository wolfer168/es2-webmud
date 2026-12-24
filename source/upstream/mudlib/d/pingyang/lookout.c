// /d/pingyang/lookout.c — 平陽山：暗哨。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "暗哨");
    set("long", @LONG
幾根粗木靠著山岩搭成一座矮矮的哨棚，棚壁上開了幾道窄窄的射孔，正好俯瞰著山腳的小路。棚邊的岩石被磨得光滑，坡勢往東陡然拔高，岩面上鑿出一溜腳窩，一路通向上方的木柵。
LONG
    );
    set("exits", ([
        "south" : __DIR__"scree",
        "eastup" : __DIR__"gate",
    ]));
    set("detail/腳窩", "岩面上鑿出一溜腳窩，順著往東邊攀 (eastup) 上去，就是木柵牆。");
    set("detail/射孔", "射孔開得又窄又斜，從外頭往裡看什麼也看不見，從裡頭往外看，山腳的小路卻一覽無遺。");
    set("objects", ([
        __DIR__"npc/robber" : 2,
    ]));
    set("map/area", "平陽山");
    setup();
    replace_program(ROOM);
}
