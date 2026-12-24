// /d/wele/npc/obj/monk_robe.c — 白象寺僧人穿的灰布僧衣（寺中僧人共用）。
#include <armor.h>

inherit F_CLOTH;

void create()
{
    set_name("灰布僧衣", ({ "monk robe", "robe", "cloth" }));
    set_weight(1500);
    setup_cloth();

    if( !clonep() ) {
        set("unit", "件");
        set("value", 300);
        set("long", "一件灰布縫成的僧衣，洗得有些發白，針腳卻細密整齊。\n");
        set("wear_as", "cloth");
        set("apply_armor/cloth", ([
            "armor": 4,
        ]));
    }
    setup();
}
