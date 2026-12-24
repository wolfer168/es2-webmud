// /d/pingyang/npc/obj/duanqi_blade.c — 斷旗刀：平陽寨二寨主郭烈的佩刀。NEW（設計見 docs/AREA_PINGYANG.md）。
// 唯一：世上只會有一把；郭烈出場時拿不到就改帶環首刀（照蔚楓的寫法）。
// 只能右手握（使用者指示，2026-12-21）。傷害介於長刀僉白與紫雲朱寰之間。
#include <ansi.h>
#include <weapon.h>

inherit F_UNIQUE;
inherit F_BLADE;

void create()
{
    set_name(HIR "斷旗刀" NOR, ({ "broken banner blade", "blade" }));
    set_weight(10500);
    init_damage(4, 19, 125, 6, "blade");

    if( !clonep() ) {
        set("wield_as", "blade");
        set("unit", "把");
        set("value", 60000);
        set("long", "一把厚背長刀，刀身沉黯，刃口卻亮得刺眼。刀柄上纏著一截褪了色的旗布，布邊參差不齊，像是從一面大旗上硬生生砍下來的。\n");
        set("apply_weapon/blade", ([
            "attack": 10,
            "intimidate": 30,
            "cor": 2,
            "damage": 15,
        ]));
    }
    setup();
}
