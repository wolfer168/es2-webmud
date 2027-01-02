/* /d/chin/npc/obj/silent_boots.c — 青邪封鬼戰事：佞白鬼將僭影身上的無聲靴（NEW，設計見 docs/AREA_CHIN_WAR.md；數值使用者確認，2027-01-03）。不設唯一。 */
#include <ansi.h>
#include <armor.h>

inherit F_FEET_EQ;

void create()
{
    set_name("無聲靴", ({ "silent boots", "boots" }));
    set_weight(600);
    setup_feet_eq();

    if( !clonep() ) {
        set("unit", "雙");
        set("value", 10000);
        set("long", "一雙軟底的黑靴﹐靴底墊著厚厚一層不知什麼的皮﹐踩在青石上一點聲音也沒有。\n");
        set("wear_as", "feet_eq");
        set("apply_armor/feet_eq", ([
            "armor": 5,
        ]));
    }
    setup();
}
