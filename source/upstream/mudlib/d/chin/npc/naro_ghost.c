// /d/chin/npc/naro_ghost.c — 青邪封鬼戰事：那羅辛哈鬼將（Naro ghost，舊站七位之一）。HIG，60 S，戰勳 250；空手戴獅牙拳套（新做，加傷害力）。
// 設計見 docs/AREA_CHIN_WAR.md（名字、顏色、打法、戰勳、魂魄使用者定案，2027-01-02、2027-01-03）。
// 共用規則（出生、遊走、找對手、戰勳、魂魄）見 chin_war_ghost.h。

#include "/d/chin/npc/chin_war_ghost.h"

void create()
{
    seteuid(getuid());
    war_ghost_setup(HIG, 250, "drain", "naro");
    set_name("那羅辛哈鬼將", ({ "naro ghost", "ghost" }));
    general_setup(60);
    set("long", "半人半獅的鬼物﹐雙手生著鐵鉤似的利爪﹐身上那件戰鎧雕滿了一百零八個冤魂。\n");
    setup();
    carry_object("/d/chin/npc/obj/lion_fang_gloves")->wear();
    carry_object("/d/chin/npc/obj/ghost_hell_plate")->wear();
    war_map_art();
    war_set_combat_chat();
    war_ghost_after_setup();
}

void war_arrive() { message_vision(CYN "$N四肢著地嗅了嗅﹐喉頭滾出一陣低吼。\n" NOR, this_object()); }
