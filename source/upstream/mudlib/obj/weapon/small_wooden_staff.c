/* 小木杖 — 練習用的基礎武器，風城陳學亮販賣（使用者指定，2027-01-02）。
 * 傷害 1-1、力量修正 1%、乘數等級 1；主手、副手、雙握都是同一組數值。不帶隨機詞綴。 */
#include <weapon.h>

inherit F_STAFF;

void create()
{
    set_name("小木杖", ({ "small wooden staff", "staff" }));
    set_weight(2000);
    init_damage(1, 1, 1, 0, "staff", "secondhand staff", "twohanded staff");

    if( !clonep() ) {
        set("wield_as", ({ "staff", "secondhand staff", "twohanded staff" }));
        set("unit", "根");
        set("value", 100);
        set("rigidity", 10);
        set("long", "一根用硬木削成的小杖，杖身筆直光滑，份量甚輕，只合初學的人拿來練練杖法。\n");
    }
    setup();
}
