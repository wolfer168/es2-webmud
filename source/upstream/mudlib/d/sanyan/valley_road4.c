// /d/sanyan/valley_road4.c — 三煙谷：谷底山道。敘述：新寫。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "谷底山道");
    set("long", @LONG
兩壁在這裡忽然退開，讓出一片亂石堆疊的坡地，石堆間散著成堆的白骨，有獸骨，也有幾片破爛的衣角。幾塊大石底下被扒出了深深的窩，窩裡鋪著乾草與獸毛，腥臊之氣濃得化不開，顯然是狼群的巢穴。
LONG
    );
    set("exits", ([
        "south" : "/d/sanyan/valley_road3",
        "north" : "/d/sanyan/valley_bottom",
    ]));
    set("objects", ([
        "/d/sanyan/npc/wild_wolf" : 5,
    ]));
    set("detail/白骨", "白骨有大有小﹐多半是山羊、野兔的骨頭﹐其間夾著幾片破布﹐看來也有走錯路的人葬身在此。");
    set("outdoors", "sanyan");
    set("map/area", "三煙谷");
    setup();
    replace_program(ROOM);
}
