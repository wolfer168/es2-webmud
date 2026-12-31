// /d/longan/tower_front.c — 龍安：妖塔外。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "妖塔外");
    set("long", @LONG
一座七層石塔孤零零地立在荒坡上，塔身黑得發亮，像被煙燻過，又像浸過什麼東西。四周寸草不生，泥地是暗紅色的，踩上去黏黏的不肯放鞋底。塔門半掩，門楣上貼滿層層疊疊的黃符，最底下那幾張早已褪成了血色。
LONG
    );
    set("exits", ([
        "west" : __DIR__"villa_gate",
        "north" : __DIR__"tower/f1_bone_passage",
    ]));
    set("objects", ([
        __DIR__"npc/tower_bonze" : 4,
    ]));
    set("map/area", "龍安鎮");
    setup();
}

// 鎮上遊蕩的鬼魂不會晃進塔裡（塔門一進一出都擋鬼魂，使用者指示，2026-12-31）。
int valid_leave(object me, string dir)
{
    if( dir == "north" && !userp(me) && me->query("life_form") == "ghost" ) return 0;
    return ::valid_leave(me, dir);
}
