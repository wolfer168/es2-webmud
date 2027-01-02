/* /d/chin/npc/obj/bone_plate.c — 青邪封鬼戰事：囓枯脊鬼將身上的骨片甲（NEW，設計見 docs/AREA_CHIN_WAR.md；數值使用者確認，2027-01-03）。不設唯一。 */
#include <ansi.h>
#include <armor.h>

inherit F_ARMOR;

void create()
{
    set_name("骨片甲", ({ "bone plate", "plate" }));
    set_weight(13000);
    setup_armor();

    if( !clonep() ) {
        set("unit", "件");
        set("value", 25000);
        set("long", "一副用人骨片一片片疊成的甲﹐骨片之間用筋絡綁著﹐一動就喀喀作響。\n");
        set("wear_as", "armor");
        set("apply_armor/armor", ([
            "armor": 30,
        ]));
    }
    setup();
}
