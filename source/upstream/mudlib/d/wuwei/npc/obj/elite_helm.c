// 銳士鐵盔 — 武威軍營軍械（銳士套）。數值與價格見 docs/WUWEI_RANK_AND_GEAR.md。
#include <armor.h>

inherit F_HEAD_EQ;

void create()
{
    set_name("銳士鐵盔", ({ "elite helm", "helm", "helmet" }));
    set_weight(2000);
    setup_head_eq();

    if( !clonep() ) {
        set("unit", "頂");
        set("value", 8000);
        set("long",
            "精鐵打造的頭盔，兩側護耳以銅釘固定，盔簷壓得低低的，\n"
            "只露出一雙警醒的眼睛。\n");
        set("wear_as", "head_eq");
        set("apply_armor/head_eq", ([
            "armor": 9,
        ]));
    }

    setup();
}
