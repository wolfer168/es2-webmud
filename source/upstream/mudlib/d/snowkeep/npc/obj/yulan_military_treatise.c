// 【於蘭兵書】— 於蘭兼毅隨身帶的著作（使用者指定，2026-12-04）。
// 閱讀條件：讀書 120、戰術兵法 120；讀到讀書 200、戰術兵法 200 為止。
// 擺放：NPC 經手的物品，放 d/snowkeep/npc/obj/（docs/NPC_ITEM_PLACEMENT.md）。
#include <ansi.h>

inherit ITEM;
inherit F_STUDY;

void create()
{
    set_name("【於蘭兵書】", ({ "yulan treatise", "military treatise", "treatise", "book" }));
    set_weight(1000);
    set("unit", "本");
    set("value", 200);
    set("long",
        "這是武林盟主於蘭兼毅親筆所著的兵書﹐扉頁上題著「古今兵家﹐盡在此卷」\n"
        "八個斗大的字。通篇自詡運籌帷幄﹐談笑間可決千里之勝﹐三軍進退如臂使指\n"
        "﹐言辭固然誇張到了極處﹐字裡行間卻真有一股睥睨沙場的磅礡氣勢。\n");
    set("required/skill", ([ "literate": 120, "strategy": 120 ]));
    set("content", ([ "literate": 200, "strategy": 200 ]));
    setup();
}
