// /d/chin/npc/corpse_ghost.c — 青邪封鬼戰事：蔭百邪鬼將（Corpse ghost，舊站七位之一）。CYN，60 S，戰勳 250；
// 屍氣：同一格每個玩家每 tick 扣精 10、氣 30、神 0，只扣目前值、不扣上限（安全區不扣）。
// 設計見 docs/AREA_CHIN_WAR.md（名字、顏色、打法、戰勳、魂魄使用者定案，2027-01-02、2027-01-03）。
// 共用規則（出生、遊走、找對手、戰勳、魂魄）見 chin_war_ghost.h。

#include "/d/chin/npc/chin_war_ghost.h"

void create()
{
    seteuid(getuid());
    war_ghost_setup(CYN, 250, "drain", "corpse");
    set_name("蔭百邪鬼將", ({ "corpse ghost", "ghost" }));
    general_setup(60);
    set("long", "披著狼頭罩袍的屍鬼﹐皮肉青白浮腫﹐走到哪裡都帶著一股屍臭﹐劍尖也是一樣的氣味。\n");
    setup();
    carry_object("/d/chin/npc/obj/yiluo_sword")->wield("twohanded sword");
    carry_object("/d/chin/npc/obj/double_cloudy_plate")->wear();
    carry_object("/d/chin/npc/obj/fire_wolf_cloak")->wear();
    war_map_art();
    war_set_combat_chat();
    war_ghost_after_setup();
}

void war_arrive() { message_vision(CYN "$N一步一步走上來﹐屍臭比他先到。\n" NOR, this_object()); }

void war_passive()
{
    if( !environment() || environment()->query("no_fight") ) return;
    foreach( object u in room_users() ) {
        u->consume_stat("gin", 10, this_object());
        u->consume_stat("kee", 30, this_object());
        if( random(5) == 0 ) tell_object(u, CYN "一股屍臭從蔭百邪鬼將身上漫開﹐你只覺得頭昏腦脹。\n" NOR);
    }
}
