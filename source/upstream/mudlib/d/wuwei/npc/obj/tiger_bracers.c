// 虎賁護腕 — 武威軍營軍械（虎賁套）。數值與價格見 docs/WUWEI_RANK_AND_GEAR.md。
#include <armor.h>

inherit F_HAND_EQ;

void create()
{
    set_name("虎賁護腕", ({ "tiger bracers", "bracers", "gloves" }));
    set_weight(800);
    setup_hand_eq();

    if( !clonep() ) {
        set("unit", "副");
        set("value", 22000);
        set("long",
            "精鋼鑄成的護腕，表面浮雕著虎爪紋樣，腕內襯著軟皮，握槍極穩。\n");
        set("wear_as", "hand_eq");
        set("apply_armor/hand_eq", ([
            "armor": 15,
            "attack": 10,
        ]));
    }

    setup();
}
