/* 鬼燐劍 — 燐火鬼將的兵器（雙手劍）：比照邪劍燹日，傷害 9～60、力量修正 80%、乘數 3；膽識+2、傷害力+10（使用者定案，2026-12-28）。
 * 羅城鬼王一戰（d/luocheng/npc/）掉落；不是唯一物品。 */
#include <ansi.h>
#include <weapon.h>

inherit F_SWORD;

void create()
{
    set_name(BLU "鬼燐劍" NOR, ({ "phosphor sword", "sword" }));
    set_weight(15000);
    init_damage(3, 18, 80, 6, "twohanded sword");

    if( !clonep() ) {
        set("wield_as", "twohanded sword");
        set("unit", "把");
        set("value", 60000);
        set("long", "一柄長過常人的雙手劍﹐劍身是發青的骨白色﹐陰暗處會浮起幾點藍綠的燐火。握劍的人膽子跟著粗了﹐殺心也跟著重了。\n");
        set("apply_weapon/twohanded sword", ([
            "cor": 2,
            "damage": 10,
        ]));
    }
    setup();
}
