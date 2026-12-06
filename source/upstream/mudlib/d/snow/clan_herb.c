// /d/snow/clan_herb.c — 幫派藥舖（範本）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-06）。
// 用系統的丹藥買賣（HERB）：只有方士能查、能買、能賣回。出口由 /daemon/misc/clan_d.c 接上：east 大廳。

#include <room.h>

inherit HERB;

#include "/d/snow/clan_room.h"

void create()
{
    set("short", "藥舖");
    set("long", @LONG
這間藥舖收拾得極為齊整，靠牆一排烏木藥櫃，上百個小抽屜各貼著褪了色的紅籤。櫃上幾隻瓷瓶封得嚴嚴實實，空氣裏飄著一股苦中帶甘的藥香，久久不散。幫中弟兄有甚麼需要，多半先往這裏來。
LONG
    );
    set("no_recall", 1);    // 佈有禁制，陰風飛不進來也飛不出去（其他法術照常）
    set("no_fight", 1);
    setup();
}
