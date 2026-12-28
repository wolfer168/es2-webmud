/* 黑齒護面（blackteeth mask）：黑齒專用，膂力+3、膽識+3、防禦力+25、傷害力+10（使用者定案，2026-12-28）。
 * 羅城收魂傘任務的獎品（交出 63～80 隻時十二件種族裝備隨機一件；d/luocheng/npc/soul_umbrella.h）。 */
#include <ansi.h>
#include <armor.h>

inherit F_HEAD_EQ;

// 種族裝備：只有黑齒能穿戴。
varargs int wear(string on_part)
{
    object owner = environment();

    if( objectp(owner) && owner->query_race() != "blackteeth" )
        return notify_fail("只有黑齒才能穿戴這樣東西。\n");
    return ::wear(on_part);
}

void create()
{
    set_name("黑齒護面", ({ "blackteeth mask", "mask", "helmet" }));
    set_weight(1000);
    setup_head_eq();

    if( !clonep() ) {
        set("unit", "張");
        set("value", 30000);
        set("long", "一張黑鐵護面﹐只遮住下半張臉﹐嘴部鑄成一排漆黑的利齒﹐咬合處磨得發亮。戴上之後說話悶聲悶氣的﹐一開口就像要咬人。\n");
        set("wear_as", "head_eq");
        set("apply_armor/head_eq", ([
            "str": 3,
            "cor": 3,
            "armor": 25,
            "damage": 10,
        ]));
    }
    setup();
}
