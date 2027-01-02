// /d/sanyan/stone_steps.c — 三煙谷：石階。敘述：新寫。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "石階");
    set("long", @LONG
山道在這裡鑿成一級級粗糙的石階，沿著岩壁往上攀去，階面留著密密的鑿痕，看得出是有人特意開出來的。石階旁的岩縫裡也滲出一縷細細的白煙，不比下頭那處山縫壯觀，卻把附近的石頭熏得一片暗黃。
LONG
    );
    set("exits", ([
        "southeast" : "/d/sanyan/sanyan",
        "northwest" : "/d/sanyan/gold_cave",
    ]));
    set("outdoors", "sanyan");
    set("map/area", "三煙谷");
    setup();
    replace_program(ROOM);
}
