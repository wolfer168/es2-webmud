// /d/sanyan/valley_road2.c — 三煙谷：谷底山道。敘述：新寫。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "谷底山道");
    set("long", @LONG
山道在這裡拐了個彎，兩旁的土坡漸漸換成灰黑的岩壁，石縫裡卡著幾撮灰褐色的獸毛。路邊散著幾根啃得乾乾淨淨的獸骨，骨頭上還留著細密的齒痕，草叢深處不時傳來窸窣的聲響。
LONG
    );
    set("exits", ([
        "south" : "/d/sanyan/valley_road1",
        "northwest" : "/d/sanyan/valley_road3",
    ]));
    set("objects", ([
        "/d/sanyan/npc/wild_wolf" : 3,
    ]));
    set("outdoors", "sanyan");
    set("map/area", "三煙谷");
    setup();
    replace_program(ROOM);
}
