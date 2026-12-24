// /d/pingyang/scree.c — 平陽山：碎石坡。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "碎石坡");
    set("long", @LONG
一大片碎石鋪滿了山坡，踩上去便嘩啦啦往下滑，每一步都得先試過虛實。坡上孤零零地立著一株歪脖子松，樹幹被山風吹得斜向一邊，枝椏卻倔強地伸向坡頂，像一個不肯低頭的老兵。
LONG
    );
    set("exits", ([
        "southeast" : __DIR__"mountain_path",
        "north" : __DIR__"lookout",
    ]));
    set("map/area", "平陽山");
    setup();
    replace_program(ROOM);
}
