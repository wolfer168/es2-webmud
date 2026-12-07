// /d/snow/clan_store.c — 舊版幫派房間範本，現在只是轉送空殼（使用者指示，2026-12-07）。
// 幫派房間已搬到 /d/clan，見 docs/CLAN_HALL.md 與 /d/snow/clan_room.h。

inherit ROOM;

#include "/d/snow/clan_room.h"

void create()
{
    set("short", "幫派房間（舊址）");
    set("long", "幫派房間已經搬到新址﹐這裡只負責把人送過去。\n");
    setup();
}
