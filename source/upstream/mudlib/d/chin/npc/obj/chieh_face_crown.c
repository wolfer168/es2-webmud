/* /d/chin/npc/obj/chieh_face_crown.c — 青邪封鬼戰事：鬼王顝蛪身上的蛪面冠（NEW，設計見 docs/AREA_CHIN_WAR.md；數值使用者確認，2027-01-03）。不設唯一。 */
#include <ansi.h>
#include <armor.h>

inherit F_HEAD_EQ;

void create()
{
    set_name("蛪面冠", ({ "chieh face crown", "crown" }));
    set_weight(2000);
    setup_head_eq();

    if( !clonep() ) {
        set("unit", "頂");
        set("value", 50000);
        set("long", "一頂看不出材質的冠﹐冠沿垂著一圈細小的人面﹐一張張都閉著眼。\n");
        set("wear_as", "head_eq");
        set("apply_armor/head_eq", ([
            "cor": 3,
            "cps": 3,
            "armor": 20,
        ]));
    }
    setup();
}
