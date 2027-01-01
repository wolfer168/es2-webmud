// /d/xueshan/village_w.c — 雪嶺村：村西。敘述：新寫。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>


inherit ROOM;

void create()
{
    set("short", "村西");
    set("long", @LONG
村子西頭的屋舍漸漸稀落，幾間木屋背倚著山壁，簷下垂著長長的冰柱。西北邊一條雪道順著山勢盤旋而上，沒入雪山的雲霧之中，道口插著一根褪了色的布條，在寒風中獵獵作響。
LONG
    );
    set("exits", ([
        "east" : "/d/xueshan/inn_front",
        "west" : "/d/xueshan/hut",
        "south" : "/d/xueshan/hunter_home",
        "northwest" : "/d/xueshan/snow_road",
    ]));
    set("outdoors", "snow");
    set("map/area", "雪嶺村");
    setup();
    replace_program(ROOM);
}
