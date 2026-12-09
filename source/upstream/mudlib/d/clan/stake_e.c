// /d/clan/stake_e.c — 東木樁林（範本）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-07）。
// 出口由 /daemon/misc/clan_d.c 接上：west 東演武場。

#include <room.h>

inherit ROOM;

#include "/d/clan/clan_room.h"

void create()
{
    set("short", "東木樁林");
    set("long", @LONG
木樁林緊挨著東演武場的矮牆，數十根木樁參差錯落，有的只及膝高，有的比人還高出一截，樁身刀痕斧印層層疊疊。兩具纏著粗麻的鐵木假人立在林子當中，任憑拳腳刀劍招呼，始終紋風不動。
LONG
    );
    set("no_recall", 1);    // 佈有禁制，陰風飛不進來也飛不出去（其他法術照常）
    set("objects", ([ "/d/clan/npc/combat_stake" : 2 ]));
    setup();
}
