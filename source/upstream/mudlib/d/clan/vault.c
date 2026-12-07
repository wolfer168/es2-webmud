// /d/clan/vault.c — 庫房內（範本）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-07）。
// 出口由 /daemon/misc/clan_d.c 接上：out 珍寶閣。

#include <room.h>

inherit ROOM;

#include "/d/clan/clan_room.h"

void create()
{
    set("short", "庫房內");
    set("long", @LONG
鐵門後的庫房光線昏暗，一排排木架直頂到樑下，堆滿了封箱的貨物、成綑的布匹與繩索，透著乾草與桐油的氣味。屋子正中一隻包著鐵皮的樟木大箱牢牢釘在地上，幫中弟兄用不著的東西，都往裡頭擱。
LONG
    );
    set("no_recall", 1);    // 佈有禁制，陰風飛不進來也飛不出去（其他法術照常）
    set("objects", ([ "/d/clan/obj/storage_box" : 1 ]));
    setup();
}
