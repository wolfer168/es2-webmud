/* 碎魄鎚 — 碎魄鬼將的兵器（雙手鎚）：傷害 50～150、力量修正 166%、乘數 5；傷害力+25、行動力-100；膂力不到 45 拿不起來（使用者定案，2026-12-28）。
 * 羅城鬼王一戰（d/luocheng/npc/）掉落；不是唯一物品。 */
#include <ansi.h>
#include <weapon.h>

inherit F_BLUNT;

// 膂力不到 45 提不起來（使用者定案，2026-12-28）。
varargs int wield(string as_skill)
{
    object owner = environment();

    if( objectp(owner) && owner->query_attr("str") < 45 )
        return notify_fail("你的膂力不夠﹐連碎魄鎚都提不起來。\n");
    return ::wield(as_skill);
}

void create()
{
    set_name(RED "碎魄鎚" NOR, ({ "soul-crusher hammer", "hammer" }));
    set_weight(32000);
    init_damage(5, 21, 166, 45, "twohanded blunt");

    if( !clonep() ) {
        set("wield_as", "twohanded blunt");
        set("unit", "把");
        set("value", 90000);
        set("long", "一柄比人還沉的雙手巨鎚﹐鎚頭是一整塊黑鐵﹐上面密密麻麻全是指甲抓過的痕跡。沒有過人的膂力﹐連提都提不起來。\n");
        set("apply_weapon/twohanded blunt", ([
            "damage": 25,
            "move": -100,
        ]));
    }
    setup();
}
