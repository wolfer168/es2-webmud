// /d/chin/npc/white_ghost_leader.c — 青邪封鬼戰事：蠻馱惡鬼首（White ghost leader，舊站七位之一）。
// 設計見 docs/AREA_CHIN_WAR.md（使用者定案，2027-01-03）：HIW，65 S，戰勳 300，會狂擊（berserk）。
// 共用規則見 chin_war_ghost.h。

#include "/d/chin/npc/chin_war_ghost.h"

void create()
{
    seteuid(getuid());
    war_ghost_setup(HIW, 300, "drain", "leader");
    set_name("蠻馱惡鬼首", ({ "white ghost leader", "leader" }));
    general_setup(65, "soldier");
    set("long", "比太蠻馱還要高出半截的白色巨鬼﹐頸上掛著一串大小不一的牙齒﹐開口一吼﹐群鬼都跟著嚎叫。\n");
    setup();
    carry_object("/d/chin/npc/obj/eight_ghost_axe")->wield("twohanded axe");
    carry_object("/d/npc/obj/ghosts_girdle")->wear();
    carry_object("/d/npc/obj/forgod_boots")->wear();
    war_map_art();
    war_set_combat_chat();
    war_ghost_after_setup();
}

void war_arrive() { command("say 三十年了 ... 哭笑門的人﹐一個也別想走！"); }

void war_special() { command("berserk"); }
