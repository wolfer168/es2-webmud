// /d/chin/garden/altar.c — 祭壇（青邪宮後花園，新寫）。設計文件：docs/AREA_CHIN_WAR.md；由 tools/build_chin_garden.py 產生。

#include <ansi.h>
#include <room.h>

inherit ROOM;

#define WAR_D "/daemon/misc/chin_war_d"
#define GATE_SECS 600    // 石門開著的時間（秒）

void init()
{
    ::init();
    add_action("do_sacrifice", "sacrifice");
}

/* sacrifice 虎心：把破蠡的虎心（/d/chin/npc/obj/tiger_heart）按進凹槽，重開青邪封鬼之役。
   只要有虎心就能開；戰事進行中要等有結果才能再開，沒有冷卻（使用者指示，2027-01-03）。
   虎心會用掉。醞釀、廣播、開戰都在 /daemon/misc/chin_war_d。 */
int do_sacrifice(string arg)
{
    object me = this_player(), heart;

    if( !arg ) return notify_fail("你要拿什麼獻祭？\n");
    heart = present(arg, me);
    if( !objectp(heart) ) return notify_fail("你身上沒有這樣東西。\n");
    if( me->is_busy() || me->is_fighting() )
        return notify_fail("你現在沒有辦法這麼做。\n");
    if( base_name(heart) != "/d/chin/npc/obj/tiger_heart" ) {
        tell_object(me, "你把" + heart->name() + "放進凹槽比了比﹐祭壇上的刻紋一點動靜也沒有。\n");
        return 1;
    }
    if( !WAR_D->can_start() ) {
        tell_object(me, "壇上的刻紋還淌著虎血﹐四下陰風未息﹐這會兒再獻祭也無濟於事。\n");
        return 1;
    }
    destruct(heart);
    WAR_D->start_brew(me, this_object());
    return 1;
}

void create()
{
    set("short", "祭壇");
    set("long", @LONG
後院的盡頭是一片平整的空地，正中立著一座青石祭壇，壇面刻滿了彎彎曲曲的紋路，正中有一個碗口大的凹槽，槽底積著一層暗紅的舊漬。空地四周聽不見一點蟲聲，腳下的石板隱隱透出一股寒意。
LONG
    );
    set("detail/祭壇", "壇側刻著一頭伏地的猛虎，虎口大張，正對著壇面的凹槽。");
    set("detail/凹槽", "凹槽大小正好放得下一顆心，看來是拿來獻祭 (sacrifice) 用的。");
    set("exits", ([
        "east" : __DIR__"wing_room",
    ]));
    set("outdoors", "chin");
    set("chin_garden", 1);    // 戰事的鬼物不進後花園
    set("map/area", "青邪宮");
    set("map/layer", "後花園");
    setup();
}
