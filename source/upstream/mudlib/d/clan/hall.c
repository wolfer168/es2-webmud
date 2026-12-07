// /d/clan/hall.c — 幫派大廳（範本）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-07）。
// 出口由 /daemon/misc/clan_d.c 接上：south 幫派大門、north 珍寶閣、west 西演武場、east 東演武場；佈告欄由 clan_d 掛上。

#include <room.h>

inherit ROOM;

#include "/d/clan/clan_room.h"

void create()
{
    set("short", "幫派大廳");
    set("long", @LONG
大廳寬敞軒昂，正中一張紫檀長案，兩側太師椅排得整整齊齊，扶手被磨得油亮。案旁擱著一口大水缸，牆上掛著一面佈告欄，貼滿了幫中往來的字條。大門敞開在南，東西兩廂各通一座演武場，北面屏風後頭便是珍寶閣。
LONG
    );
    set("no_recall", 1);    // 佈有禁制，陰風飛不進來也飛不出去（其他法術照常）
    set("no_fight", 1);     // 只有大廳禁止戰鬥
    set("valid_startroom", 1);  // 只有大廳可以存成起點，效果同客棧（不繼承客棧，免得複本登記成驛站）
    set("objects", ([ "/d/snow/obj/pot" : 1 ]));
    setup();
}
