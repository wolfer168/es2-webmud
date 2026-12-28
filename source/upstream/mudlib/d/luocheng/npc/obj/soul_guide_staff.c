/* 引魂杖 — 引魂鬼將的兵器（雙手杖）：傷害 14～42、力量修正 80%、乘數 4；慧根+4、防禦力+20、咒文能力+20、四項傷害防禦力各+50（使用者定案，2026-12-28）。
 * 羅城鬼王一戰（d/luocheng/npc/）掉落；不是唯一物品。 */
#include <ansi.h>
#include <weapon.h>

inherit F_STAFF;

void create()
{
    set_name(BLU "引魂杖" NOR, ({ "soul-guide staff", "staff" }));
    set_weight(9000);
    init_damage(4, 8, 80, 10, "twohanded staff");

    if( !clonep() ) {
        set("wield_as", "twohanded staff");
        set("unit", "把");
        set("value", 60000);
        set("long", "一根纏滿白麻布條的雙手長杖﹐杖頭掛著一串銅鈴。搖起來聲音又細又遠﹐出殯的隊伍走過山道時﹐就是這種聲音。\n");
        set("apply_weapon/twohanded staff", ([
            "wis": 4,
            "armor": 20,
            "spell": 20,
            "armor_vs_fire": 50,
            "armor_vs_ice": 50,
            "armor_vs_lightning": 50,
            "armor_vs_wind": 50,
        ]));
    }
    setup();
}
