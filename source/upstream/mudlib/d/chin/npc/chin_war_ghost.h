// /d/chin/npc/chin_war_ghost.h — 青邪封鬼戰事的鬼物共用（十二鬼將、鬼兵、鬼王顝蛪）。
// 設計見 docs/AREA_CHIN_WAR.md（使用者定案，2027-01-02、2027-01-03）。
//
// 用法：鬼物檔 #include 這個檔，在 create() 裡：
//     war_ghost_setup(顏色, 戰勳, 魂魄種類, 招式組);   // 魂魄種類 0 表示死後不留魂魄（鬼兵、鬼王）
//     ……set_name、set_level、set_power……
//     setup();
//     war_ghost_after_setup();
// 由戰事程式（/daemon/misc/chin_war_d）在固定房間生出來，之後自己走動：
//   - 看得見的玩家一律下殺手；青邪宮衛士（帶 vendetta_mark "chin"）只跟他比試、打到落敗為止；
//     其他 NPC（一般平民、任務人物）不打（使用者指示，2027-01-03）。
//   - 全場都會走，安全區也會走進去（在裡面不打，走出來再打）；後花園不進去；
//     往太乙觀最遠走到太乙金身那一格（/d/taiyi/courtyard），到了自然往回走，不傳送。
//   - 主動施放的招式每回合 70%（chat_chance_combat 69，系統算法是 chat_chance + 1）。
//   - 只有親手打倒鬼物的玩家拿得到青邪戰勳（score/chin_war）；鬼將的魂魄跟著打倒他的人，見 war_soul.c。
//   - 收魂傘收不走（no_capture），通靈之術也附不上（no_slave）。

#include <ansi.h>
// 舊站 NPC 改當鬼物時（例如地府鬼卒）先 inherit legacy_npc 再 #define CHIN_WAR_INHERITED，這裡就不再 inherit NPC。
#ifndef CHIN_WAR_INHERITED
#include <npc.h>
#endif
#include <command.h>

#define CHIN_WAR_D      "/daemon/misc/chin_war_d"
#define WAR_SOUL        "/d/chin/npc/war_soul"
#define WAR_TICK        2       // 一 tick 兩秒
#define ROAM_CHANCE     25      // 每 tick 走一步的機率（%）
#define GHOST_ART       "ghost general arts"

// 往太乙觀的路上走得到的房間（後山叉路口到太乙金身）。
#define TAIYI_PATH ({ "/d/taiyi/fork", "/d/taiyi/trail3", "/d/taiyi/trail2", "/d/taiyi/trail1", \
    "/d/taiyi/corridor3", "/d/taiyi/corridor2", "/d/taiyi/corridor1", "/d/taiyi/pavilion", \
    "/d/taiyi/courtyard" })

static string ghost_color = "";

// 名字與房間裡的簡短敘述用鬼將自己的顏色（raw 版本給程式比對用）。
varargs string name(int raw)
{
    string str = ::name(raw);
    return raw || ghost_color == "" ? str : ghost_color + str + NOR;
}

varargs string short(int raw)
{
    string str = ::short(raw);
    return raw || ghost_color == "" ? str : ghost_color + str + NOR;
}

// 招式組 art：鬼將武學（daemon/skill/ghost_general_arts.c）裡的哪一組招式；0 表示用系統的招式（鬼兵）。
varargs void war_ghost_setup(string color, int merit, string soul, string art)
{
    ghost_color = color || "";
    set("chin_war_ghost", 1);
    set("chin_war_color", ghost_color);
    set("chin_war_merit", merit);
    if( stringp(soul) ) set("chin_war_soul", soul);
    if( stringp(art) ) set("ghost_art", art);
    set("no_capture", 1);
    set("no_slave", 1);
    set("attitude", "peaceful");        // 出手由下面的 init() 自己判斷，不用系統的主動攻擊
    set("chat_chance_combat", 69);
}

// 把鬼將武學裝在手上兵器（或空手）的技能上。setup() 之後、拿上兵器之後呼叫。
void war_map_art()
{
    mapping w = query_temp("weapon");
    int lv = query_level() * 3;

    if( !stringp(query("ghost_art")) ) return;
    if( lv > 200 ) lv = 200;
    set_skill(GHOST_ART, lv);
    if( mapp(w) && sizeof(w) )
        foreach( string sk in keys(w) ) map_skill(sk, GHOST_ART);
    else
        map_skill("unarmed", GHOST_ART);
}

void war_ghost_after_setup()
{
    if( clonep() ) call_out("war_tick", WAR_TICK);
}

// ------------------------------------------------------------------
// 找對手
// ------------------------------------------------------------------

int war_target(object ob)
{
    if( !objectp(ob) || ob == this_object() || !living(ob) ) return 0;
    if( ob->query("chin_war_ghost") || ob->query("life_form") == "ghost" ) return 0;
    if( userp(ob) ) return interactive(ob) && ob->visible(this_object());
    return ob->query("vendetta_mark") == "chin";
}

