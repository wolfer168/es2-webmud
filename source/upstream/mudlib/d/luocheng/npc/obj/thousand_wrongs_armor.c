/* 千冤甲 — 鬼王散殃的鎧甲：膂力+3、膽識+3、傷害力+10（使用者定案，2026-12-28）。
 * 羅城鬼王一戰（d/luocheng/npc/san_yang.c）掉落；不是唯一物品。 */
#include <ansi.h>
#include <armor.h>

inherit F_ARMOR;

void create()
{
    set_name(BLU "千冤甲" NOR, ({ "thousand-wrongs armor", "armor" }));
    set_weight(12000);
    setup_armor();

    if( !clonep() ) {
        set("unit", "副");
        set("value", 60000);
        set("long", "一副黑沉沉的鐵甲﹐每一片甲葉上都刻著一個人名﹐深淺不一﹐全是散殃吞下的冤魂。穿在身上﹐甲葉相碰的聲音像有人在咬牙。\n");
        set("wear_as", "armor");
        set("apply_armor/armor", ([
            "str": 3,
            "cor": 3,
            "damage": 10,
        ]));
    }
    setup();
}
