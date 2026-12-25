// 虎賁鋼盔 — 武威軍營軍械（虎賁套）。數值與價格見 docs/WUWEI_RANK_AND_GEAR.md。
#include <armor.h>

inherit F_HEAD_EQ;

void create()
{
    set_name("虎賁鋼盔", ({ "tiger helm", "helm", "helmet" }));
    set_weight(2000);
    setup_head_eq();

    if( !clonep() ) {
        set("unit", "頂");
        set("value", 22000);
        set("long",
            "精鋼盔頂鑄著一隻咆哮的虎頭，額前垂著兩縷朱纓，\n"
            "戴上之後，連呼吸都帶著幾分殺氣。\n");
        set("wear_as", "head_eq");
        set("apply_armor/head_eq", ([
            "armor": 14,
            "cor": 1,
        ]));
    }

    setup();
}
