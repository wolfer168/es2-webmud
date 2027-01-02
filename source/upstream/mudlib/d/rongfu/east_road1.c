// /d/rongfu/east_road1.c — 榮府：東郊官道。敘述：新寫。
// 設計：專案設計頁 rongfu/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_RONGFU.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "東郊官道");
    set("long", @LONG
出了風城東街，腳下的青石板換成夯得結實的黃土路，兩旁栽著一排白楊，枝葉在頭頂交成一片濃蔭。往來多是運貨的騾車與趕路的行商，車轍深深淺淺地壓在路面上，遠處天山的峰頂藏在雲霧裡，若隱若現。
LONG
    );
    set("exits", ([
        "west" : "/d/fengcheng/east_street2",
        "east" : "/d/rongfu/east_road2",
    ]));
    set("map/area", "榮府");
    setup();
    replace_program(ROOM);
}
