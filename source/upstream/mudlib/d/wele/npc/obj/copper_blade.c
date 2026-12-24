// /d/wele/npc/obj/copper_blade.c — 銅羅漢的銅刀（只有銅羅漢拿，打敗後跟著消失，見 npc/arhat.c）。
#include <weapon.h>

inherit F_BLADE;

void create()
{
    set_name("銅刀", ({ "copper blade", "blade" }));
    set_weight(13000);
    init_damage(2, 18, 110, 0, "twohanded blade");

    if( !clonep() ) {
        set("wield_as", "twohanded blade");
        set("unit", "把");
        set("value", 0);
        set("no_drop", 1);
        set("long", "一把厚背寬刃的銅刀﹐刀身泛著暗紅的光澤﹐握柄處磨得發亮。\n");
    }
    setup();
}
