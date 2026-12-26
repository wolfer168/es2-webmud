// /d/qiaoyin/npc/obj/nun_robe.c — 無慾師太穿的舊僧衣（舊站「僧衣(Robe)」，防禦力 2）。
#include <armor.h>

inherit F_CLOTH;

void create()
{
    set_name("僧衣", ({ "robe", "cloth" }));
    set_weight(1500);
    setup_cloth();

    if( !clonep() ) {
        set("unit", "件");
        set("value", 200);
        set("long", "一件灰色的僧衣﹐上面縫縫補補的﹐顯然已經穿了很久。\n");
        set("wear_as", "cloth");
        set("apply_armor/cloth", ([
            "armor": 2,
        ]));
    }
    setup();
}
