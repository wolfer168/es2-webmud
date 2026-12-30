// /d/longan/tower/f3_soul_hook_hall.c — 妖塔三層：勾魂堂。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "勾魂堂");
    set("long", @LONG
樑上垂下數十條鐵鏈，鏈尾都打成彎鉤，有的鉤上還掛著一片破布或一縷頭髮，明明沒有一絲風，卻在半空輕輕晃著。地面正中用黑墨畫了一個大圈，圈裡的石板磨得發亮，像是有許多人曾被拖著，從這裡一路拖進了牆裡。
LONG
    );
    set("exits", ([
        "east" : __DIR__"f3_drag_marks",
        "south" : __DIR__"f3_ghost_lamp_hall",
        "up" : __DIR__"f4_stairs",
    ]));
    set("objects", ([
        "/d/longan/npc/soul_hook_ghost" : 1,
    ]));
    set("map/area", "妖塔");
    set("map/layer", "三層");
    setup();
}
