// /d/chin/npc/war_soul.c — 青邪封鬼戰事：鬼將的魂魄。
// 設計見 docs/AREA_CHIN_WAR.md「魂魄」（使用者定案，2027-01-03）：
//   - 鬼將被玩家打倒，魂魄從屍身上飄起，跟著給他最後一擊的人走。
//   - 魂魄是鬼魂，只有陰陽眼（apply/vision_of_ghost）看得見、打得到；收魂傘收不走（no_capture）。
//   - 跟著人時照鬼將的種類給減益；會累積的減益每項最多疊 10 層。
//   - 魂魄被打散：顯示往後院的封印飄回去，被跟的人身上的減益同時解除；打散的人得到鬼將戰勳的五分之一。
//   - 戰事結束（封印成功或失敗）時，所有魂魄一起飄回封印、減益一起解除；被跟的人下線時也散掉。
//   - 魂魄的精氣神是鬼將的三成，不會特效。
//
// 減益種類（鬼將檔的 chin_war_soul）：
//   delay   每 2 tick 20% 停頓 1 tick（霸牙獅、啼魘婆）
//   exert   每 5 tick 把作戰功力（exert 幾成，force_ratio）隨機改成一成到十成，散掉時還原（肆法、囓枯脊）
//   drain   每 tick 50% 扣氣 10（蔭百邪、那羅辛哈、太蠻馱、蠻馱惡鬼首）
//   drain2  每 2 tick 扣氣 20（侮藥王）
//   armor   每 2 tick 50% 防禦力 -2，最多 10 層（燼骨梟）
//   damage  每 2 tick 50% 傷害力 -2，最多 10 層（兀朵娑黎）
//   awe     每 4 tick 50% 攻勢等級 -5，最多 10 層（僭影）

#include <ansi.h>
#include <npc.h>

#define CHIN_WAR_D  "/daemon/misc/chin_war_d"
#define MAX_STACK   10
#define SOUL_TICK   2

static object target;           // 跟著的人
static string kind, color = "";
static int ticks, stacks, old_ratio = -1, merit;   // old_ratio 0 以上：這個魂魄動過對方的作戰功力成數

#define RATIO_CND "chin_war_ratio"
#define RATIO_D "/daemon/condition/chin_war_ratio"
static string general_name;

varargs string name(int raw)
{
    string str = ::name(raw);
    return raw ? str : color + str + NOR;
}

varargs string short(int raw)
{
    string str = ::short(raw);
    return raw ? str : color + str + NOR;
}

void create()
{
    seteuid(getuid());
    set_name("魂魄", ({ "ghost soul", "soul" }));
    set("unit", "縷");
    set("long", "一團黃濛濛的影子﹐看不清臉孔﹐只隱約辨得出生前的身形﹐緊緊貼在某人的背後。\n");
}

object query_target() { return target; }

void setup_soul(object general, object killer)
{
    int gin, kee, sen;

    general_name = general->name(1);
    color = general->query("chin_war_color") || "";
    kind = general->query("chin_war_soul");
    merit = general->query("chin_war_merit") / 5;
    target = killer;
    set_name(general_name + "的魂魄", ({ "ghost soul", "soul" }));
    set("long", "一團黃濛濛的影子﹐隱約辨得出" + general_name + "生前的身形﹐緊緊貼在"
        + killer->name(1) + "的背後﹐怎麼甩也甩不掉。\n");
    set_race("human");
    set_level(general->query_level());
    set("life_form", "ghost");
    set("chin_war_ghost", 1);
    set("chin_war_soul_of", general_name);
    set("no_capture", 1);
    set("no_slave", 1);
    set("attitude", "peaceful");
    set_power("B");
    setup();
    gin = general->query_stat_maximum("gin") * 3 / 10;
    kee = general->query_stat_maximum("kee") * 3 / 10;
    sen = general->query_stat_maximum("sen") * 3 / 10;
    foreach( string st, int v in ([ "gin": gin, "kee": kee, "sen": sen ]) ) {
        if( v < 1 ) v = 1;
        set_stat_maximum(st, v);
        set_stat_effective(st, v);
        set_stat_current(st, v);
    }
    if( !move(environment(killer)) ) { destruct(this_object()); return; }
    message("vision", CYN "一團黃濛濛的影子從" + general_name + "的屍身上飄起﹐悄悄貼到了" + killer->name(1) + "的背後。\n" NOR,
        environment(killer), ({ killer }));
    tell_object(killer, CYN "你背後忽然一陣發涼﹐回頭卻什麼也沒看見。\n" NOR);
    CHIN_WAR_D->add_soul(this_object());
    call_out("soul_tick", SOUL_TICK);
}

// ------------------------------------------------------------------
// 減益
// ------------------------------------------------------------------

private void feel(string msg)
{
    if( objectp(target) ) tell_object(target, CYN + msg + "\n" NOR);
}

