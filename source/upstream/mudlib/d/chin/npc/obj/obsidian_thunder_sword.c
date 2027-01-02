/* /d/chin/npc/obj/obsidian_thunder_sword.c — 青邪封鬼戰事：兀朵娑黎鬼將身上的曜雷劍（NEW，設計見 docs/AREA_CHIN_WAR.md；數值使用者確認，2027-01-03）。不設唯一。 */
#include <ansi.h>
#include <weapon.h>

inherit F_SWORD;

void create()
{
    set_name("曜雷劍", ({ "obsidian thunder sword", "sword" }));
    set_weight(7000);
    init_damage(3, 18, 100, 4, "sword");
    init_damage(3, 18, 100, 4, "secondhand sword");

    if( !clonep() ) {
        set("wield_as", ({ "sword", "secondhand sword" }));
        set("unit", "把");
        set("value", 40000);
        set("long", "一把黑曜石磨成的細劍﹐劍身上刻滿了細密的雷紋﹐拔出鞘時會劈啪冒出幾點電光。\n");
        set("apply_weapon/sword", ([
            "damage_vs_lightning": 30,
            "spell": 15,
            "wis": 1,
        ]));
        set("apply_weapon/secondhand sword", ([
            "damage_vs_lightning": 30,
            "spell": 15,
            "wis": 1,
        ]));
    }
    setup();
}
