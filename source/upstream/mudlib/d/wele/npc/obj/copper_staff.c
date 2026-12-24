// /d/wele/npc/obj/copper_staff.c — 銅羅漢的銅杖（只有銅羅漢拿，打敗後跟著消失，見 npc/arhat.c）。
#include <weapon.h>

inherit F_STAFF;

void create()
{
    set_name("銅杖", ({ "copper staff", "staff" }));
    set_weight(16000);
    init_damage(3, 18, 130, 0, "twohanded staff");

    if( !clonep() ) {
        set("wield_as", "twohanded staff");
        set("unit", "根");
        set("value", 0);
        set("no_drop", 1);
        set("long", "一根和銅羅漢鑄在一起似的銅杖﹐杖身沉甸甸的﹐泛著暗沉的光澤。\n");
    }
    setup();
}
