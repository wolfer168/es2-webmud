// /d/pingyang/war_npc.h — 「平陽密函」事件的 NPC 掛鉤（docs/AREA_PINGYANG.md）。
//
// 會參戰的 NPC（平陽寨、武威軍營）在檔頭 include 這個檔：
//   1. create() 裡 setup() 之前呼叫 PINGYANG_WAR_BOOST：事件要生出提升過的分身時，
//      由事件程式改等級、強度與戰法；平常什麼都不做。
//   2. 昏倒時通知事件程式（有名號的人第一次倒下要廣播）；NPC 之間用 fight，比試落敗時改成真的昏倒：
//      只打暈不打死，倒在原地，時間到醒來再戰，不限次數。
#include "/d/pingyang/pingyang.h"

#define PINGYANG_WAR_BOOST  PINGYANG_WAR_D->boost_me(this_object())

varargs void unconcious(string reason)
{
    PINGYANG_WAR_D->on_faint(this_object());
    ::unconcious(reason);
}

void lose_fight(object opponent)
{
    if( PINGYANG_WAR_D->on_lose(this_object()) ) {
        this_object()->unconcious();
        return;
    }
    ::lose_fight(opponent);
}

void die()
{
    PINGYANG_WAR_D->on_death(this_object());
    ::die();
}
