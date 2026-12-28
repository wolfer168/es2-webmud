// /d/wele/road_s2.c — 白象寺：十里長亭。敘述新寫（使用者確認，2026-12-24）。
// 區域文件見 docs/AREA_WELE.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "十里長亭");
    set("long", @LONG
官道旁立著一座歇腳的長亭，四根木柱撐起灰瓦，亭裡擺著幾條長凳，凳面被往來行人坐得油亮。亭柱上刻滿了南來北往的旅人留下的字句，有送別的詩，也有記帳似的歪斜字跡。亭外一株老柳垂下長枝，替亭子擋去了半邊風塵。
LONG
    );
    set("exits", ([
        "northeast" : __DIR__"road_s1",
        "southwest" : __DIR__"road_s3",
    ]));
    set("objects", ([
        __DIR__"npc/peddler" : 1,
        "/d/npc/ghost/wandering_soul" : 1,
    ]));
    set("detail/亭柱", "亭柱上密密麻麻刻滿了字，有一行寫著「此去兆隱，前程珍重」，另一行卻只歪歪斜斜地記著「欠酒錢三十文」，也不知欠的是誰。");
    set("map/area", "水嵐縣");
    setup();
    replace_program(ROOM);
}
