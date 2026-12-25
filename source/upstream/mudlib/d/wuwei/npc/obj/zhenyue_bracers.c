// 鎮嶽護腕 — 武威軍營軍械（鎮嶽套）。數值與價格見 docs/WUWEI_RANK_AND_GEAR.md。
#include <armor.h>

inherit F_HAND_EQ;

void create()
{
    set_name("鎮嶽護腕", ({ "zhenyue bracers", "bracers", "gloves" }));
    set_weight(800);
    setup_hand_eq();

    if( !clonep() ) {
        set("unit", "副");
        set("value", 40000);
        set("long",
            "玄鐵鑄成的護腕，腕口刻著山嶽紋，沉重非常，\n"
            "卻能讓持槍的手穩如磐石。\n");
        set("wear_as", "hand_eq");
        set("apply_armor/hand_eq", ([
            "armor": 22,
            "attack": 15,
            "twohanded pike": 5,
        ]));
    }

    setup();
}
