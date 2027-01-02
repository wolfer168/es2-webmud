/* 小木刺 — 練習用的基礎武器，風城陳學亮販賣（使用者指定，2027-01-02）。
 * 傷害 1-1、力量修正 1%、乘數等級 1；主手、副手同一組數值；這類武器沒有雙握。不帶隨機詞綴。 */
#include <weapon.h>

inherit F_NEEDLE;

void create()
{
    set_name("小木刺", ({ "small wooden needle", "needle" }));
    set_weight(500);
    init_damage(1, 1, 1, 0, "needle", "secondhand needle");

    if( !clonep() ) {
        set("wield_as", ({ "needle", "secondhand needle" }));
        set("unit", "支");
        set("value", 100);
        set("rigidity", 10);
        set("long", "一支用硬木削成的細刺，打磨得十分光滑，尖端並不銳利，只合初學的人拿來練練準頭。\n");
    }
    setup();
}
