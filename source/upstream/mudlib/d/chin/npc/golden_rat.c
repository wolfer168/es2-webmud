// /d/chin/npc/golden_rat.c — 青邪宮 NPC：小金鼠（Golden rat），草原 J40，在草原裡走動。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
#include <npc.h>

/* 在草原（青邪宮的「動物園」）裡走動，不離開草原。 */
void roam()
{
    object env, room;
    mapping exits;
    string *dirs = ({});

    call_out("roam", 4);
    if( !living(this_object()) || is_fighting() || is_busy() ) return;
    if( !objectp(env = environment()) || random(100) >= 15 ) return;
    if( !mapp(exits = env->query("exits")) ) return;
    foreach( string dir, mixed dest in exits ) {
        if( !stringp(dest) || strsrch(dest, "/d/chin/") != 0 ) continue;
        if( !objectp(room = find_object(dest)) && catch(room = load_object(dest)) ) continue;
        if( objectp(room) && room->query("short") == "草原" )
            dirs += ({ dir });
    }
    if( sizeof(dirs) )
        "/cmds/std/go"->main(this_object(), dirs[random(sizeof(dirs))]);
}

void setup()
{
    ::setup();
    if( clonep() ) call_out("roam", 4);
}

void create()
{
    seteuid(getuid());
    set_name("小金鼠", ({ "golden rat", "rat" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("unit", "隻");
    set("long", "一隻毛色金黃發亮的小老鼠，看起來不像是這片草原上土生土長的，一有風吹草動便緊張得縮成一團，鬍鬚抖個不停。\n");
    set("beast_actions", ({
        ([ "action": "$N撲向$n的$l狠狠咬了一口", "damage_type": "咬傷" ]),
        ([ "action": "$N用爪子往$n的$l抓去", "damage_type": "抓傷" ]),
    }));
    set_beast(1);   // 野獸強度（1～10），數值見 daemon/race/beast.c
    setup();
}
