// /d/oldpine/reeds_mark.h — 蘆葦叢迷宮：長生禪法學法任務的「眉心一記」指路（使用者定案，2026-12-27）。
// 接了大觀和尚任務的人（bonze_adv/longevity_magic == 1）每走對一步眉心一熱，走錯回到原處眉心一涼。
// 迷宮順序：reeds(1) → reeds2(2) → reeds3(3) → reeds4(4) → reeds5(5) → reeds_exit(6)。
// 房間檔 #define REEDS_STEP <順序> 後 #include 這個檔；init() 裡呼叫 reeds_mark(this_player())。

#include <ansi.h>

#define REEDS_MARK_KEY  "bonze_adv/reeds_step"

void reeds_mark(object me)
{
    mixed *last;

    if( !userp(me) || me->query("bonze_adv/longevity_magic") != 1 ) return;
    last = me->query_temp(REEDS_MARK_KEY);
    // 從迷宮外面走進來（或上次走進來是很久以前的事）：那一記醒了過來
    if( !arrayp(last) || time() - last[1] > 60 ) {
        if( REEDS_STEP == 1 )
            tell_object(me, HIY "你的眉心隱隱發脹﹐大觀和尚點的那一記像是醒了過來。\n" NOR);
    } else if( REEDS_STEP == last[0] + 1 )
        tell_object(me, HIY "你的眉心微微一熱。\n" NOR);
    else if( REEDS_STEP == 1 )
        tell_object(me, HIC "你的眉心一涼﹐像是被冷風吹了一口。\n" NOR);
    me->set_temp(REEDS_MARK_KEY, ({ REEDS_STEP, time() }));
}
