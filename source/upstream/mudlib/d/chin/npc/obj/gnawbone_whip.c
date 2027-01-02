/* /d/chin/npc/obj/gnawbone_whip.c — 青邪封鬼戰事：囓枯脊鬼將身上的囓骨鞭（NEW，設計見 docs/AREA_CHIN_WAR.md；數值使用者確認，2027-01-03）。不設唯一。 */
#include <ansi.h>
#include <weapon.h>

inherit F_WHIP;

void create()
{
    set_name("囓骨鞭", ({ "gnawbone whip", "whip" }));
    set_weight(8000);
    init_damage(3, 21, 120, 3, "whip");

    if( !clonep() ) {
        set("wield_as", "whip");
        set("unit", "條");
        set("value", 35000);
        set("long", "一條用脊骨一節節串成的長鞭﹐每節骨頭上都留著細碎的齒痕。\n");
        set("apply_weapon/whip", ([
            "attack": 25,
        ]));
    }
    setup();
}
