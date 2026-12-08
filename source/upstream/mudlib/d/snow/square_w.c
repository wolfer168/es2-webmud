/*---
description: 雪亭鎮廣場西邊
author: Annihilator <taedlar@gmail.com>
---*/

#include <room.h>

inherit ROOM;

void create() {
    set ("short", "廣場");
    set ("long", @LONG
這裡是雪亭鎮廣場的西邊﹐往東可以看見廣場中央的大榕樹。 
一家小客棧座落在西邊不遠處﹐客棧前的一串燈籠上寫著「飲風客棧」四個大字。
廣場上鋪著整齊的石板，在這樣的小鎮通常是因為驛站的緣故才會費事鋪設。
LONG
    );
    set("exits", ([ /* sizeof() == 3 */
        "south" : __DIR__"square_sw",
        "west" : __DIR__"inn_hall",
        "east" : __DIR__"square",
        "north" : __DIR__"bug_room",
    ]));
    create_door("west", "客棧大門", "east", DOOR_CLOSED);
    set("objects", ([
        __DIR__"obj/stone" : 1,
    ]));
    set("outdoors", "snow");
    set("no_fight", 1);	// prevent pk when post

    setup();
    load_object("/daemon/board/snow_board");   // 雪亭鎮留言板
    set("map/area", "雪亭鎮");
}

// 幫派大廳的入口（docs/CLAN_HALL.md）：幫眾憑身上的幫派信物進去（指令由信物提供）；
// 巫師身上沒有信物也能指定幫派進去。其他人在這裡看不到任何進去的方法。
void init()
{
    object me = this_player();

    ::init();
    if( me && wizardp(me) && !present("clan symbol", me) )
        add_action("do_checkin", "checkin");
}

int do_checkin(string arg)
{
    return "/daemon/misc/clan_d"->do_checkin(this_player(), arg);
}
