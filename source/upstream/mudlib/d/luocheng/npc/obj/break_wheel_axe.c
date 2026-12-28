/* 斷輪斧 — 鬼王散殃的兵器（雙手斧）：傷害 31～99、力量修正 150%、乘數 4；攻擊能力值+30、傷害力+10、防禦力-20（使用者定案，2026-12-28）。
 * 羅城鬼王一戰（d/luocheng/npc/）掉落；不是唯一物品。 */
#include <ansi.h>
#include <weapon.h>

inherit F_AXE;

void create()
{
    set_name(RED "斷輪斧" NOR, ({ "break-wheel axe", "axe" }));
    set_weight(26000);
    init_damage(4, 18, 150, 27, "twohanded axe");

    if( !clonep() ) {
        set("wield_as", "twohanded axe");
        set("unit", "把");
        set("value", 90000);
        set("long", "一柄斧刃寬過門板的巨斧﹐斧面鑄著一只裂成兩半的轉輪。死在斧下的人進不了輪迴﹐只能困在斧裡﹐替持斧的人添一分凶性。\n");
        set("apply_weapon/twohanded axe", ([
            "attack": 30,
            "damage": 10,
            "armor": -20,
        ]));
    }
    setup();
}
