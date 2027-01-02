// /d/sanyan/valley_bottom.c — 三煙谷：谷底。敘述：新寫。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "谷底");
    set("long", @LONG
山道到此落入谷底，地勢豁然平坦，四面山壁環抱，谷中瀰漫著一層終年不散的薄煙，帶著刺鼻的硫磺氣味。幾處地面泛著黃白色的結晶，寸草不生，往西北望去，高處的岩壁上有一道裂口正冒著白煙。
LONG
    );
    set("exits", ([
        "south" : "/d/sanyan/valley_road4",
        "northwest" : "/d/sanyan/sanyan",
        "northeast" : "/d/sanyan/hill_trail1",
        "east" : "/d/sanyan/mountain_road",
    ]));
    set("detail/結晶", "地上的黃白色結晶一碰就碎﹐湊近一聞﹐硫磺味嗆得人直皺眉頭。");
    set("outdoors", "sanyan");
    set("map/area", "三煙谷");
    setup();
    replace_program(ROOM);
}
