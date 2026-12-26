/* 佛化（寶蓮寺善想禪法，daemon/skill/kindness_magic.c 的 try_fohua() 施加）。NEW
 *
 * 設計：docs/martial_arts/寶蓮寺_門派設計.md（使用者定案，2026-12-26）
 * - 對誰都看不見：沿用遊戲現有的躲藏狀態（pending/hidden），給一個遠高於任何警覺的值，不改系統。
 * - 維持「善想禪要等級」個 tick（1 tick = 2 秒），data["until"] 是結束時間。
 * - 期間善想禪法的禪定消耗減半（kindness_magic.c 的 fohua_cost()）。
 * - 出手攻擊、偷襲等會清掉躲藏（kill.c、backstab.c 原有的規則），躲藏沒了佛化也就結束。
 * 時間到由 call_out 結束，心跳的 condition_update() 作為備援（比照 wuto_effect.c）。
 */
#include <ansi.h>
#include <condition.h>

inherit CONDITION;

#define HIDDEN  100000

void create() { seteuid(getuid()); }

// 結束靠 call_out，保持載入。
int clean_up() { return 1; }

private void finish(object me, string cnd)
{
    me->delete_condition(cnd);
    tell_object(me, HIY "你身周的佛光漸漸斂去。\n" NOR);
}

void expire(object me, string cnd, int serial)
{
    mapping data;

    if( !objectp(me) ) return;
    data = me->query_condition(cnd);
    if( !mapp(data) || data["serial"] != serial ) return;
    finish(me, cnd);
}

void condition_apply(object me, string cnd, mixed data)
{
    int left;

    if( !mapp(data) ) return;
    me->set_temp("pending/hidden", HIDDEN);
    left = data["until"] - time();
    call_out("expire", left > 0 ? left : 1, me, cnd, data["serial"]);
}

// delete_condition() 呼叫時不帶 data。只清自己給的躲藏，不動別的躲藏狀態。
varargs void condition_unapply(object me, string cnd, mixed data)
{
    if( me->query_temp("pending/hidden") >= HIDDEN )
        me->delete_temp("pending/hidden");
}

void condition_update(object me, string cnd, mixed data)
{
    if( !mapp(data) ) { me->delete_condition(cnd); return; }
    // 出手而現形（躲藏被清掉）或時間到：佛化結束。
    if( data["until"] <= time() || me->query_temp("pending/hidden") < HIDDEN )
        finish(me, cnd);
}
