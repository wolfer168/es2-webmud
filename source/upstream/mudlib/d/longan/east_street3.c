// /d/longan/east_street3.c — 龍安：東街盡頭。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "東街盡頭");
    set("long", @LONG
東街走到盡頭，房子漸漸稀疏，路邊多了幾畝菜園，竹籬上爬滿了瓜藤。再往東望去，遠處荒坡上隱約立著一座黑沉沉的塔，鎮上的人走到這裡，多半便不再往前，連說話的聲音都壓低了幾分。
LONG
    );
    set("exits", ([
        "west" : __DIR__"east_street2",
        "south" : __DIR__"southeast_road",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
