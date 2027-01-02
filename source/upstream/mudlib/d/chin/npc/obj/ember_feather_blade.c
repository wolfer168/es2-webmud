/* /d/chin/npc/obj/ember_feather_blade.c — 青邪封鬼戰事：燼骨梟鬼將身上的燼羽刀（NEW，設計見 docs/AREA_CHIN_WAR.md；數值使用者確認，2027-01-03）。不設唯一。 */
#include <ansi.h>
#include <weapon.h>

inherit F_BLADE;

void create()
{
    set_name("燼羽刀", ({ "ember feather blade", "blade" }));
    set_weight(25000);
    init_damage(4, 26, 180, 4, "twohanded blade");

    if( !clonep() ) {
        set("wield_as", "twohanded blade");
        set("unit", "把");
        set("value", 50000);
        set("long", "一柄刀身焦黑的大刀﹐刃口卻透著暗紅的火光﹐刀柄纏著幾根燒焦的羽毛﹐握在手裡燙得發疼。\n");
        set("apply_weapon/twohanded blade", ([
            "damage_vs_fire": 40,
            "cor": 2,
        ]));
    }
    setup();
}
