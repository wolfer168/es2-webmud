// /d/pingyang/npc/obj/war_coat.c — 平陽寨的平陽戰襖（先鋒、刀斧手、曹守義）。NEW（設計見 docs/AREA_PINGYANG.md）。
#include <armor.h>

inherit F_CLOTH;

void create()
{
    set_name("平陽戰襖", ({ "pingyang war coat", "coat", "cloth" }));
    set_weight(4000);
    setup_cloth();

    if( !clonep() ) {
        set("unit", "件");
        set("value", 3500);
        set("long", "厚棉襖裡縫著一片片薄鐵葉，穿起來有些悶熱，擋得住流矢和刀鋒。襟口用紅線繡著一個小小的「平」字。\n");
        set("wear_as", "cloth");
        set("apply_armor/cloth", ([
            "armor": 10,
            "con": 1,
        ]));
    }
    setup();
}
