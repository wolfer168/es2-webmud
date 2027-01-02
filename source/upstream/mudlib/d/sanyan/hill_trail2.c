// /d/sanyan/hill_trail2.c — 三煙谷：山徑。敘述：新寫。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "山徑");
    set("long", @LONG
小徑穿過一片低矮的灌木，路邊石縫裡又冒出一縷白煙，是谷中三處煙口裡最小的一處，煙氣稀薄，一離地面便散了。近旁的灌木被熏得葉子焦黃，枝頭軟軟地垂著，再往前走，硫磺味才漸漸淡了下去。
LONG
    );
    set("exits", ([
        "south" : "/d/sanyan/hill_trail1",
        "southeast" : "/d/sanyan/post_front",
    ]));
    set("outdoors", "sanyan");
    set("map/area", "三煙谷");
    setup();
    replace_program(ROOM);
}
