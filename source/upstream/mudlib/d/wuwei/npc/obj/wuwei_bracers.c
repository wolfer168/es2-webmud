// 武威護腕 — 武威軍營軍械（武威套）。數值與價格見 docs/WUWEI_RANK_AND_GEAR.md。
#include <armor.h>

inherit F_HAND_EQ;

void create()
{
    set_name("武威護腕", ({ "wuwei bracers", "bracers", "gloves" }));
    set_weight(400);
    setup_hand_eq();

    if( !clonep() ) {
        set("unit", "副");
        set("value", 2000);
        set("long",
            "牛皮縫成的護腕，內襯粗布，腕口用皮繩勒緊，握槍時不易滑動。\n");
        set("wear_as", "hand_eq");
        set("apply_armor/hand_eq", ([
            "armor": 4,
        ]));
    }

    setup();
}
