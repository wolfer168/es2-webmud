// /d/longan/npc/black_dragon.c — 龍安 怪物：黑龍（舊站，湖底洞底）。
// 舊站：天下只有一條，死後靈魂借魔力復活，但復活後體內不再有九轉異龍珠；有幾種獨特法術（es2tips〈龍安鎮,黑龍,九轉異龍珠〉）。
// 做法：世上還有九轉異龍珠（有人拿著、還沒用掉）時，打死黑龍也不會再吐出來；龍珠用掉了才會再有。
// 區域文件見 docs/AREA_LONGAN.md。

#include <npc.h>

#define PEARL       "/d/longan/npc/obj/dragon_pearl"
#define DRAGON_GIN  1500
#define DRAGON_KEE  3000
#define DRAGON_SEN  800

void dragon_spell();

void create()
{
    seteuid(getuid());
    set_name("黑龍", ({ "black dragon", "dragon" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("unit", "條");
    set("long", "一條通體漆黑的巨龍盤在洞底，身子比水桶還粗，鱗片一片片像生鐵鑄的，在黑暗中泛著幽光。牠的下顎微微張著，喉頭深處有一點亮光忽明忽滅，整個洞裡瀰漫著濃重的魚腥味。\n");
    set("beast_actions", ({
        ([ "action": "$N猛地一甩頭，張開血盆大口往$n的$l咬去", "damage_type": "咬傷" ]),
        ([ "action": "$N巨尾在洞壁上一拍，碎石亂飛，尾梢直掃$n的$l", "damage_type": "瘀傷" ]),
        ([ "action": "$N前爪一探，五根鐵鉤似的龍爪抓向$n的$l", "damage_type": "抓傷" ]),
    }));
    set("attitude", "aggressive");
    set("chat_chance_combat", 15);
    set("chat_msg_combat", ({
        (: dragon_spell :),
    }));
    set_beast(10);
    set_attr("con", 80);    // 形體上限照根骨算，要在 setup() 之前設
    setup();
    foreach( string st, int v in ([ "gin": DRAGON_GIN, "kee": DRAGON_KEE, "sen": DRAGON_SEN ]) ) {
        set_stat_maximum(st, v);
        set_stat_effective(st, v);
        set_stat_current(st, v);
    }
}

// 黑龍的法術：噴墨霧（傷神）或吐黑水（傷氣），打在場上所有的對手身上。
void dragon_spell()
{
    object me = this_object(), ob;
    object *enemy;

    if( !objectp(me) || !me->is_fighting() ) return;
    enemy = me->query_enemy() - ({ 0 });
    if( random(2) ) {
        message_vision("$N喉頭一鼓，噴出一大片墨黑的濃霧，霧裡隱隱傳來淒厲的哭聲！\n", me);
        foreach( ob in enemy )
            if( environment(ob) == environment(me) ) {
                tell_object(ob, "你被黑霧裹住，只覺得頭昏腦脹，眼前一陣發黑。\n");
                ob->receive_damage("sen", 30 + random(40), me);
            }
    } else {
        message_vision("$N張口吐出一股腥臭的黑水，像一條鞭子似地橫掃過來！\n", me);
        foreach( ob in enemy )
            if( environment(ob) == environment(me) ) {
                tell_object(ob, "黑水打在你身上，又冰又辣，皮肉像被刀子刮過一樣。\n");
                ob->receive_damage("kee", 60 + random(90), me);
            }
    }
}

// 世上還有九轉異龍珠，就不再吐出來（舊站：復活後的黑龍體內不再有龍珠）。
int pearl_in_world()
{
    object *all = children(PEARL);

    foreach( object ob in all )
        if( clonep(ob) && environment(ob) ) return 1;
    return 0;
}

void die()
{
    object env = environment(), pearl;

    if( env && !pearl_in_world() ) {
        pearl = new(PEARL);
        message_vision("$N一聲長嘯，龐大的身軀轟然倒下，喉頭一顆亮晶晶的珠子滾了出來。\n", this_object());
        pearl->move(env);
    } else if( env ) {
        message_vision("$N一聲長嘯，龐大的身軀轟然倒下，喉頭那點亮光卻早已不見了。\n", this_object());
    }
    ::die();
}
