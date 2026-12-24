// /d/pingyang/gully_bend.c — 平陽山：河溝彎處。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "河溝彎處");
    set("long", @LONG
河溝在這裡拐了個急彎，外側的土岸被當年的水勢掏空，塌出一道斜斜的土坡。坡上橫七豎八地露著樹根，正好可以手腳並用地攀上去，坡頂隱約是一片長得亂七八糟的雜樹林。
LONG
    );
    set("exits", ([
        "northwest" : __DIR__"gully2",
        "southup" : __DIR__"woods",
    ]));
    set("detail/土坡", "坡上盤著粗粗細細的樹根，手腳並用，攀 (southup) 得上去。");
    set("detail/樹根", "坡上盤著粗粗細細的樹根，手腳並用，攀 (southup) 得上去。");
    set("map/area", "平陽山麓");
    setup();
    replace_program(ROOM);
}
