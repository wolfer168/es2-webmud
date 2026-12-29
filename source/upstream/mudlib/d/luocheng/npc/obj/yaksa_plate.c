/* 夜叉戰甲（yaksa plate）：夜叉專用，慧根+2、膽識+2、防禦力+30（使用者定案，2026-12-28）。
 * 2026-12-29 使用者指示：由「夜叉華服」（衣袍）改為「夜叉戰甲」（鎧甲），數值不變，敘述重寫。
 * 羅城收魂傘任務的獎品（交出 63～80 隻時十二件種族裝備隨機一件；d/luocheng/npc/soul_umbrella.h）。 */
#include <ansi.h>
#include <armor.h>

inherit F_ARMOR;

// 種族裝備：只有夜叉能穿戴。
varargs int wear(string on_part)
{
    object owner = environment();

    if( objectp(owner) && owner->query_race() != "yaksa" )
        return notify_fail("只有夜叉才能穿戴這樣東西。\n");
    return ::wear(on_part);
}

void create()
{
    set_name("夜叉戰甲", ({ "yaksa plate", "plate", "armor" }));
    set_weight(9000);
    setup_armor();

    if( !clonep() ) {
        set("unit", "副");
        set("value", 30000);
        set("long", "一副黑鐵打成的戰甲﹐胸前鑄著一張青面獠牙的夜叉臉﹐兩片護肩高高翹起﹐像是頭上生了角。甲葉邊緣磨得雪亮﹐縫裡卻洗不掉一層暗紅。穿在身上沉甸甸的﹐一股煞氣直衝頂門。\n");
        set("wear_as", "armor");
        set("apply_armor/armor", ([
            "wis": 2,
            "cor": 2,
            "armor": 30,
        ]));
    }
    setup();
}
