// /d/clan/stake_w.c — 西木樁林（範本）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-07）。
// 出口由 /daemon/misc/clan_d.c 接上：east 西演武場。

#include <room.h>

inherit ROOM;

#include "/d/clan/clan_room.h"

void create()
{
    set("short", "西木樁林");
    set("long", @LONG
這片空地在幫中最西邊，密密麻麻立著數十根木樁，高矮粗細各不相同，樁頂被踩得光滑發亮，樁身滿是拳印掌痕與刀劍砍劈的缺口。林中兩具鐵木假人格外醒目，任人如何拳打腳踢，始終屹立不倒。
LONG
    );
    set("no_recall", 1);    // 佈有禁制，陰風飛不進來也飛不出去（其他法術照常）
    set("objects", ([ "/d/clan/npc/combat_stake" : 2 ]));
    setup();
}
