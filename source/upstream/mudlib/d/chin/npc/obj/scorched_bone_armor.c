/* /d/chin/npc/obj/scorched_bone_armor.c — 青邪封鬼戰事：燼骨梟鬼將身上的焦骨甲（NEW，設計見 docs/AREA_CHIN_WAR.md；數值使用者確認，2027-01-03）。不設唯一。 */
#include <ansi.h>
#include <armor.h>

inherit F_ARMOR;

void create()
{
    set_name("焦骨甲", ({ "scorched bone armor", "armor" }));
    set_weight(14000);
    setup_armor();

    if( !clonep() ) {
        set("unit", "件");
        set("value", 30000);
        set("long", "一副用焦黑的獸骨綴成的甲﹐骨片摸上去還帶著餘溫﹐聞起來有股燒焦的羽毛味。\n");
        set("wear_as", "armor");
        set("apply_armor/armor", ([
            "armor": 25,
            "armor_vs_fire": 50,
        ]));
    }
    setup();
}
