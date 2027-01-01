/* /d/xueshan/npc/obj/whip_of_evil_beauties.c — 六靈妖姬鞭。肖麗穎使用（雪山客棧）。
 * 數值：咒文能力 10、法術 10、慧根 1（使用者定案，2027-01-01）。 */
#include <ansi.h>
#include <weapon.h>

inherit F_WHIP;

void create()
{
    set_name("六靈妖姬鞭", ({ "whip of evil beauties", "whip", "evil", "beauties" }));
    set_weight(4800);
    init_damage(3, 9, 65, 5, "whip");

    if( !clonep() ) {
        set("wield_as", "whip");
        set("unit", "把");
        set("value", 30000);
        set("long",
            "一條散發著淡淡胭脂香氣的軟鞭﹐整條鞭子上精細的刻畫著六位半裸的\n"
            "妖媚女子﹐握在手中有些心神不寧。\n");
        set("apply_weapon/whip", ([
            "spell": 10,
            "magic": 10,
            "wis": 1,
        ]));
    }
    setup();
}
