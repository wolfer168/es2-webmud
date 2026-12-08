// /d/clan/arena_w.c — 西演武場（範本）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-07）。
// 出口由 /daemon/misc/clan_d.c 接上：east 幫派大廳、west 西木樁林、north 北靈丹閣、south 南靈丹閣。

#include <room.h>

inherit ROOM;

#include "/d/clan/clan_room.h"

void create()
{
    set("short", "西演武場");
    set("long", @LONG
西演武場四周圍著一圈青石矮牆，場中黃土被踩得平平實實，處處是腳步磨出的淺坑。幾位供奉在場中坐鎮，與弟子拆招過手，呼喝聲此起彼落。南北兩側各有一座丹閣，飄來淡淡藥香，矮牆外則是一片密密的木樁林。
LONG
    );
    set("no_recall", 1);    // 佈有禁制，陰風飛不進來也飛不出去（其他法術照常）
    set("objects", ([ "/d/clan/npc/guest_leader" : 4 ]));
    setup();
}
