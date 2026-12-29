// /d/luocheng/npc/san_yang.c — 羅城：鬼王散殃。收魂傘裡收了 81 隻以上的孤魂野鬼交給法壇小院的一僧一道，
// 兩人開壇超度時地府裂開，他從地縫裡爬出來（d/luocheng/npc/soul_umbrella.h 的 TALK_BOSS）。
// 設計見 docs/AREA_LUOCHENG.md「鬼王散殃」（使用者定案，2026-12-28）：
//   - 70 級、S 級、軍人；精／氣／神 2500／4000／1200、根骨 80（2026-12-29）；名字用紅色、鬼將用暗藍。
//   - 出場先不動手，大笑一僧一道好心做壞事；說完（start_battle）對在場的玩家與一僧一道出手，
//     四名鬼將一次全部叫出來，一登場就對在場所有人出手（2026-12-29 改：原本每隔 2 tick 一名）。
//   - 瀕死時先吞鬼將的屍體（兵器裝備留在地上），沒有屍體才抓活著的鬼將吞下（裝備跟著消失），吞了就補滿（2026-12-29）。
//   - 施展狂擊（berserk）不扣氣，扣精照舊。
//   - 身上的千冤甲、斷輪斧、踏冥護腿、縛魂索都不是唯一物品。
//   - 脫離戰鬥也不會自己消失，要等法壇小院重置（reborn）才帶著鬼將退回地縫（2026-12-29）。

#include <ansi.h>
#include <npc.h>

#define SAN_GIN     2500
#define SAN_KEE     4000    // 使用者指示，2026-12-29（原 2500）
#define SAN_SEN     1200
#define OBJ         "/d/luocheng/npc/obj/"
#define NPCDIR      "/d/luocheng/npc/"

string *GENERALS = ({ "general_hellfire", "general_phosphor", "general_soul_guide", "general_soul_crusher" });
string *GENERAL_NAMES = ({ "赤獄鬼將", "燐火鬼將", "引魂鬼將", "碎魄鬼將" });

static int berserking, battle;

void do_berserk();

varargs string name(int raw)
{
    string str = ::name(raw);
    return raw ? str : RED + str + NOR;
}

varargs string short(int raw)
{
    string str = ::short(raw);
    return raw ? str : RED + str + NOR;
}

void create()
{
    seteuid(getuid());
    set_name("散殃", ({ "san-yang", "san yang" }));
    set("title", BLU "鬼王" NOR);
    set_race("human");
    set_class("soldier");
    set_level(70);
    set("gender", "male");
    set("age", 300);
    set("attitude", "peaceful");   // 出場先不動手，start_battle() 才開打
    set("long", "散殃本是枉死城裡押送回殃亡魂的鬼卒﹐押不回去的冤魂他就吞下肚﹐吞得多了﹐怨氣比閻羅殿上的鬼將還重﹐索性自立為王﹐蹲在陰陽交界處﹐等人間開一道縫。他身形比常人高出一截﹐渾身裹著黑氣﹐眼裡兩團暗紅的光﹐一張嘴就是一股腥臭。\n");
    set("no_slave", 1);
    set_stat_maximum("gin", SAN_GIN);
    set_stat_maximum("kee", SAN_KEE);
    set_stat_maximum("sen", SAN_SEN);
    set_power("S");
    set_attr("con", 80);   // 根骨 80（使用者指示，2026-12-29）；要在 setup() 前設，形體上限才會照根骨 x 5 算成 400
    setup();
    foreach( string st, int v in ([ "gin": SAN_GIN, "kee": SAN_KEE, "sen": SAN_SEN ]) ) {
        set_stat_effective(st, v);
        set_stat_current(st, v);
    }
    set("chat_msg_combat", ({ (: do_berserk :) }));
    set("chat_chance_combat", 30);
    carry_object(OBJ "thousand_wrongs_armor")->wear();
    carry_object(OBJ "nether_legs")->wear();
    carry_object(OBJ "soul_binding_rope")->wear();
    carry_object(OBJ "break_wheel_axe")->wield("twohanded axe");
}

// 出場台詞由法壇小院的一僧一道帶著唸（soul_umbrella.h 的 TALK_BOSS）。
void umb_cmd(string str) { command(str); }

void do_berserk()
{
    berserking = 1;
    command("berserk");
    berserking = 0;
}

// 狂擊不扣氣（使用者定案，2026-12-28）。
varargs int consume_stat(string type, int damage, object who)
{
    if( berserking && type == "kee" ) return 0;
    return ::consume_stat(type, damage, who);
}

/* ------------------------------------------------------------------
 * 開打、叫鬼將
 * ------------------------------------------------------------------ */

