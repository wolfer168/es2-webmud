// spy.c — 奸細：任務三（糧倉失火）的真兇，混在巡營士兵裡。每位玩家各自一份（owner_id），
// 只回應那位玩家；現形後往轅門逃，被打倒就算落網，逃出營區或久沒人理會就自行消失，進度退回 4。
#include <npc.h>
#include <ansi.h>
#include "/d/wuwei/wuwei.h"

inherit F_VILLAGER;

private string owner_id;
private int fleeing;

void flee();

void create()
{
    seteuid(getuid());
    set_name("巡營士兵", ({ "patrol soldier", "patrol", "soldier" }));
    set_race("human");
    set_class("thief");
    set_level(30);
    set("gender", "male");
    set("age", 29);
    set("long", "武威軍營的巡營士兵，一身整齊的軍裝，走起路來步伐方正。他的靴底釘著鐵釘，走起路來喀喀作響。\n");
    set_power("B");
    setup();
    carry_object("/d/npc/obj/helmet")->wear();
    carry_object("/d/npc/obj/leather_armor")->wear();
    carry_object("/d/wuwei/npc/obj/nailed_boots")->wear();
    carry_object("/custom/weapon/pike/war_lance")->wield("twohanded pike");
    if( clonep() ) call_out("expire", 600);   // 十分鐘沒人理會就消失
}

void set_owner_id(string id) { owner_id = id; }
string query_owner_id() { return owner_id; }

private object owner() { return owner_id ? find_player(owner_id) : 0; }

// 時間到、或逃出營區：消失，進度退回 4（可以再向軍師問一次）。
void expire()
{
    object who = owner();

    if( objectp(who) && who->query(GS_STAGE) >= 4 && who->query(GS_STAGE) < 6 )
        who->set(GS_STAGE, 4);
    if( environment() )
        message_vision("$N一溜煙跑得不見人影。\n", this_object());
    destruct(this_object());
}

void accept_inquiry(object who, string key)
{
    if( !owner_id || who->query("id") != owner_id || who->query(GS_STAGE) != 4
    ||  member_array(key, ({ "火摺子", "密信", "糧倉", "fire", "letter" })) == -1 ) {
        message_vision("$N一臉不解地看著$n。\n", this_object(), who);
        return;
    }
    who->set(GS_STAGE, 5);
    do_chat(({
        (: command, "say 你……你怎麼會知道？" :),
        (: command, "say 既然被你識破，我也不留了。" :),
        (: flee :),
    }));
}

// 往轅門逃：每隔一個心跳走一步。
void flee()
{
    string path, dir;
    mapping route = ([
        "/d/wuwei/road_c" : "south",
        "/d/wuwei/road_e" : "south",
        "/d/wuwei/road_w" : "south",
        "/d/wuwei/yard_w" : "east",
        "/d/wuwei/yard"   : "east",
        "/d/wuwei/yard_e" : "east",
        "/d/wuwei/gate"   : "east",
    ]);

    if( !environment() ) return;
    fleeing = 1;
    path = base_name(environment());
    if( path == "/d/wuwei/road8" || undefinedp(route[path]) ) {
        expire();
        return;
    }
    dir = route[path];
    command("go " + dir);
    call_out("flee", 2);
}

// 被打倒：不真的死，算落網，由巡營士兵押進囚營（進度 6）。
void capture()
{
    object who = owner();

    remove_call_out("flee");
    remove_call_out("expire");
    remove_all_killer();
    if( objectp(who) && who->query(GS_STAGE) >= 4 && who->query(GS_STAGE) < 6 ) who->set(GS_STAGE, 6);
    if( environment() )
        message_vision("$N被打得再也動彈不得，隨即趕來的巡營士兵將他押走了。\n", this_object());
    call_out("vanish", 1);
}

void vanish() { if( this_object() ) destruct(this_object()); }

void die() { capture(); }

varargs void unconcious(string reason) { capture(); }
