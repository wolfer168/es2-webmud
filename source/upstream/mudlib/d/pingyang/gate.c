// /d/pingyang/gate.c — 平陽山：寨門。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>
#include "/d/pingyang/pingyang.h"

inherit ROOM;

// 寨中突圍時寨門只進不出：玩家要等平陽寨這一邊歸零才出得去（docs/AREA_PINGYANG.md）。
int valid_leave(object me, string dir)
{
    if( dir == "westdown" && userp(me) && !wizardp(me) && PINGYANG_WAR_D->gate_locked() )
        return notify_fail("寨門早已用粗木槓死，門後刀槍林立，這會兒是出不去了。\n");
    return ::valid_leave(me, dir);
}

void create()
{
    set("short", "寨門");
    set("long", @LONG
一道木柵牆沿著山勢圍了過來，柵木一根根削得尖利，上頭還纏著荊棘。寨門兩側各起一座望樓，門楣上掛著一塊黑漆木牌，寫著「平陽寨」三個大字，筆力沉雄，不像出自草莽之手。抬頭望去，寨中屋舍一層高過一層，一路疊上了半山腰的崖壁。
LONG
    );
    set("exits", ([
        "westdown" : __DIR__"lookout",
        "north" : __DIR__"front_camp",
    ]));
    set("detail/木牌", "黑漆木牌上「平陽寨」三個字寫得端端正正，一筆一畫都透著軍中文書的規矩。");
    set("objects", ([
        __DIR__"npc/bandit" : 2,
    ]));
    set("map/area", "平陽寨");
    setup();
}
