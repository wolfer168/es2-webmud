// /d/clan/train_room.h — 練功房的回復效果（使用者指示，2026-12-07）。
// 每 10 個心跳（20 秒）出一行敘述，房裡所有的人（玩家、NPC，戰鬥中也算）：
//   精、氣、神各回復上限的 5%，不到 30 點就回 30（受損的上限與目前值都補，最多補到上限），疲勞減 5。
// 假人（training_dummy）不算。房裡沒有活人時就停下，有人進來再開始。

#include <ansi.h>

#define TRAIN_TICK      20      // 秒；遊戲一個心跳 2 秒，10 個心跳
#define TRAIN_FATIGUE   5
#define TRAIN_MIN       30      // 5% 不到 30 點就直接回 30（使用者指示，2026-12-07）

void train_tick();

private int someone_here()
{
    foreach(object ob in all_inventory(this_object()))
        if( living(ob) && !ob->query("training_dummy") ) return 1;
    return 0;
}

// 由 clan_room.h 的 init() 呼叫：有人進來就開始計時。
void room_actions()
{
    if( clonep() && find_call_out("train_tick") < 0 )
        call_out("train_tick", TRAIN_TICK);
}

void train_tick()
{
    int n, fatigue;

    if( !someone_here() ) return;
    foreach(object ob in all_inventory(this_object())) {
        if( !living(ob) || ob->query("training_dummy") ) continue;
        foreach(string st in ({ "gin", "kee", "sen" })) {
            if( ob->query_stat_maximum(st) < 1 ) continue;
            n = ob->query_stat_maximum(st) * 5 / 100;
            if( n < TRAIN_MIN ) n = TRAIN_MIN;
            ob->heal_stat(st, n);
            ob->supplement_stat(st, n);
        }
        fatigue = ob->query_stat("fatigue") - TRAIN_FATIGUE;
        if( ob->query_stat_maximum("fatigue") > 0 )
            ob->set_stat_current("fatigue", fatigue < 0 ? 0 : fatigue);
        if( userp(ob) )
            tell_object(ob, HIG "銅爐中的線香輕輕一爆﹐一縷清香沁入肺腑﹐你只覺渾身舒泰﹐精神為之一振。\n" NOR);
    }
    call_out("train_tick", TRAIN_TICK);
}
