// /d/sanyan/valley_road1.c — 三煙谷：谷底山道。敘述：新寫。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "谷底山道");
    set("long", @LONG
出了康平村的木柵，一條碎石山道夾在兩面土坡之間往谷裡伸去，路面被山水沖出一道道淺溝。坡上的野草長得半人高，草葉沙沙作響，空氣裡隱隱帶著一絲說不出的酸味，越往裡走越是明顯。
LONG
    );
    set("exits", ([
        "south" : "/d/kangping/valley_mouth",
        "north" : "/d/sanyan/valley_road2",
    ]));
    set("outdoors", "sanyan");
    set("map/area", "三煙谷");
    setup();
    replace_program(ROOM);
}
