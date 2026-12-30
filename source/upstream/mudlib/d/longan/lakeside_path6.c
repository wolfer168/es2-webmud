// /d/longan/lakeside_path6.c — 龍安：湖畔窪地。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "湖畔窪地");
    set("long", @LONG
這一帶的地勢低窪，路面時常被湖水漫過，留下一層薄薄的淤泥，踩上去軟綿綿的，一腳深一腳淺。路邊的水草間浮著幾隻死魚，肚皮翻白，卻沒有一點腐臭，反倒透著一股說不出的腥甜。
LONG
    );
    set("exits", ([
        "east" : __DIR__"lakeside_path5",
        "west" : __DIR__"lakeside_path7",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
