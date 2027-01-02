// /d/sanyan/post_front.c — 三煙谷：驛館前。敘述：新寫。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "驛館前");
    set("long", @LONG
小徑盡頭的平地上立著一座燒得焦黑的驛館，屋頂塌了大半，只剩幾根黑炭似的樑柱斜斜撐著，門框歪在一邊，倒還勉強進得去。門前的拴馬石樁還在，石槽裡積著一層黑灰，四下靜悄悄的，聽不見半點人聲。
LONG
    );
    set("exits", ([
        "northwest" : "/d/sanyan/hill_trail2",
        "enter" : "/d/sanyan/post_house",
    ]));
    set("outdoors", "sanyan");
    set("map/area", "三煙谷");
    setup();
    replace_program(ROOM);
}
