/* /d/chin/npc/obj/nightmare_gauze.c — 青邪封鬼戰事：啼魘婆鬼將身上的魘紗衣（NEW，設計見 docs/AREA_CHIN_WAR.md；數值使用者確認，2027-01-03）。不設唯一。 */
#include <ansi.h>
#include <armor.h>

inherit F_CLOTH;

void create()
{
    set_name("魘紗衣", ({ "nightmare gauze", "gauze" }));
    set_weight(1500);
    setup_cloth();

    if( !clonep() ) {
        set("unit", "件");
        set("value", 20000);
        set("long", "一件灰白的薄紗衣﹐紗上隱隱透出幾張模糊的人臉﹐像是哭著睡著的孩子。\n");
        set("wear_as", "cloth");
        set("apply_armor/cloth", ([
            "spell": 10,
        ]));
    }
    setup();
}
