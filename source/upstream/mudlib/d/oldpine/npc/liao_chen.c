// /d/oldpine/npc/liao_chen.c — 彤雲寺小沙彌了塵：進蘆葦叢採蘆根扭傷了腳，坐在蘆葦叢邊緣的土丘上。
// 長生禪法學法任務（三選二）：接了大觀和尚任務的人來到土丘，他先問是不是師父叫來的，
// 答應（say 是、好…）之後再求人護送；再答應，他就一瘸一拐地跟著走。
// - 跟得慢：玩家走到隔壁一格，過一 tick 他才跟到；玩家走遠了（不在隔壁）他就在原地等人回來帶。
// - 跟進彤雲寺大雄寶殿，交給大觀和尚收尾（/d/oldpine/npc/da_guan.c 的 liao_chen_back()）。
// - 帶他的人下線或走失太久，他自己往寺裡去（離開），等蘆葦叢重置再回到土丘上。
// 設計見 docs/martial_arts/寶蓮寺_門派設計.md「三選二學法任務」（使用者定案，2026-12-27）。

#include <ansi.h>
#include <npc.h>
inherit F_VILLAGER;

#define TICK        2
#define STAGE       "bonze_adv/longevity_magic"
#define TEMPLE      "/d/oldpine/main_hall"
#define LOST_TICKS  300         // 帶他的人不見了這麼久（約十分鐘），他就自己走了

#include "/d/npc/bonze_adv.h"      // 只用 adv_yes()

object asker, leader;
int ask_step, lost;

void go_rest();

void create()
{
    seteuid(getuid());
    set_name("了塵", ({ "novice liao-chen", "novice", "liao-chen", "liao chen" }));
    set("title", "彤雲寺小沙彌");
    set_race("human");
    set_class("monk");
    set_level(3);
    set("gender", "male");
    set("age", 11);
    set("long", @LONG
一個十來歲的小沙彌，僧衣下襬沾滿了泥水，懷裡緊緊抱著一小捆蘆根。他的右腳腳踝腫得老高，一碰就疼得直吸氣，看樣子是走不出這片蘆葦叢了。
LONG
    );
    // 任務 NPC：不可被通靈之術附身（使用者指示，2026-12-21）。
    set("no_slave", 1);
    set("chat_chance", 3);
    set("chat_msg", ({
        (: message_vision, CYN "$N揉著腫起來的腳踝﹐眼眶紅紅的。\n" NOR, this_object() :),
        (: message_vision, CYN "$N豎起耳朵聽著蘆葦叢裡的動靜﹐身子縮成一團。\n" NOR, this_object() :),
    }));
    set_power("C");
    setup();
}

private int here(object who)
{
    return objectp(who) && environment(who) == environment();
}

private void whisper(string msg)
{
    message("sound", name() + "小聲道﹕" + HIG + msg + "\n" NOR, environment());   // 前面不上色、說的話綠色
}

void init()
{
    object me = this_player();

    ::init();
    if( !userp(me) || objectp(leader) || here(asker) ) return;
    if( me->query(STAGE) != 1 ) return;
    asker = me;
    ask_step = 0;
    call_out("greet", 1, me);
}

void greet(object me)
{
    if( !here(me) ) { asker = 0; return; }
    message_vision(CYN "$N抱著一隻腳縮在土丘上﹐見$n走近﹐嚇得直往後挪。\n" NOR, this_object(), me);
    call_out("ask_master", TICK, me);
}

void ask_master(object me)
{
    if( !here(me) ) { asker = 0; return; }
    whisper("是師父叫你來的﹖");
    ask_step = 1;
}

void relay_say(object who, string msg)
{
    if( who != asker || !ask_step || !adv_yes(msg) ) return;
    if( ask_step == 1 ) {
        ask_step = 0;
        message_vision(CYN "$N往$n這邊挪了挪﹐把扭傷的那隻腳伸了出來。\n" NOR, this_object(), who);
        call_out("ask_escort", TICK, who);
        return;
    }
    if( ask_step == 2 ) {
        ask_step = 0;
        asker = 0;
        message_vision(CYN "$N扶著$n的手臂﹐咬著牙站了起來。\n" NOR, this_object(), who);
        leader = who;
        lost = 0;
        who->set_temp("bonze_adv/liao_chen", this_object());
        remove_call_out("follow_tick");
        call_out("follow_tick", TICK);
    }
}

void ask_escort(object me)
{
    if( !here(me) ) { asker = 0; return; }
    command("say 腳疼得厲害﹐走不快﹐我怕被鱷魚追上……施主能護著我回彤雲寺嗎﹖");
    ask_step = 2;
}

/* 兩間房間是不是隔壁：任一邊的出口通到另一邊。 */
private int adjacent(object a, object b)
{
    mapping ex;

    if( !objectp(a) || !objectp(b) ) return 0;
    if( mapp(ex = a->query("exits")) && member_array(base_name(b), values(ex)) >= 0 ) return 1;
    if( mapp(ex = b->query("exits")) && member_array(base_name(a), values(ex)) >= 0 ) return 1;
    return 0;
}

void follow_tick()
{
    object here_room = environment(), there;
    object abbot;

    if( !objectp(leader) || !interactive(leader) || leader->query(STAGE) != 1 ) {
        if( ++lost >= LOST_TICKS || !objectp(leader) || leader->query(STAGE) != 1 ) { go_rest(); return; }
        call_out("follow_tick", TICK);
        return;
    }
    there = environment(leader);
    if( there != here_room ) {
        if( adjacent(here_room, there) ) {
            lost = 0;
            message("vision", CYN + name() + "一瘸一拐地跟了上去。\n" NOR, here_room, this_object());
            move(there);
            message("vision", CYN + name() + "一瘸一拐地走了過來。\n" NOR, there, this_object());
        } else lost++;          // 走遠了：在原地等人回來帶
    }
    if( environment() == environment(leader) && base_name(environment()) == TEMPLE
    &&  objectp(abbot = present("abbot da-guan", environment())) ) {
        abbot->liao_chen_back(leader, this_object());
        return;                 // 交給大觀和尚收尾，不再跟
    }
    if( lost >= LOST_TICKS ) { go_rest(); return; }
    call_out("follow_tick", TICK);
}

/* 回寺裡歇著（任務完成，或帶他的人不見了）：離開這個世界，等蘆葦叢重置再回到土丘上。 */
void go_rest()
{
    remove_call_out("follow_tick");
    if( objectp(leader) ) leader->delete_temp("bonze_adv/liao_chen");
    if( environment() && base_name(environment()) == TEMPLE )
        message_vision(CYN "$N朝兩人合十行了一禮﹐一瘸一拐地往後院去了。\n" NOR, this_object());
    else
        message_vision(CYN "$N四下張望了一會兒﹐一瘸一拐地自己找路走了。\n" NOR, this_object());
    call_out("leave_world", 0);
}

void leave_world()
{
    destruct(this_object());
}
