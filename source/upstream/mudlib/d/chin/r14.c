// /d/chin/r14.c — 爛泥塘（R14）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_whistle", "whistle");
}

/* whistle：吹口哨叫泥塘裡的老牛（老牛 NPC 做好後會被叫出來，還沒做時只有一段描述）。 */
#define OX "/d/chin/npc/old_ox"

int do_whistle(string arg)
{
    object me = this_player(), ox;

    if( me->is_busy() || me->is_fighting() )
        return notify_fail("你現在沒有辦法這麼做。\n");
    tell_object(me, "你撮起嘴唇吹了一聲響亮的口哨。\n");
    message("vision", me->name() + "撮起嘴唇吹了一聲響亮的口哨。\n", this_object(), ({ me }));
    if( file_size(OX + ".c") < 0 ) {
        tell_room(this_object(), "泥塘裡的老牛懶洋洋地抬了抬眼皮，哞了一聲，又把頭埋回泥裡去了。\n");
        return 1;
    }
    if( !objectp(present("old ox", this_object())) ) {
        ox = new(OX);
        ox->move(this_object());
        tell_room(this_object(), "泥塘裡的老牛甩了甩尾巴，慢吞吞地爬了上來。\n");
    }
    return 1;
}


void create()
{
    set("short", "爛泥塘");
    set("long", @LONG
後院在這裡塌陷成一片低窪，終年積著濕泥，踩上去咕嘰作響，泥面上冒著零星的氣泡，帶出一股悶悶的腥氣。塘邊的草被啃得短短的，泥地裏深深淺淺印著一排排蹄印，看來常有大牲口來此打滾。
LONG
    );
    set("detail/爛泥塘", "大大的爛泥塘裡有隻老牛在，你可以試叫 (whistle) 牠看看。");
    set("exits", ([
        "west" : __DIR__"p14",
        "east" : __DIR__"t14",
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
}
