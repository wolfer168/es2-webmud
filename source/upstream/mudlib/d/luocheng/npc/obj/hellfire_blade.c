/* 赤獄斬鬼刀 — 赤獄鬼將的兵器（雙手刀，新做）：傷害 11～83（妖刀赤獄的 120%）、力量修正 90%、乘數 3；攻勢等級+20、攻擊能力值+20（使用者定案，2026-12-28）。
 * 羅城鬼王一戰（d/luocheng/npc/）掉落；不是唯一物品。 */
#include <ansi.h>
#include <weapon.h>

inherit F_BLADE;

void create()
{
    set_name(RED "赤獄斬鬼刀" NOR, ({ "hellfire blade", "blade" }));
    set_weight(16000);
    init_damage(3, 25, 90, 8, "twohanded blade");

    if( !clonep() ) {
        set("wield_as", "twohanded blade");
        set("unit", "把");
        set("value", 70000);
        set("long", "一把刀身暗紅的長刀﹐刀背一排細齒﹐像是誰的牙齒嵌在上頭。握得久了﹐耳邊總有人在喊殺。\n");
        set("apply_weapon/twohanded blade", ([
            "intimidate": 20,
            "attack": 20,
        ]));
    }
    setup();
}
