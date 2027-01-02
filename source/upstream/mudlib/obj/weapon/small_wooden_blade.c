/* 小木刀 — 練習用的基礎武器，風城陳學亮販賣（使用者指定，2027-01-02）。
 * 傷害 1-1、力量修正 1%、乘數等級 1；主手、副手、雙握都是同一組數值。不帶隨機詞綴。 */
#include <weapon.h>

inherit F_BLADE;

void create()
{
    set_name("小木刀", ({ "small wooden blade", "blade" }));
    set_weight(2000);
    init_damage(1, 1, 1, 0, "blade", "secondhand blade", "twohanded blade");

    if( !clonep() ) {
        set("wield_as", ({ "blade", "secondhand blade", "twohanded blade" }));
        set("unit", "把");
        set("value", 100);
        set("rigidity", 10);
        set("long", "一把用硬木削成的小刀，刀身微彎，刀口圓鈍，只合初學的人拿來練練刀路。\n");
    }
    setup();
}
