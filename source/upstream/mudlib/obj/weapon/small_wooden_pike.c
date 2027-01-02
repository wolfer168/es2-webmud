/* 小木槍 — 練習用的基礎武器，風城陳學亮販賣（使用者指定，2027-01-02）。
 * 傷害 1-1、力量修正 1%、乘數等級 1；主手、副手、雙握都是同一組數值。不帶隨機詞綴。 */
#include <weapon.h>

inherit F_PIKE;

void create()
{
    set_name("小木槍", ({ "small wooden pike", "pike" }));
    set_weight(2000);
    init_damage(1, 1, 1, 0, "pike", "secondhand pike", "twohanded pike");

    if( !clonep() ) {
        set("wield_as", ({ "pike", "secondhand pike", "twohanded pike" }));
        set("unit", "桿");
        set("value", 100);
        set("rigidity", 10);
        set("long", "一桿用硬木削成的小槍，槍頭與槍身連成一氣，槍尖圓鈍，只合初學的人拿來練練架式。\n");
    }
    setup();
}
