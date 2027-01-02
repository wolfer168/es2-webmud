// /d/sanyan/npc/cave_beast.c — 三煙谷的野獸：岩獸（Cave beast），住在煙口山縫裡。
// 舊站只留下名字：殺了之後「你從岩獸的屍體身上搜出一顆岩心」（es2_pal〈ES2-Quest〉）；
// 李勇說「岩心就是那畜生的心臟」（es2tips〈旱魃簪 濁魚珠〉）。敘述新寫。
// 野獸強度 8、主動攻擊（使用者定案，2027-01-02）；屍體可以用解牲技巧支解。

#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("岩獸", ({ "cave beast", "cave", "beast" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("long", "一頭渾身覆著灰黑硬殼的怪獸，身軀粗壯得像塊會走動的岩石，硬殼縫隙裡透出暗紅的光，彷彿肚子裡燒著一團火。牠喘息時噴出的氣帶著濃濃的硫磺味。\n");
    set("unit", "頭");
    set("beast_actions", ({
        ([ "action": "$N低頭猛衝過來﹐一身硬殼直撞$n的$l", "damage_type": "瘀傷" ]),
        ([ "action": "$N張開大口﹐噴出一股滾燙的硫磺氣﹐燎向$n的$l", "damage_type": "灼傷" ]),
        ([ "action": "$N人立而起﹐兩隻粗爪當頭砸向$n的$l", "damage_type": "瘀傷" ]),
    }));
    set_beast(8);
    set("attitude", "aggressive");
    set("hunt_msg", "$N硬殼一震﹐噴著硫磺氣﹐轟然朝$n撞了過來！");   // 記仇敘述（combatd.c hunt_msg，使用者確認，2027-01-02）
    setup();
    carry_object(__DIR__"obj/rock_core");
}