private void stack_apply(string key, int amount, string msg)
{
    if( stacks >= MAX_STACK ) return;
    stacks++;
    target->add_temp(key, amount);
    feel(msg);
}

private void do_debuff()
{
    switch( kind ) {
    case "delay":
        if( ticks % 2 == 0 && random(100) < 20 && !target->is_busy() ) {
            target->start_busy(1);
            feel("背後那股寒意猛地一緊﹐你的手腳一時竟不聽使喚。");
        }
        break;
    case "exert":
        if( ticks % 5 == 0 ) {
            // 原本的成數記在 chin_war_ratio 狀態裡（存檔帶著走）：兩個魂魄同時跟著也只記第一次的，
            // 下線後重新上線、或魂魄不見了，狀態自己把成數還原（/daemon/condition/chin_war_ratio.c）。
            if( old_ratio < 0 ) {
                old_ratio = 1;
                target->add_temp("chin_war/ratio_souls", 1);
                if( !target->query_condition(RATIO_CND) )   // 記成數加一，0（沒設過）也記得住
                    target->set_condition(RATIO_CND, target->query("force_ratio") + 1);
            }
            target->set("force_ratio", (1 + random(10)) * 10);
            feel("背後有股陰勁往你經脈裡一攪﹐你運勁的輕重一下子亂了。");
        }
        break;
    case "drain":
        if( random(100) < 50 ) {
            target->consume_stat("kee", 10, this_object());
            if( random(4) == 0 ) feel("你胸口一悶﹐好像有什麼東西從背後吸走了你一口氣。");
        }
        break;
    case "drain2":
        if( ticks % 2 == 0 ) {
            target->consume_stat("kee", 20, this_object());
            if( random(3) == 0 ) feel("你胸口一悶﹐好像有什麼東西從背後吸走了你一口氣。");
        }
        break;
    case "armor":
        if( ticks % 2 == 0 && random(100) < 50 )
            stack_apply("apply/armor", -2, "你覺得身上的護具越來越沉﹐卻越來越擋不住東西了。");
        break;
    case "damage":
        if( ticks % 2 == 0 && random(100) < 50 )
            stack_apply("apply/damage", -2, "你手上一陣發麻﹐兵刃使起來怎麼也不順手。");
        break;
    case "awe":
        if( ticks % 4 == 0 && random(100) < 50 )
            stack_apply("apply/intimidate", -5, "你心裡一陣發毛﹐出手時總覺得有人在背後盯著。");
        break;
    }
}

// 解除被跟的人身上的減益。
void clear_debuff()
{
    if( !objectp(target) ) return;
    if( stacks > 0 ) {
        switch( kind ) {
        case "armor":  target->add_temp("apply/armor", 2 * stacks); break;
        case "damage": target->add_temp("apply/damage", 2 * stacks); break;
        case "awe":    target->add_temp("apply/intimidate", 5 * stacks); break;
        }
        stacks = 0;
    }
    if( old_ratio >= 0 ) {
        old_ratio = -1;
        if( target->add_temp("chin_war/ratio_souls", -1) <= 0 )
            RATIO_D->restore_ratio(target);
    }
}

void soul_tick()
{
    object env;

    call_out("soul_tick", SOUL_TICK);
    // 被跟的人下線（或斷線）：減益還原，魂魄散掉。
    if( !objectp(target) || !interactive(target) || !objectp(env = environment(target)) ) {
        clear_debuff();
        destruct(this_object());
        return;
    }
    if( environment() != env && !is_fighting() ) move(env);
    if( environment() != env ) return;
    ticks++;
    if( living(target) && target->query("life_form") != "ghost" ) do_debuff();
}

// 飄回封印：戰事結束或被打散時。silent 為 1 時不說話（戰事程式收兵時統一說明）。
varargs void return_to_seal(int silent)
{
    object env = environment();

    if( !silent && objectp(env) )
        tell_room(env, CYN + general_name + "的魂魄被打得一陣晃動﹐化作一縷黃煙﹐往青邪宮後院的封印飄了回去。\n" NOR);
    if( objectp(target) && (stacks > 0 || old_ratio >= 0 || !silent) )
        tell_object(target, CYN "背後那股寒意一下子散了﹐你全身一鬆﹐手腳又聽使喚了。\n" NOR);
    clear_debuff();
    destruct(this_object());
}

// 被打散：打散的玩家得到鬼將戰勳的五分之一。不留屍體。
void die()
{
    object killer = this_object()->last_damage_giver();

    if( objectp(killer) && userp(killer) && merit > 0 ) {
        killer->gain_score("chin_war", merit);
        tell_object(killer, HIY "你得到了" + chinese_number(merit) + "點青邪戰勳。\n" NOR);
    }
    return_to_seal(0);
}

// 魂魄不跟人比試。
int accept_fight(object who) { return 0; }

void remove()
{
    clear_debuff();
}
