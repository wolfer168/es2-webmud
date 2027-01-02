// /d/chin/npc/uduo_ghost.c — 青邪封鬼戰事：兀朵娑黎鬼將（Uduo ghost，新補五位之一）。
// 設計見 docs/AREA_CHIN_WAR.md（使用者定案，2027-01-02、2027-01-03）：
//   HIY，60 S，戰勳 300。用天師雷法（taoism-thunder），每回合 70% 施一道；
//   每次施雷法有 15% 電到自己，自己受到這一下傷害的一半（會把自己打昏打死）。
// 共用規則見 chin_war_ghost.h。

#include "/d/chin/npc/chin_war_ghost.h"

#define BACKLASH_CHANCE 15

void create()
{
    seteuid(getuid());
    war_ghost_setup(HIY, 300, "damage", "uduo");
    set_name("兀朵娑黎鬼將", ({ "uduo ghost", "ghost" }));
    general_setup(60, "taoist");
    set("long", "一個皮膚黑得發亮的異族鬼將﹐身上佈滿燒焦的雷紋﹐念咒時頭頂總有細小的電光亂竄﹐連他自己也躲不開。\n");
    set_skill("taoism-thunder", 180);
    set_skill("spells", 180);
    map_skill("spells", "taoism-thunder");
    setup();
    carry_object("/d/chin/npc/obj/obsidian_thunder_sword")->wield("sword");
    carry_object("/d/chin/npc/obj/thunder_robe")->wear();
    war_map_art();
    war_set_combat_chat();
    war_ghost_after_setup();
}

void war_arrive() { message_vision(CYN "$N嘰哩咕嚕念了一串異族話﹐頭頂劈啪冒出幾點電光。\n" NOR, this_object()); }

void war_special()
{
    object victim = query_opponent();
    int before, lost;

    if( !objectp(victim) ) return;
    before = victim->query_stat("kee");
    command("cast " + (1 + random(4)));
    if( random(100) >= BACKLASH_CHANCE || !objectp(victim) ) return;
    lost = before - victim->query_stat("kee");
    if( lost < 20 ) lost = 20;
    message_vision(HIY "$N頭頂的電光忽然失了控﹐一道細雷劈回$N自己身上！\n" NOR, this_object());
    receive_damage(lost / 2, this_object(), this_object());
}
