/* 太陰四破的加持（天月庵太陰秘法，daemon/skill/moon_magic.c 的 do_bless() 施加）。NEW
 *
 * 設計：docs/martial_arts/天月庵_門派設計.md（使用者定案，2026-12-26）
 * - moon_break1（一破「破妄」）：法術能力值、咒術能力各 + amount。
 * - moon_break2（二破「破怯」）：攻擊能力值、攻勢等級各 + amount。
 * - moon_break3（三破「破昧」）：警覺性、行動力各 + amount。
 * 三個 condition 檔都繼承這一份，靠 condition 名稱分辨。同一破只有一層，重施由 set_condition 取代。
 * 加成記在 condition 裡，重新登入時由 condition_apply() 補回；時間到由 call_out 結束，
 * 心跳的 condition_update() 作為備援（比照 rain_blessing.c）。
 */
#include <ansi.h>
#include <condition.h>

inherit CONDITION;

mapping KEYS = ([
    "moon_break1": ({ "magic_ability", "spell" }),
    "moon_break2": ({ "attack", "intimidate" }),
    "moon_break3": ({ "awarness", "move" }),
]);

void create() { seteuid(getuid()); }

// 結束靠 call_out，保持載入。
int clean_up() { return 1; }

private void apply_keys(object me, string cnd, int n)
{
    if( undefinedp(KEYS[cnd]) ) return;
    foreach( string key in KEYS[cnd] ) me->add_temp("apply/" + key, n);
}

private void finish(object me, string cnd)
{
    me->delete_condition(cnd);
    tell_object(me, HIC "你眉心的清輝漸漸散去。\n" NOR);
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
    apply_keys(me, cnd, data["amount"]);
    left = data["until"] - time();
    call_out("expire", left > 0 ? left : 1, me, cnd, data["serial"]);
}

// delete_condition() 呼叫時不帶 data，從身上的 condition 取。
varargs void condition_unapply(object me, string cnd, mixed data)
{
    if( !mapp(data) ) data = me->query_condition(cnd);
    if( mapp(data) ) apply_keys(me, cnd, -data["amount"]);
}

void condition_update(object me, string cnd, mixed data)
{
    if( !mapp(data) ) me->delete_condition(cnd);
    else if( data["until"] <= time() ) finish(me, cnd);
}
