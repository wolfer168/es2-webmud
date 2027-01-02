// /d/chin/npc/hell_soldier.c — 舊站 NPC：地府鬼卒（Hell soldier），青邪封鬼戰事的鬼兵。
/*
LEGACY NPC. 名稱、英文 ID、敘述、年紀、性別、種族、裝備取自舊站畫面紀錄（DOCUMENTED，
docs/LEGACY_ROOM_NPC_COMPENDIUM.md）；職業、等級、強度依使用者提供的「舊有 NPC 待製作清單」（2026-10-15）。
2027-01-03 放進青邪封鬼戰事（原在 custom/legacy_npc/，設計見 docs/AREA_CHIN_WAR.md）：
戰事開打時二十隻，兩三隻一組在青邪宮各處出生（不放草原），戰勳 10，死後不留魂魄。
三分之一的鬼卒拿藍涎刀（舊站「Chin War 的藍延刀」，砍中會中毒）。共用規則見 chin_war_ghost.h。
*/
inherit "/custom/legacy_npc/legacy_npc";
#define CHIN_WAR_INHERITED
#include "/d/chin/npc/chin_war_ghost.h"

void create()
{
    seteuid(getuid());
    war_ghost_setup(HIK, 10, 0, 0);
    set_name("地府鬼卒", ({ "hell soldier", "soldier" }));
    set_race("human");
    set_class("soldier");
    set_level(25);
    set("gender", "male");
    set("age", 15);
    set("long",
        "一個青面獠牙的鬼卒﹐雙眼大如銅鈴﹐身上穿著有如陽間官兵的衣服。\n");
    set_power("B");
    setup();
    carry_object("/d/chin/npc/obj/iron_torso")->wear();   // 鑌鐵胸鎧
    if( random(3) == 0 ) carry_object("/d/chin/npc/obj/blue_poison_blade")->wield();   // 藍涎刀
    else carry_object("/d/chin/npc/obj/iron_fork")->wield();   // 鑌鐵叉
    war_ghost_after_setup();
}
