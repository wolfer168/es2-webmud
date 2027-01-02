/* 青邪封鬼戰事：魂魄攪亂作戰功力成數時，記下原本的成數。NEW
 * 設計：docs/AREA_CHIN_WAR.md（使用者指示：魂魄散去、戰事結束時減益一起解除，2027-01-03）。
 * 肆法、囓枯脊的魂魄每 5 tick 把跟著的人的作戰功力（force_ratio）隨機改成一到十成（/d/chin/npc/war_soul.c）；
 * 這個狀態的資料是原本的成數加一（1 表示沒設過），跟著存檔。
 * 跟著的魂魄都散掉時由魂魄呼叫 restore_ratio()；魂魄還跟著時下線，
 * 重新上線（temp 記號 chin_war/ratio_souls 已經不在）就在這裡還原。 */
#include <condition.h>

inherit CONDITION;

#define CND "chin_war_ratio"

void create() { seteuid(getuid()); }

void restore_ratio(object me)
{
    int old;

    if( !objectp(me) ) return;
    me->delete_temp("chin_war/ratio_souls");
    if( !(old = me->query_condition(CND)) ) return;
    if( old > 1 ) me->set("force_ratio", old - 1);
    else me->delete("force_ratio");
    me->delete_condition(CND);
}

private int souls_gone(object me) { return me->query_temp("chin_war/ratio_souls") <= 0; }

void condition_apply(object me, string cnd, mixed data)
{
    // 重新上線時補回狀態：魂魄早就不在了，下一個心跳前還原。
    if( souls_gone(me) ) call_out("restore_ratio", 0, me);
}

varargs void condition_unapply(object me, string cnd, mixed data) { }

void condition_update(object me, string cnd, mixed data)
{
    if( souls_gone(me) ) restore_ratio(me);
}
