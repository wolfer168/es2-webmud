// /d/xueshan/village_gate.c — 雪嶺村：雪嶺村口。敘述：新寫。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>


inherit ROOM;

void create()
{
    set("short", "雪嶺村口");
    set("long", @LONG
村口立著兩根粗大的木柱，柱頭掛著一副碩大的鹿角和幾串風乾的獸骨，風一吹便叮叮噹噹地響。這裡便是雪嶺村，村人世代靠打獵過活，家家門前都晾著獸皮，空氣中飄著一股淡淡的腥羶味。
LONG
    );
    set("exits", ([
        "eastup" : "/d/xueshan/ridge",
        "southdown" : "/d/xueshan/inn_front",
        "north" : "/d/xueshan/trail",
    ]));
    set("outdoors", "snow");
    set("map/area", "雪嶺村");
    setup();
    replace_program(ROOM);
}
