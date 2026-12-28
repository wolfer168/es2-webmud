// /d/luocheng/road.c — 羅城：荒草官道。敘述：新寫。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "荒草官道");
    set("long", @LONG
這原是一條鋪過碎石的官道﹐荒草從石縫裡長出來﹐高的已經沒過膝蓋。路旁立著一塊里程碑﹐刻的字磨得只剩一個「羅」字還認得出來。四下聽不見雞鳴犬吠﹐只有草葉沙沙作響﹐越往前走越覺得冷清。
LONG
    );
    set("exits", ([
        "west" : __DIR__"bridge",
        "east" : __DIR__"west_gate",
    ]));
    set("detail/里程碑", "里程碑上的字磨得厲害﹐只剩一個「羅」字還認得出來﹐底下的里數全糊成了一片。");
    set("objects", ([
        "/d/npc/wild_dog" : 3,
        "/d/npc/ghost/wandering_soul" : 1,
    ]));
    set("map/area", "羅城");
    setup();
    replace_program(ROOM);
}
