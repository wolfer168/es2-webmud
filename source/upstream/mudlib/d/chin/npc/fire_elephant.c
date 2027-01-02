// /d/chin/npc/fire_elephant.c — 青邪宮 NPC：太炎魔象（Inferno-fire elephant），八穴鬼徑第七關商曲室。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("太炎魔象", ({ "inferno-fire elephant", "elephant" }));
    set_race("beast");
    set_class("commoner");
    set_level(80);
    set("age", 800);
    set("unit", "頭");
    set("long", "一頭身形巨大如小山的魔象，通體泛著暗紅色的光，每一次吐息都噴出灼人的熱浪，連四周的石壁都被烤得發燙。牠被鎖在這裡已不知幾百年，一雙眼睛卻仍燒著暴戾的火光。\n");
    set("beast_actions", ({
        ([ "action": "$N揚起長鼻往$n的$l狠狠抽去", "damage_type": "瘀傷" ]),
        ([ "action": "$N低頭挺著一對獠牙往$n的$l直撞過去", "damage_type": "撞傷" ]),
        ([ "action": "$N人立而起，巨大的前蹄往$n的$l踏落", "damage_type": "瘀傷" ]),
    }));
    set_skill("taoism-fire", 160);
    map_skill("spells", "taoism-fire");
    set_attr("wis", 35);
    set("chat_chance_combat", 30);
    set("chat_msg_combat", ({
        (: command, "cast 2" :),
        (: command, "cast 3" :),
    }));
    set_beast(8);   // 野獸強度（1～10），數值見 daemon/race/beast.c
    set("hunt_msg", "$N長鼻高揚﹐噴出一股灼人的熱浪﹐轟隆隆地朝$n衝了過來！");   // 記仇敘述（combatd.c hunt_msg，使用者確認，2027-01-02）
    setup();
    // 野獸強度只給精、氣；施火咒要用神，另外補上（火咒，靈性 35：設計表）。
    set_stat_maximum("sen", 300);
    set_stat_effective("sen", 300);
    set_stat_current("sen", 300);
}
