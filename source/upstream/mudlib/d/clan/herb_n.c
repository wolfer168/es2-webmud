// /d/clan/herb_n.c — 北靈丹閣（範本）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-07）。
// 出口由 /daemon/misc/clan_d.c 接上：south 西演武場；可煉丹、買賣丹藥（HERB）。

#include <room.h>

inherit HERB;

#include "/d/clan/clan_room.h"

void create()
{
    set("short", "北靈丹閣");
    set("long", @LONG
這座丹閣在西演武場北側，收拾得極為齊整，靠牆一排烏木藥櫃，上百個小抽屜各貼著褪了色的紅籤。屋角一座丹爐燒得正旺，空氣裡飄著一股苦中帶甘的藥香，久久不散。
LONG
    );
    set("no_recall", 1);    // 佈有禁制，陰風飛不進來也飛不出去（其他法術照常）
    setup();
}