void war_engage(object ob)
{
    object env = environment();

    if( !objectp(ob) || !objectp(env) || environment(ob) != env || !living(this_object()) ) return;
    if( env->query("no_fight") || is_fighting(ob) || !war_target(ob) ) return;
    if( userp(ob) ) {
        // 鬼將檔可以寫 war_ambush()：有自己的出手方式（例如僭影潛行背刺）就做，傳回 1。
        if( this_object()->war_ambush(ob) ) return;
        message_vision(ghost_color + "$N" + ghost_color + "眼中鬼火一跳﹐挾著一股陰風朝$n撲了過來！\n" NOR, this_object(), ob);
        kill_ob(ob);
        ob->fight_ob(this_object());
    } else {
        // 青邪宮衛士：只比試，打到一方落敗為止（NPC 之間不打死）。
        fight_ob(ob);
        ob->fight_ob(this_object());
    }
}

void init()
{
    object ob = this_player();

    ::init();
    if( !clonep() || !war_target(ob) ) return;
    call_out("war_engage", 1, ob);
}

// ------------------------------------------------------------------
// 每 tick：被動能力、找對手、走動
// ------------------------------------------------------------------

int roam_ok(string dest)
{
    if( !stringp(dest) ) return 0;
    if( dest[0] != '/' ) dest = "/" + dest;
    if( strsrch(dest, "/d/chin/garden/") == 0 ) return 0;
    if( strsrch(dest, "/d/chin/") == 0 ) return 1;
    return member_array(dest, TAIYI_PATH) != -1;
}

void war_roam()
{
    object env = environment();
    mapping exits;
    string *dirs = ({});

    if( !objectp(env) || !mapp(exits = env->query("exits")) ) return;
    foreach( string dir, mixed dest in exits )
        if( roam_ok(dest) ) dirs += ({ dir });
    if( sizeof(dirs) ) GO_CMD->main(this_object(), dirs[random(sizeof(dirs))]);
}

void war_tick()
{
    object env = environment();

    call_out("war_tick", WAR_TICK);
    if( !living(this_object()) || !objectp(env) ) return;
    this_object()->war_passive();    // 鬼將檔可以寫：每 tick 的被動能力（例如蔭百邪的屍氣）
    if( !this_object() || !living(this_object()) ) return;
    if( is_fighting() || is_busy() ) return;
    if( !env->query("no_fight") )
        foreach( object ob in all_inventory(env) )
            if( war_target(ob) ) {
                war_engage(ob);
                if( is_fighting() ) return;
            }
    if( random(100) < ROAM_CHANCE && query("war_can_roam") != -1 ) war_roam();
}

// ------------------------------------------------------------------
// 倒下
// ------------------------------------------------------------------

// 只有被玩家殺死才會呼叫（adm/daemons/chard.c 的 make_corpse()）。
void killed_by(object killer, object corpse)
{
    int merit;

    if( !objectp(killer) || !userp(killer) ) return;
    // 戰勳：鬼將檔可以寫 war_merit()（太蠻馱照倒下的順序算）。
    merit = function_exists("war_merit", this_object()) ? this_object()->war_merit() : query("chin_war_merit");
    set("chin_war_merit", merit);       // 魂魄照這個數字算五分之一
    if( merit > 0 ) {
        killer->gain_score("chin_war", merit);
        tell_object(killer, HIY "你得到了" + chinese_number(merit) + "點青邪戰勳。\n" NOR);
    }
    if( stringp(query("chin_war_soul")) && CHIN_WAR_D->query_running() )
        catch(new(WAR_SOUL)->setup_soul(this_object(), killer));
}

void die()
{
    // 先通報戰事程式（點名、下一步），再照常倒下；同一隻只通報一次。
    if( !query_temp("chin_war_down") ) {
        set_temp("chin_war_down", 1);
        catch(CHIN_WAR_D->ghost_down(this_object()));
    }
    ::die();
}

// ------------------------------------------------------------------
// 鬼將共用
// ------------------------------------------------------------------

// 鬼將：強度沒特別說的一律 60 S（使用者定案，2027-01-03）。setup() 之前呼叫。
varargs void general_setup(int level, string cls)
{
    set_race("human");
    set_class(cls || "fighter");
    set_level(level || 60);
    set("gender", "male");
    set("age", 30 + random(30));
    set("chin_war_general", 1);
    set_power("S");
}

// 全好：精氣神補滿，清掉耗盡記號。
void general_restore()
{
    foreach( string st in ({ "gin", "kee", "sen", "HP" }) ) {
        if( query_stat_maximum(st) <= 0 ) continue;
        set_stat_effective(st, query_stat_maximum(st));
        set_stat_current(st, query_stat_maximum(st));
    }
    clear_statistic_flags();
}

// 對同一格的玩家（活著、不是鬼魂）做一件事。
object *room_users()
{
    object env = environment();

    if( !objectp(env) ) return ({});
    return filter_array(all_inventory(env),
        (: userp($1) && living($1) && $1->query("life_form") != "ghost" :));
}

// 用鬼將武學另外打一下（特效用，例如反擊、背刺）。pct 是傷害百分比。
varargs int war_extra_hit(object victim, object weapon, int pct, int flags)
{
    object art = SKILL_D(GHOST_ART);

    if( !objectp(art) || !objectp(victim) ) return 0;
    return art->special_hit(this_object(), victim, weapon, art->pick_move(this_object()), pct || 100, 0, flags);
}

// 戰鬥中每回合 70%：鬼將檔寫 war_special()（吼、施法、背刺…）。
void war_special_call() { this_object()->war_special(); }

void war_set_combat_chat()
{
    set("chat_msg_combat", ({ (: war_special_call :) }));
}
