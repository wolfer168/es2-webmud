// /d/lingyun/ly_terrace.c — 靈雲觀：正殿前。敘述：新寫。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "正殿前");
    set("long", @LONG
一座白石丹墀高出地面三尺，欄杆圍成一圈，正殿就坐落在丹墀之上，飛簷斗拱，殿門敞開，香煙從門內裊裊飄出。殿前一口大香爐鑄著「靈雲觀」三字，旁邊立著一塊石碑，密密刻著幾條觀規。
LONG
    );
    set("exits", ([
        "south" : "/d/lingyun/ly_court",
        "east" : "/d/lingyun/ly_library",
        "enter" : "/d/lingyun/ly_hall",
    ]));
    set("detail/石碑", "石碑上密密刻著觀規數條﹐頭一條寫的是：「入觀者不得喧嘩﹐不得持兵刃入正殿。」");
    set("outdoors", "lingyun");
    set("map/area", "靈雲觀");
    setup();
    replace_program(ROOM);
}
