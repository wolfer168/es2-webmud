// /d/clan/herb_s.c — 南靈丹閣（範本）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-07）。
// 出口由 /daemon/misc/clan_d.c 接上：north 西演武場；可煉丹、買賣丹藥（HERB）。

#include <room.h>

inherit HERB;

#include "/d/clan/clan_room.h"

void create()
{
    set("short", "南靈丹閣");
    set("long", @LONG
南邊這座丹閣與北邊那座格局相仿，靠牆的烏木藥櫃擺得滿滿當當，櫃上幾隻瓷瓶封得嚴嚴實實。窗下一張長案攤著幾本翻舊了的藥書，案頭的戥子磨得發亮，幫中弟兄有甚麼需要，多半先往這裡來。
LONG
    );
    set("no_recall", 1);    // 佈有禁制，陰風飛不進來也飛不出去（其他法術照常）
    setup();
}
