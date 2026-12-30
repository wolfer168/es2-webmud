// /d/longan/tianyun_room.c — 龍安：練槍房。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "練槍房");
    set("long", @LONG
一間收拾得乾淨利落的臥房，牆上掛著一柄長槍，槍纓雪白，一絲不亂，窗前的書案上卻擺著幾本翻舊了的槍譜。床頭貼著一張泛黃的畫，畫的是一桿通體白骨的長槍，畫旁有人用硃筆圈了又圈。
LONG
    );
    set("exits", ([
        "south" : __DIR__"chang_gallery3",
    ]));
    set("objects", ([
        __DIR__"npc/chang_tian_yun" : 1,
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
