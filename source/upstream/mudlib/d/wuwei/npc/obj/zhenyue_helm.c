// 鎮嶽重盔 — 武威軍營軍械（鎮嶽套）。數值與價格見 docs/WUWEI_RANK_AND_GEAR.md。
#include <armor.h>

inherit F_HEAD_EQ;

void create()
{
    set_name("鎮嶽重盔", ({ "zhenyue helm", "helm", "helmet" }));
    set_weight(2000);
    setup_head_eq();

    if( !clonep() ) {
        set("unit", "頂");
        set("value", 45000);
        set("long",
            "厚重的玄鐵盔，盔面刻著層層疊疊的山形紋，\n"
            "戴在頭上如同扛著一座小山，卻讓人心神沉穩，寸步不移。\n");
        set("wear_as", "head_eq");
        set("apply_armor/head_eq", ([
            "armor": 20,
            "cor": 2,
        ]));
    }

    setup();
}
