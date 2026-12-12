// /d/wuwei/kitchen.c — 武威軍營：伙房。房間敘述見 docs/AREA_WUWEI.md 第十節。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "伙房");
    set("long", @LONG
灶臺一字排開，幾口大鐵鍋大得能容下整頭的豬，蒸籠疊得比人還高，熱氣騰騰。案板上刀痕縱橫，木桶裡盛滿清水與切好的菜蔬，油煙與麵食的香味混在一處，吵吵嚷嚷的，倒也教人踏實。
LONG
    );
    set("exits", ([
        "south" : __DIR__"road_w",
        "west" : __DIR__"granary",
    ]));
    set("no_fight", 1);   // 安全區（使用者指示，2026-11-27）
    set("objects", ([
        "/d/wuwei/npc/lao_chung" : 1,
    ]));
    set("map/area", "武威軍營");
    setup();
}

varargs int do_look(object me, string arg)
{
    if( arg == "布靴" ) {
        write("牆角整齊地擺著一排雜役換下的布靴，\n"
              "鞋底都是平平整整的軟底，沒有鐵釘。\n");
        return 1;
    }
    return ::do_look(me, arg);
}
