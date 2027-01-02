/* /d/chin/npc/obj/shadow_gauze.c — 青邪封鬼戰事：佞白鬼將僭影身上的影紗衣（NEW，設計見 docs/AREA_CHIN_WAR.md；數值使用者確認，2027-01-03）。不設唯一。 */
#include <ansi.h>
#include <armor.h>

inherit F_CLOTH;

void create()
{
    set_name("影紗衣", ({ "shadow gauze", "gauze" }));
    set_weight(800);
    setup_cloth();

    if( !clonep() ) {
        set("unit", "件");
        set("value", 20000);
        set("long", "一件淡得像煙的紗衣﹐穿在身上幾乎感覺不到重量﹐在暗處連衣角都看不清。\n");
        set("wear_as", "cloth");
        set("apply_armor/cloth", ([
            "armor": 10,
            "dex": 1,
        ]));
    }
    setup();
}
