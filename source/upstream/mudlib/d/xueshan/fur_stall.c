// /d/xueshan/fur_stall.c — 雪嶺村：皮貨攤。敘述：新寫。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>


inherit ROOM;

void create()
{
    set("short", "皮貨攤");
    set("long", @LONG
一座搭著油布頂棚的攤子，木架上層層疊疊掛滿了狐皮、狼皮、鹿皮，底下的竹筐裡堆著風乾的獸肉與藥材。獵戶們扛著獵物來這裡，換些鹽巴、米糧與鐵器回去，討價還價的聲音此起彼落。
LONG
    );
    set("exits", ([
        "north" : "/d/xueshan/inn_front",
    ]));
    set("objects", ([
        __DIR__"npc/fur_trader" : 1,
    ]));
    set("outdoors", "snow");
    set("map/area", "雪嶺村");
    setup();
    replace_program(ROOM);
}
