// /d/xueshan/ridge.c — 雪山：雪嶺坡頂。敘述：新寫。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>


inherit ROOM;

void create()
{
    set("short", "雪嶺坡頂");
    set("long", @LONG
爬上坡頂，冷風迎面撲來，吹得人幾乎睜不開眼。往下望去，嶺後一處山坳裡擠著幾十間低矮的木屋，屋頂壓著厚厚的積雪，幾縷炊煙從煙囪裡裊裊升起，在一片白茫茫之中，顯得格外溫暖。
LONG
    );
    set("exits", ([
        "eastdown" : "/d/xueshan/slope",
        "westdown" : "/d/xueshan/village_gate",
    ]));
    set("outdoors", "snow");
    set("map/area", "雪山");
    setup();
    replace_program(ROOM);
}
