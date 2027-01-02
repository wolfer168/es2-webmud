// /d/chin/npc/heal_ghost.c — 青邪封鬼戰事：侮藥王鬼將（Heal ghost，舊站七位之一）。HIC，70 S，戰勳 1000；氣掉到三成時抹藥補滿，一場最多兩次。
// 設計見 docs/AREA_CHIN_WAR.md（名字、顏色、打法、戰勳、魂魄使用者定案，2027-01-02、2027-01-03）。
// 共用規則（出生、遊走、找對手、戰勳、魂魄）見 chin_war_ghost.h。

#include "/d/chin/npc/chin_war_ghost.h"

void create()
{
    seteuid(getuid());
    war_ghost_setup(HIC, 1000, "drain2", "heal");
    set_name("侮藥王鬼將", ({ "heal ghost", "ghost" }));
    general_setup(70);
    set("long", "生前大概是個郎中﹐判官袍上掛滿了藥囊﹐劍身刻著【天下藥王, 盡為所辱】﹐說起話來斯斯文文。\n");
    setup();
    carry_object("/d/chin/npc/obj/medication_king_sword")->wield("sword");
    carry_object("/d/chin/npc/obj/judge_robe")->wear();
    carry_object("/d/chin/npc/obj/iron_torso")->wear();
    war_map_art();
    war_set_combat_chat();
    war_ghost_after_setup();
}

static int heals;

void war_arrive() { command("say 各位莫慌﹐在下只取性命﹐不取錢財。"); }

void war_passive()
{
    int max = query_stat_maximum("kee");

    if( heals >= 2 || max <= 0 || query_stat("kee") * 10 > max * 3 ) return;
    heals++;
    message_vision(HIC "$N從懷裡摸出一撮藥粉往傷口一抹﹐傷勢轉眼好了大半。\n" NOR, this_object());
    general_restore();
}
