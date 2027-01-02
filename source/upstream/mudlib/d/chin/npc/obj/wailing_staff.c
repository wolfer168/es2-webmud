/* /d/chin/npc/obj/wailing_staff.c — 青邪封鬼戰事：啼魘婆鬼將身上的魘啼杖（NEW，設計見 docs/AREA_CHIN_WAR.md；數值使用者確認，2027-01-03）。不設唯一。 */
#include <ansi.h>
#include <weapon.h>

inherit F_STAFF;

void create()
{
    set_name("魘啼杖", ({ "wailing staff", "staff" }));
    set_weight(9000);
    init_damage(3, 11, 80, 3, "twohanded staff");

    if( !clonep() ) {
        set("wield_as", "twohanded staff");
        set("unit", "根");
        set("value", 30000);
        set("long", "一根黑得發亮的枯木杖﹐杖頭掛著一束灰白的亂髮﹐風一吹就像有人在低聲哭。\n");
        set("apply_weapon/twohanded staff", ([
            "spell": 20,
            "wis": 2,
            "magic_ability": 20,
        ]));
    }
    setup();
}
