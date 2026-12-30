// /d/wuwei/road8.c — 武威軍營：官道岔口。房間敘述見 docs/AREA_WUWEI.md 第十節；
// 東南接平陽山（docs/AREA_PINGYANG.md），敘述最後一句是接路時補的；
// 西南接白象寺（docs/AREA_WELE.md），「一路通往京畿」改成「一路通往南方的兆隱縣」（使用者確認，2026-12-24）。
// 東邊接往龍安的官道（docs/AREA_LONGAN.md，使用者定案，2026-12-30：照舊站從這裡再走六格到龍安道）。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "官道岔口");
    set("long", @LONG
官道在這裡分出一條較窄的岔路，岔路盡頭的營門前高高插著軍旗，黑底紅邊，旗上斗大的「武」字老遠便看得見。官道主幹則繼續斜斜地向西南延伸，一路通往南方的兆隱縣。東南邊的荒草叢裡，倒有一條被人踩出來的小徑，歪歪斜斜地鑽進了遠處的野地裡。
LONG
    );
    set("exits", ([
        "northeast" : __DIR__"road7",
        "west" : __DIR__"gate",
        "southeast" : "/d/pingyang/wild_path",
        "southwest" : "/d/wele/road_s1",
        "east" : "/d/longan/road",
    ]));
    set("detail/小徑", "一條被人踩出來的小徑，從官道邊的荒草叢裡岔出去，彎彎扭扭地往東南的野地裡鑽。");
    set("map/area", "水嵐縣");
    setup();
    replace_program(ROOM);
}
