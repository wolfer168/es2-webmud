/* 小木匕 — 練習用的基礎武器，風城陳學亮販賣（使用者指定，2027-01-02）。
 * 傷害 1-1、力量修正 1%、乘數等級 1；主手、副手同一組數值；這類武器沒有雙握。不帶隨機詞綴。 */
#include <weapon.h>

inherit F_DAGGER;

void create()
{
    set_name("小木匕", ({ "small wooden dagger", "dagger" }));
    set_weight(1000);
    init_damage(1, 1, 1, 0, "dagger", "secondhand dagger");

    if( !clonep() ) {
        set("wield_as", ({ "dagger", "secondhand dagger" }));
        set("unit", "把");
        set("value", 100);
        set("rigidity", 10);
        set("long", "一把用硬木削成的小匕首，尖端磨得圓鈍，刺不破皮肉，只合初學的人拿來練練手法。\n");
    }
    setup();
}
