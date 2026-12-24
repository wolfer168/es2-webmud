// /d/pingyang/forest_path.c — 平陽山：林間小徑。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "林間小徑");
    set("long", @LONG
小徑在樹幹之間彎來繞去，一不留神便會走岔。幾棵老樹的樹皮上留著刀刻的記號，刻痕三橫一豎，有新有舊，看來是有人刻意留下來認路的。林子裡潮濕陰涼，一股腐葉的氣味揮之不去。
LONG
    );
    set("exits", ([
        "northeast" : __DIR__"woods",
        "west" : __DIR__"forest_edge",
    ]));
    set("detail/記號", "刀刻的三橫一豎，有的刻痕已經發黑，有的還露著白生生的木頭，看樣子常有人走這條路。");
    set("objects", ([
        __DIR__"npc/deer" : 3,
    ]));
    set("map/area", "平陽山麓");
    setup();
    replace_program(ROOM);
}
