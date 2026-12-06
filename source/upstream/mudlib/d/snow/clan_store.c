// /d/snow/clan_store.c — 幫派庫房（範本）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-06）。
// 之後可購買物資，品項另訂；目前只有房間。出口由 /daemon/misc/clan_d.c 接上：south 大廳。

#include <room.h>

inherit ROOM;

#include "/d/snow/clan_room.h"

void create()
{
    set("short", "庫房");
    set("long", @LONG
庫房裏光線昏暗，一排排木架直頂到樑下，堆滿了封箱的貨物、成綑的布匹與繩索。地上的木箱貼著封條，角落擱著幾袋米糧，透著乾草與桐油的氣味。門邊一張舊帳桌，帳簿翻得起了毛邊，看得出進出頻繁。
LONG
    );
    set("no_magic", 1);
    setup();
}
