// /d/xueshan/npc/obj/maro.c — 棉襖（Maro）。雪山客棧前的旅人穿著。
// 敘述照舊站 es2tips〈老乞婆(Beggar crone): 棉襖(Maro), 匕首(Dagger), 西瓜(Watermelon)〉；
// 舊站拿給喬陰老乞婆換後續的交換，那一段之後再做（使用者，2027-01-01）。
#include <armor.h>

inherit F_CLOTH;

void create()
{
    set_name("棉襖", ({ "maro" }));
    set_weight(2500);
    setup_cloth();

    if( !clonep() ) {
        set("unit", "件");
        set("value", 800);
        set("long", "一件看起來相當華麗, 花花綠綠的棉襖.\n");
        set("wear_as", "cloth");
        set("apply_armor/cloth", ([
            "armor": 2,
            "armor_vs_ice": 5,
        ]));
    }
    setup();
}
