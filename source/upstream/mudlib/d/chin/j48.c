// /d/chin/j48.c — 綠沼（J48）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_touch", "touch");
}

/* touch 綠沼：引出鬼臉蟾（鬼臉蟾 NPC 做好後才會出現，還沒做時只有那段描述）。 */
#define TOAD "/d/chin/npc/ghost_toad"

int do_touch(string arg)
{
    object me = this_player(), toad;

    if( arg != "綠沼" ) return notify_fail("你要摸什麼？\n");
    if( me->is_busy() || me->is_fighting() )
        return notify_fail("你現在沒有辦法這麼做。\n");
    tell_object(me, "你把右手按在綠沼的表面……你似乎感到有什麼東西爬上了你的手背！\n");
    message("vision", me->name() + "伸手按向綠沼的表面。\n", this_object(), ({ me }));
    if( file_size(TOAD + ".c") > 0 && !objectp(present("ghost toad", this_object())) ) {
        toad = new(TOAD);
        toad->move(this_object());
        tell_room(this_object(), "一隻鬼臉蟾從泥沼裡爬了出來！\n");
    }
    return 1;
}


void create()
{
    set("short", "綠沼");
    set("long", @LONG
你使出九牛二虎之力朝這裡鑽了進來，你發現這裡的青霉味更加重了。你伸手可及的地面上有著一窪看來並不很深的綠色泥沼，濃厚難聞的青霉味便是從那裡傳來……泥沼的周圍有著一些小動物的屍體與骸骨，這種景象加上難以忍受的霉臭不禁令你感到有些可怖！
LONG
    );
    set("detail/綠沼", "一潭深綠色的臭泥沼，你看不出它有多深……若你膽子夠大可以試著去觸碰 (touch) 它。");
    set("exits", ([
        "southeast" : __DIR__"l50",
    ]));
    set("map/area", "青邪宮");
    setup();
}
