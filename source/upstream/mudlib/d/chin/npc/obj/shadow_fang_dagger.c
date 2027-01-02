/* /d/chin/npc/obj/shadow_fang_dagger.c — 青邪封鬼戰事：佞白鬼將僭影身上的影牙匕（NEW，設計見 docs/AREA_CHIN_WAR.md；數值使用者確認，2027-01-03）。不設唯一。 */
#include <ansi.h>
#include <weapon.h>

inherit F_DAGGER;

void create()
{
    set_name("影牙匕", ({ "shadow fang dagger", "dagger" }));
    set_weight(3000);
    init_damage(3, 14, 100, 2, "dagger");
    init_damage(3, 14, 100, 2, "secondhand dagger");

    if( !clonep() ) {
        set("wield_as", ({ "dagger", "secondhand dagger" }));
        set("unit", "把");
        set("value", 30000);
        set("long", "一把薄得幾乎透光的匕首﹐刃上沒有一點反光﹐在暗處根本看不見它在哪裡。\n");
        set("apply_weapon/dagger", ([
            "cor": 2,
            "intimidate": 15,
        ]));
        set("apply_weapon/secondhand dagger", ([
            "cor": 2,
            "attack": 15,
        ]));
    }
    setup();
}
