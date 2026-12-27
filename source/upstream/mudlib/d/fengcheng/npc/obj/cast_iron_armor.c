/* 生鐵護甲 — 冷梅莊弟子張雁來的鎧甲（使用者指定：防禦 50，2026-12-27）。 */
#include <ansi.h>
#include <armor.h>

inherit F_ARMOR;

void create()
{
    set_name("生鐵護甲", ({ "cast iron armor", "armor" }));
    set_weight(12000);
    setup_armor();

    if( !clonep() ) {
        set("unit", "件");
        set("value", 20000);
        set("long",
            "一件用生鐵打成的護甲，甲片厚實，接縫處磨得發亮，\n"
            "看得出主人穿著它走過不少路。\n");
        set("wear_as", "armor");
        set("apply_armor/armor", ([
            "armor": 50,
        ]));
    }
    setup();
}
