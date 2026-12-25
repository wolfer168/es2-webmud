// 銳士護腕 — 武威軍營軍械（銳士套）。數值與價格見 docs/WUWEI_RANK_AND_GEAR.md。
#include <armor.h>

inherit F_HAND_EQ;

void create()
{
    set_name("銳士護腕", ({ "elite bracers", "bracers", "gloves" }));
    set_weight(800);
    setup_hand_eq();

    if( !clonep() ) {
        set("unit", "副");
        set("value", 9000);
        set("long",
            "鑲著鐵片的牛皮護腕，腕口收得極緊，出槍時手腕不致發軟。\n");
        set("wear_as", "hand_eq");
        set("apply_armor/hand_eq", ([
            "armor": 10,
            "attack": 5,
        ]));
    }

    setup();
}
