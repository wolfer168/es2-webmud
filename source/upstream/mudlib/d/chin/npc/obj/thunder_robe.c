/* /d/chin/npc/obj/thunder_robe.c — 青邪封鬼戰事：兀朵娑黎鬼將身上的雷紋袍（NEW，設計見 docs/AREA_CHIN_WAR.md；數值使用者確認，2027-01-03）。不設唯一。 */
#include <ansi.h>
#include <armor.h>

inherit F_CLOTH;

void create()
{
    set_name("雷紋袍", ({ "thunder robe", "robe" }));
    set_weight(2500);
    setup_cloth();

    if( !clonep() ) {
        set("unit", "件");
        set("value", 25000);
        set("long", "一件粗布長袍﹐上面佈滿了燒焦的雷紋﹐摸上去指尖會微微發麻。\n");
        set("wear_as", "cloth");
        set("apply_armor/cloth", ([
            "armor_vs_lightning": 50,
        ]));
    }
    setup();
}
