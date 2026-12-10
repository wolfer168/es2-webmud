// /d/taiyi/guest2.c — 廂房（J70）。房間敘述：新寫（2026-12-10）；設計見 docs/AREA_TAIYI.md、docs/maps/新太乙.xlsx。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "廂房");
    set("long", @LONG
廂房裡收拾得一塵不染，兩張竹榻靠牆並排，榻上疊著洗得發白的被褥。窗下的小案擺著一盞油燈與幾卷經書，供借宿的行腳道士誦讀之用，門外通道偶有腳步經過，也都放得極輕。
LONG
    );
    set("exits", ([
        "east" : __DIR__"corridor2",
    ]));
    create_door("east", "廂房木門", "west", DOOR_CLOSED);
    set("map/area", "太乙觀");
    setup();
    replace_program(ROOM);
}
