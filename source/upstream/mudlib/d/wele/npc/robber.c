// /d/wele/npc/robber.c — 「怒目低眉」任務第三關（怒目）：兆隱官道攔路搶劫進香客的惡徒。
// 救完白鹿後由無念大師放到兆隱官道（wele_quest_owner 記著是誰的）。
// 要做的是出手降伏：把他打到求饒（不必殺），他丟下兵器逃走、香客得救。
// 十分鐘內沒有制服他（袖手不管或逃開），他搶完就走，任務失敗，要隔一段時間再試（使用者同意，2026-12-24）。
#include <ansi.h>
#include <npc.h>
inherit F_FIGHTER;

#define ABBOT   "/d/wele/npc/abbot_wu_nian"
#define LIFE    600

int beaten;

void create()
{
    seteuid(getuid());
    set_name("惡徒", ({ "robber" }));
    set_race("human");
    set_class("fighter");
    set_level(45);
    set("gender", "male");
    set("age", 32);
    set("long", "一個滿臉橫肉的漢子，敞著衣襟，手裡拎著一把明晃晃的鋼刀，正揪著一個進香客的衣領，要他把身上的香火錢全掏出來。\n");
    set("chat_chance", 8);
    set("chat_msg", ({
        (: command, "say 進香﹖老子就是你的菩薩﹐錢拿來﹗" :),
        (: command, "emote 揪著進香客的衣領﹐把刀背往他臉上拍了兩下。" :),
        (: command, "say 看甚麼看﹖識相的就滾遠些﹗" :),
    }));
    set_power("A");
    setup();
    carry_object("/d/npc/obj/coarse_cloth")->wear();
    carry_object("/d/snow/npc/obj/large_blade")->wield("twohanded blade");
    if( clonep() ) call_out("leave", LIFE);
}

private object owner()
{
    return find_player(query("wele_quest_owner"));
}

/* 被打到求饒：丟下兵器逃走；是接任務的人打的才算過關。 */
void surrender(object who)
{
    object me = owner();

    if( beaten ) return;
    beaten = 1;
    remove_all_enemy();
    message_vision("$N撲通一聲跪倒在地﹐連連磕頭求饒﹐把刀往地上一扔﹐連滾帶爬地逃了。\n", this_object());
    if( objectp(me) && (who == me || !objectp(who)) && environment(me) == environment() ) {
        tell_object(me, "被搶的進香客驚魂甫定﹐對你千恩萬謝。\n");
        me->set("wele/nuhmu/robber", 1);
    }
    foreach( object ob in all_inventory(this_object()) ) destruct(ob);
    destruct(this_object());
}

varargs void unconcious(string reason)
{
    if( beaten ) return;
    remove_all_enemy();
    call_out("surrender", 0, last_damage_giver());
}

void lose_fight(object opponent)
{
    call_out("surrender", 0, opponent);
}

void die()
{
    surrender(last_damage_giver());
}

/* 沒人制服他：搶完就走，任務失敗。 */
void leave()
{
    object me = owner();

    if( beaten || !environment() ) return;
    if( is_fighting() ) {
        call_out("leave", 30);
        return;
    }
    message_vision("$N把搶來的錢往懷裡一揣﹐罵罵咧咧地走了。\n", this_object());
    if( objectp(me) ) ABBOT->quest_failed(me, "robber");
    destruct(this_object());
}
