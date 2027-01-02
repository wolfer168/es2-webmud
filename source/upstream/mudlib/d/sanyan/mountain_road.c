// /d/sanyan/mountain_road.c — 三煙谷：山道。敘述：新寫。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "山道");
    set("long", @LONG
從谷底往東走沒多遠，煙氣便淡了，一條青石小路沿著山腳鋪開，石縫間長著細細的青苔。路邊一道石階往東面的山坡攀上去，階口立著半人高的石碑，刻著「靈雲」二字，筆鋒清峻，透著幾分出塵之氣。
LONG
    );
    set("exits", ([
        "west" : "/d/sanyan/valley_bottom",
        "eastup" : "/d/lingyun/ly_steps",
    ]));
    set("detail/石碑", "半人高的青石碑﹐刻著「靈雲」二字﹐碑腳擺著幾支燒盡的線香。");
    set("outdoors", "sanyan");
    set("map/area", "三煙谷");
    setup();
    replace_program(ROOM);
}
