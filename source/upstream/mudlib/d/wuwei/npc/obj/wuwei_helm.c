// 武威鐵盔 — 武威軍營軍械（武威套）。數值與價格見 docs/WUWEI_RANK_AND_GEAR.md。
#include <armor.h>

inherit F_HEAD_EQ;

void create()
{
    set_name("武威鐵盔", ({ "wuwei helm", "helm", "helmet" }));
    set_weight(2000);
    setup_head_eq();

    if( !clonep() ) {
        set("unit", "頂");
        set("value", 2000);
        set("long",
            "一頂尋常的鐵盔，盔頂插著一根短短的紅纓，是武威營新兵的制式裝備。\n");
        set("wear_as", "head_eq");
        set("apply_armor/head_eq", ([
            "armor": 4,
        ]));
    }

    setup();
}
