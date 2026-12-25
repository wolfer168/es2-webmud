// /d/clan/npc/guest_leader.c — 門派供奉（東、西演武場各四名）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-07）。
// 照現有軍人 NPC 設計，讓幫眾磨練實戰與閃躲、招架。等級 20、狂擊亂鬥固定 200（使用者指示，2026-12-20）；
// 手動設了狂擊，系統不再自動加施展動作，所以戰鬥中五成機率施展寫在這裡。接受比試，也會還手；被殺死後等房間重置再出現。暫時空身、不帶裝備。
#include <npc.h>

void create()
{
    set_name("門派供奉", ({ "guest leader", "guest", "leader" }));
    set_race("human");
    set_class("soldier");
    set_level(20);
    set("age", 70);
    set("long", "一位鬚髮斑白的老將﹐雖已年屆古稀﹐身形依舊魁梧﹐一雙眼睛精光內斂。他年輕時曾在陣前衝殺過無數回﹐如今受幫中禮聘﹐專陪弟子實打實地過招。\n");
    set_skill("berserk", 200);
    // 戰鬥中施展狂擊亂鬥的機率 50%（使用者指示，2026-12-07；系統預設 30%）。
    set("chat_chance_combat", 50);
    set("chat_msg_combat", ({ (: command, "berserk" :) }));
    set_power("B");
    setup();
}

int accept_fight(object ob) { return 1; }
