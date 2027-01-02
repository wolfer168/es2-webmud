// /d/chin/npc/obj/lightning_bomb.c — 霹靂雷火彈（Lightning bomb）。
// 敘述照舊站 es2tips〈霹靂雷火彈(Lightning bomb)〉。青邪宮潘焦販售一顆，50 兩金子；
// 追風劍任務要拿一顆給雪嶺村的肖麗穎（使用者定案，2027-01-01；docs/AREA_XUESHAN.md）。
// 戰鬥中 explode 引爆：正在跟自己打的對手（同一個房間、不含玩家）各受火焰傷害 200、
// 風擊傷害 100，依各自的火焰、風擊傷害防禦力減免；一次性，用完就沒了（使用者指示，2027-01-01）。

#include <ansi.h>

inherit ITEM;

#define FIRE_DAMAGE 200
#define WIND_DAMAGE 100

void create()
{
    set_name("霹靂雷火彈", ({ "lightning bomb", "lightning", "bomb" }));
    set_weight(300);
    if( !clonep() ) {
        set("unit", "顆");
        set("value", 500000);
        set("long", "一顆小小的珠子，隱隱傳來硝石的味道。似乎可以拿來引爆 (explode)。\n");
        set("lightning_bomb", 1);
    }
    setup();
}

void init()
{
    add_action("do_explode", "explode");
}

private int element_damage(object me, object victim, string element, int amount)
{
    int resist = victim->query_temp("apply/armor_vs_" + element);

    if( resist < 0 ) resist = 0;
    amount = amount * 100 / (100 + resist);
    if( amount < 1 ) return 0;
    return victim->receive_damage(amount, me, me);
}

int do_explode(string arg)
{
    object me = this_player(), env = environment(me), ob;

    if( environment() != me ) return 0;
    if( arg && !id(arg) && !objectp(present(arg, env)) ) return 0;
    if( !me->is_fighting() ) return notify_fail("沒事引爆霹靂雷火彈做什麼？\n");
    if( !sizeof(filter(me->query_enemy(), (: objectp($1) && !userp($1) && environment($1) == $2 :), env)) )
        return notify_fail("附近沒有能炸的對手。\n");
    if( env->query("no_fight") ) return notify_fail("這裡不能動手。\n");

    message_vision(HIR "$N忽然引爆霹靂雷火彈﹐轟的一聲火光四射﹐滾滾黑煙瞬間吞沒了四周！\n" NOR, me);
    // 只炸正在跟自己打的對手，而且不炸玩家（使用者指示，2027-01-01）。
    foreach( ob in copy(me->query_enemy()) ) {
        if( !objectp(ob) || environment(ob) != env || userp(ob) ) continue;
        message_vision(HIR "烈焰和碎片迎面撲向$n﹐把$n炸得焦頭爛額！\n" NOR, me, ob);
        element_damage(me, ob, "fire", FIRE_DAMAGE);
        element_damage(me, ob, "wind", WIND_DAMAGE);
    }
    tell_object(me, "你趁著濃濃的黑煙﹐趕忙想找個地方躲起來 ...\n");
    destruct(this_object());
    return 1;
}
