/* /d/xueshan/npc/obj/cloudy_silk_cloth.c — 雲羅絲衣。李影蕭穿著（雪山客棧）。
 * 舊站兩份數值取較強的 es2tips 版：警覺性 50、防禦力 5、冰寒傷害防禦力 100（使用者定案，2027-01-01）。 */
#include <ansi.h>
#include <armor.h>

inherit F_CLOTH;

void create()
{
    set_name("\x1b[1;37m雲羅絲衣\x1b[m", ({ "cloudy silk cloth", "cloudy", "silk", "cloth" }));
    set_weight(1000);
    setup_cloth();

    if( !clonep() ) {
        set("unit", "件");
        set("value", 30000);
        set("long",
            "這件絲衣是用百年冰蠶的蠶絲縫製而成，所以對冰系法術有一定的\n"
            "抵抗力。整件絲衣薄如蟬翼，輕如鴻毛，做工相當精細。\n");
        set("wear_as", "cloth");
        set("apply_armor/cloth", ([
            "awarness": 50,
            "armor": 5,
            "armor_vs_ice": 100,
        ]));
    }
    setup();
}
