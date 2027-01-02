// /d/chin/npc/tiger_ghost.c — 青邪封鬼戰事：霸牙獅鬼將（Tiger ghost，舊站七位之一）。HIY，60 S，戰勳 500；會吼，同一格的玩家停頓 1 tick。
// 設計見 docs/AREA_CHIN_WAR.md（名字、顏色、打法、戰勳、魂魄使用者定案，2027-01-02、2027-01-03）。
// 共用規則（出生、遊走、找對手、戰勳、魂魄）見 chin_war_ghost.h。

#include "/d/chin/npc/chin_war_ghost.h"

void create()
{
    seteuid(getuid());
    war_ghost_setup(HIY, 500, "delay", "tiger");
    set_name("霸牙獅鬼將", ({ "tiger ghost", "ghost" }));
    general_setup(60);
    set("long", "獅頭人身的巨鬼﹐滿嘴獠牙外翻﹐一柄七尺大刀扛在肩上﹐刀背壓得肩頭的鬃毛都塌了下去。\n");
    setup();
    carry_object("/d/chin/npc/obj/ghost_head_blade")->wield("twohanded blade");
    carry_object("/d/npc/obj/blood_stained_cloth")->wear();
    carry_object("/d/npc/obj/ghosts_girdle")->wear();
    war_map_art();
    war_set_combat_chat();
    war_ghost_after_setup();
}

void war_arrive() { command("say 咱家這把刀﹐好久沒見過血了。"); }

// 吼：同一格的玩家停頓 1 tick。
void war_special()
{
    object *us = room_users();

    if( !sizeof(us) ) return;
    message_vision(HIY "$N仰頭一聲獅吼﹐震得四下眾人耳中嗡嗡作響﹐一時動彈不得。\n" NOR, this_object());
    foreach( object u in us ) if( !u->is_busy() ) u->start_busy(1);
}
