// /d/clan/arena_e.c — 東演武場（範本）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-07）。
// 出口由 /daemon/misc/clan_d.c 接上：west 幫派大廳、east 東木樁林、north 北練功房、south 南練功房。

#include <room.h>

inherit ROOM;

#include "/d/clan/clan_room.h"

void create()
{
    set("short", "東演武場");
    set("long", @LONG
東演武場與西邊那座一般大小，青石矮牆圍著平實的黃土地，場邊兵器架上刀槍劍戟一字排開。幾位供奉在場中坐鎮，與弟子拆招過手，汗水與塵土的氣味撲面而來。南北兩側是清靜的練功房，矮牆外是一片木樁林。
LONG
    );
    set("no_recall", 1);    // 佈有禁制，陰風飛不進來也飛不出去（其他法術照常）
    set("objects", ([ "/d/clan/npc/guest_leader" : 4 ]));
    setup();
}
