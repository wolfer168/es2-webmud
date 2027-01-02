// /d/chin/npc/hag_ghost.c — 青邪封鬼戰事：啼魘婆鬼將（Hag ghost，新補五位之一）。
// 設計見 docs/AREA_CHIN_WAR.md（使用者定案，2027-01-02、2027-01-03）：
//   HIM，60 S，戰勳 300。用上清觀的引神篇（call-god）：第一～四篇，再加第六篇佛言血釋；每回合 70% 施一篇。
// 共用規則見 chin_war_ghost.h。

#include "/d/chin/npc/chin_war_ghost.h"

void create()
{
    seteuid(getuid());
    war_ghost_setup(HIM, 300, "delay", "hag");
    set_name("啼魘婆鬼將", ({ "hag ghost", "ghost" }));
    general_setup(60, "taoist");
    set("gender", "female");
    set("long", "一個白髮披面的老鬼婆﹐哭聲細細地貼著耳根傳來﹐一邊哭一邊念著誰也聽不懂的經文。\n");
    set_skill("call-god", 180);
    set_skill("spells", 180);
    map_skill("spells", "call-god");
    setup();
    carry_object("/d/chin/npc/obj/wailing_staff")->wield("twohanded staff");
    carry_object("/d/chin/npc/obj/nightmare_gauze")->wear();
    war_map_art();
    war_set_combat_chat();
    war_ghost_after_setup();
}

void war_arrive() { command("say 我的孩兒 ... 也是死在青邪宮的 ..."); }

void war_special()
{
    message_vision(HIM "$N哭聲一頓﹐枯杖往地上一點﹐念起一段誰也聽不懂的經文。\n" NOR, this_object());
    command("cast " + ({ 1, 2, 3, 4, 6 })[random(5)]);
}
