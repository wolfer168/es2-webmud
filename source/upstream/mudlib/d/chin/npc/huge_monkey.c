// /d/chin/npc/huge_monkey.c — 青邪宮 NPC：雪白巨猿（Huge monkey），T28 賓客室側房，陷空島島主邯逸山養的。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
#include <npc.h>

/* 護主：陷空島島主邯逸山（同房間）被人攻擊時一起出手。 */
void guard_master()
{
    object master;

    call_out("guard_master", 2);
    if( !living(this_object()) || !environment() ) return;
    if( !objectp(master = present("island master", environment())) || !master->is_fighting() ) return;
    foreach( object enemy in master->query_enemy() )
        if( objectp(enemy) && environment(enemy) == environment() && !is_fighting(enemy) ) {
            message_vision("$N見主人受到攻擊，怒吼一聲朝$n撲了過去！\n", this_object(), enemy);
            kill_ob(enemy);
        }
}

void setup()
{
    ::setup();
    if( clonep() ) call_out("guard_master", 2);
}

void create()
{
    seteuid(getuid());
    set_name("雪白巨猿", ({ "huge monkey", "monkey" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("unit", "頭");
    set("long", "一頭渾身雪白長毛的巨猿，站起來比常人還高出一個頭，是陷空島島主邯逸山親手飼養的奇獸。牠頗通人性，總是寸步不離地守在主人身邊，一雙金黃的眼睛警覺地盯著每個靠近的人。\n");
    set("beast_actions", ({
        ([ "action": "$N掄起長臂往$n的$l砸去", "damage_type": "瘀傷" ]),
        ([ "action": "$N齜著牙往$n的$l咬去", "damage_type": "咬傷" ]),
    }));
    set_beast(6);   // 野獸強度（1～10），數值見 daemon/race/beast.c
    set("hunt_msg", "$N一見$n便捶胸怒吼﹐掄起雙臂直撲過來！");   // 記仇敘述（combatd.c hunt_msg，使用者確認，2027-01-02）
    setup();
}
