/* /d/chin/npc/obj/eight_cave_chain.c — 青邪封鬼戰事：鬼王顝蛪身上的八穴斷鏈（NEW，設計見 docs/AREA_CHIN_WAR.md；數值使用者確認，2027-01-03）。不設唯一。 */
#include <ansi.h>
#include <weapon.h>

inherit F_WHIP;

void create()
{
    set_name("八穴斷鏈", ({ "broken chain of eight caves", "chain" }));
    set_weight(20000);
    init_damage(4, 25, 160, 10, "whip");

    if( !clonep() ) {
        set("wield_as", "whip");
        set("unit", "條");
        set("value", 80000);
        set("long", "一截從八穴鬼徑石壁裡扯出來的粗鐵鏈﹐每一節都刻著封鬼的符文﹐符文已經被黑氣蝕得看不清了。\n");
        set("apply_weapon/whip", ([
            "attack": 30,
            "damage": 15,
        ]));
    }
    setup();
}
