// /d/chin/h12.c — 庭院盡頭（H12）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_jump", "jump");
}

/* jump 古井：跳進井底（J12）。 */
int do_jump(string arg)
{
    object me = this_player();

    if( arg != "古井" ) return notify_fail("你要往哪裡跳？\n");
    if( me->is_busy() || me->is_fighting() )
        return notify_fail("你現在沒有辦法這麼做。\n");
    tell_object(me, "你探頭望了望黑黝黝的井口，深吸一口氣，縱身跳了下去。\n");
    message("vision", me->name() + "縱身跳進了古井。\n", this_object(), ({ me }));
    if( !me->move(__DIR__"j12") ) return 1;
    // 初出江湖、身法又差的人（等級 1，或閃躲不到 30），落地時會先撞暈（使用者指示，2027-01-02，照舊站）。
    if( me->query_level() <= 1 || me->query_skill("dodge", 1) < 30 ) {
        message_vision("$N半空中沒能在井壁上借到力，一頭栽進爛泥裡，眼前一黑，昏了過去。\n", me);
        me->unconcious();
        return 1;
    }
    message("vision", me->name() + "從上頭跳了下來，落在爛泥裡。\n", environment(me), ({ me }));
    return 1;
}


void create()
{
    set("short", "庭院盡頭");
    set("long", @LONG
這裡是庭院的盡頭，庭院東側是一個頹圮的石亭，石亭四周因久年罕無人跡故顯得塵泥不堪，你見到這裡四壁築滿了近二十尺高的土牆，土牆壁因古舊而有點剝落，在庭院另一個不起眼的角落有著一個古井。
LONG
    );
    set("detail/古井", "一口年代久遠的古井，井口爬滿青苔，向下望去黑黝黝的不見底，似乎可以跳 (jump) 下去。");
    set("exits", ([
        "south" : __DIR__"h14",
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
}
