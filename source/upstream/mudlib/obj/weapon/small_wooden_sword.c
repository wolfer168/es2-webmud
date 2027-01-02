/* 小木劍 — 練習用的基礎武器，風城陳學亮販賣（使用者指定，2027-01-02）。
 * 傷害 1-1、力量修正 1%、乘數等級 1；主手、副手、雙握都是同一組數值。不帶隨機詞綴。 */
#include <weapon.h>

inherit F_SWORD;

void create()
{
    set_name("小木劍", ({ "small wooden sword", "sword" }));
    set_weight(2000);
    init_damage(1, 1, 1, 0, "sword", "secondhand sword", "twohanded sword");

    if( !clonep() ) {
        set("wield_as", ({ "sword", "secondhand sword", "twohanded sword" }));
        set("unit", "把");
        set("value", 100);
        set("rigidity", 10);
        set("long", "一把用硬木削成的小劍，劍身平直，兩側並未開鋒，只合初學的人拿來練練劍招。\n");
    }
    setup();
}