// 對在場的玩家、空空和尚、隨緣老道出手。
void attack_all(object who)
{
    object env = environment(who);

    if( !env ) return;
    foreach( object ob in all_inventory(env) ) {
        if( ob == who || !living(ob) || ob->query("life_form") == "ghost" ) continue;   // 死了變鬼的玩家不算
        if( !userp(ob) && !ob->id("taoist sui-yuan") && !ob->id("bonze kong-kong") ) continue;
        who->kill_ob(ob);
        ob->kill_ob(who);
    }
}

void summon_general(int i)
{
    object g;

    if( !this_object() || !environment() || i >= sizeof(GENERALS) ) return;
    g = new(NPCDIR + GENERALS[i]);
    g->move(environment());
    message_vision(CYN "散殃一揮手﹐地縫裡爬出一名披著殘甲的鬼將﹐正是$N。\n" NOR, g);
    attack_all(g);
}

// 四名鬼將一次全部叫出來（使用者指示，2026-12-29；原本每隔 2 tick 一名）。
void summon_all()
{
    for( int i = 0; i < sizeof(GENERALS); i++ ) summon_general(i);
}

void start_battle(object me)
{
    if( battle || !environment() ) return;
    battle = 1;
    environment()->set_temp("luocheng_boss", 1);
    set("attitude", "aggressive");
    summon_all();
    attack_all(this_object());
    // 下 kill 之後才開口，前後各空一行（使用者指示，2026-12-29）。
    message_vision("\n$N說道﹕" HIG "一個也別想走！\n" NOR "\n", this_object());
}

/* ------------------------------------------------------------------
 * 瀕死吞鬼將、退場
 * ------------------------------------------------------------------ */

int near_death()
{
    mapping ex = query_exhausted(), de = query_destroyed();

    foreach( string st in ({ "gin", "kee", "sen", "HP" }) ) {
        if( (mapp(ex) && ex[st]) || (mapp(de) && de[st]) ) return 1;
        if( query_stat_maximum(st) > 0 && query_stat(st) * 10 < query_stat_maximum(st) ) return 1;
    }
    return 0;
}

void restore_all()
{
    foreach( string st in ({ "gin", "kee", "sen", "HP" }) ) {
        if( query_stat_maximum(st) <= 0 ) continue;
        set_stat_effective(st, query_stat_maximum(st));
        set_stat_current(st, query_stat_maximum(st));
    }
    clear_statistic_flags();
}

// 先吞鬼將的屍體（屍體上的兵器裝備留在地上）；沒有屍體才抓活著的鬼將吞下（他身上的裝備跟著消失）。
// 吞到了回傳 1。（使用者指示，2026-12-29）
int devour()
{
    object env = environment();

    foreach( object ob in all_inventory(env) ) {
        if( member_array(ob->query("victim_name"), GENERAL_NAMES) < 0 ) continue;
        message_vision(CYN "$N撲到" + ob->name() + "上﹐撕下一大塊塞進嘴裡﹐身上的黑氣又濃了幾分。\n" NOR, this_object());
        all_inventory(ob)->move(env);   // 鬼將的兵器裝備留在地上
        destruct(ob);
        restore_all();
        return 1;
    }
    foreach( object ob in all_inventory(env) ) {
        if( ob->query("luocheng_general") && !ob->is_corpse() ) {   // 昏倒的鬼將也算
            message_vision(CYN "$N一把抓住$n﹐張口就吞了下去﹐身上的傷口一下子合攏了。\n" NOR, this_object(), ob);
            foreach( object it in all_inventory(ob) ) destruct(it);   // 連人帶兵器一起吞下，什麼也不留
            destruct(ob);
            restore_all();
            return 1;
        }
    }
    return 0;
}

// 房間重置（reborn）時由法壇小院呼叫：散殃帶著鬼將退回地縫。打不完、沒人打都不會自己消失。
void retreat()
{
    object env = environment();

    if( !env ) return;
    message("vision", CYN "地縫裡一陣陰風捲過﹐散殃帶著鬼將退回了黑暗裡﹐地面慢慢合攏了。\n" NOR, env);
    foreach( object ob in all_inventory(env) )
        if( ob->query("luocheng_general") ) destruct(ob);
    env->delete_temp("luocheng_boss");
    destruct(this_object());
}

static void heart_beat()
{
    object env = environment();

    // 吞鬼將要趕在系統處理昏倒、死亡（::heart_beat）之前；形體（HP）被打爆也算瀕死（2026-12-29 補上）。
    // 不限任務叫出來的（巫師直接複製的也算），也不限打鬥中（2026-12-29 修正）。
    if( env && living(this_object()) && near_death() ) devour();
    ::heart_beat();
    if( !this_object() || !(env = environment()) ) return;
}

// 不在心跳裡被打昏時也先吞；斷氣都在心跳裡處理，心跳一開頭已先吞過（2026-12-29 修正）。
varargs void unconcious(string reason)
{
    if( environment() && devour() ) return;
    ::unconcious(reason);
}

void die()
{
    object env = environment();

    if( env ) env->delete_temp("luocheng_boss");
    ::die();
}
