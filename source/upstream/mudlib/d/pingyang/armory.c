// /d/pingyang/armory.c — 平陽山：軍械庫。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "軍械庫");
    set("long", @LONG
兵器架上排滿了刀槍弓箭，角落裡卻斜靠著幾架新紮的雲梯，梯身的竹子還泛著青色。一捆捆羽箭堆得半人高，旁邊碼著十幾罈封了口的火油，看來這些東西，不是拿來守山寨用的。
LONG
    );
    set("exits", ([
        "east" : __DIR__"mid_camp",
    ]));
    set("detail/雲梯", "竹子紮的雲梯，梯頭包著鐵皮，這種東西爬不上山崖，是拿來攻城攻營用的。");
    set("detail/火油", "罈口用泥封得嚴嚴實實，湊近了還聞得到一股刺鼻的油味。");
    set("objects", ([
        __DIR__"npc/fierce_bandit" : 1,
        "/d/npc/ghost/hikesibaba" : 1,
    ]));
    set("map/area", "平陽寨");
    set("map/layer", "中寨");
    setup();
    replace_program(ROOM);
}
