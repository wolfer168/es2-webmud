// war_horse.c — 武威軍營馬廄的戰馬（野獸強度 4，不主動攻擊）。

#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("戰馬", ({ "war horse", "war", "horse" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("long", @LONG
一匹毛色油亮的軍馬，肩高腿長，鼻息粗重，低頭嚼著槽裡的草料，偶爾刨一下地面。
LONG
    );
    set("unit", "匹");
    set("beast_actions", ({
        ([ "action": "$N後腿猛地一蹬，往$n的$l踢去", "damage_type": "瘀傷" ]),
        ([ "action": "$N前蹄人立而起，往$n的$l踏去", "damage_type": "瘀傷" ]),
        ([ "action": "$N張嘴往$n的$l咬去", "damage_type": "咬傷" ])
    }));
    set_beast(4);
    setup();
}
