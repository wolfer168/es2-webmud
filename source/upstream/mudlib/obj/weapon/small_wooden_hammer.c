/* 小木槌 — 練習用的基礎武器，風城陳學亮販賣（使用者指定，2027-01-02）。
 * 傷害 1-1、力量修正 1%、乘數等級 1；主手、副手、雙握都是同一組數值。不帶隨機詞綴。 */
#include <weapon.h>

inherit F_BLUNT;

void create()
{
    set_name("小木槌", ({ "small wooden hammer", "hammer" }));
    set_weight(2000);
    init_damage(1, 1, 1, 0, "blunt", "secondhand blunt", "twohanded blunt");

    if( !clonep() ) {
        set("wield_as", ({ "blunt", "secondhand blunt", "twohanded blunt" }));
        set("unit", "柄");
        set("value", 100);
        set("rigidity", 10);
        set("long", "一柄用整塊硬木刻成的小槌，槌頭圓滾滾的，掂在手裡輕飄飄，只合初學的人拿來練練腕力。\n");
    }
    setup();
}
