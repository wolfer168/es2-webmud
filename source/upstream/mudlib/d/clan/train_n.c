// /d/clan/train_n.c — 北練功房（範本）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-07）。
// 出口由 /daemon/misc/clan_d.c 接上：south 東演武場；回復精氣神、減疲勞（/d/clan/train_room.h）。

#include <room.h>

inherit ROOM;

#include "/d/clan/clan_room.h"
#include "/d/clan/train_room.h"

void create()
{
    set("short", "北練功房");
    set("long", @LONG
練功房在東演武場北側，四壁空空，只在地上鋪了幾張草編蒲團，牆角一隻銅爐燃著安神的線香，青煙裊裊。隔著一道厚牆，演武場上的呼喝聲傳到這裡已極輕微，在此吐納調息，周身的疲憊不知不覺便消去了大半。
LONG
    );
    set("no_recall", 1);    // 佈有禁制，陰風飛不進來也飛不出去（其他法術照常）
    setup();
}
