/* /d/chin/npc/obj/lion_fang_gloves.c — 青邪封鬼戰事：那羅辛哈鬼將身上的獅牙拳套（NEW，設計見 docs/AREA_CHIN_WAR.md；數值使用者確認，2027-01-03）。不設唯一。 */
#include <ansi.h>
#include <armor.h>

inherit F_HAND_EQ;

void create()
{
    set_name("獅牙拳套", ({ "lion fang gloves", "gloves" }));
    set_weight(2000);
    setup_hand_eq();

    if( !clonep() ) {
        set("unit", "副");
        set("value", 30000);
        set("long", "一副鐵打的拳套﹐指節上各嵌著一枚彎彎的獅牙﹐牙尖磨得雪亮。\n");
        set("wear_as", "hand_eq");
        set("apply_armor/hand_eq", ([
            "damage": 15,
            "unarmed": 10,
        ]));
    }
    setup();
}
