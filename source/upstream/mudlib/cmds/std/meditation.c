// meditation：和尚專屬的打坐調息（使用者定案，2026-12-25）。
//
// 和 zazen（參習善想禪要，見 /daemon/skill/absorption.c）是不同指令：
// zazen 耗神練功，meditation 只用來恢復神。
//
// 1. 只有和尚（monk）能用；戰鬥中、忙碌中不能開始；神飽滿時不必打坐。
// 2. 打坐期間每個心跳（tick）只恢復神（使用者定案，2026-12-25：不回精、氣）：
//    神的現在值 +靈性，受損的神上限 +靈性/2，不超過最大值。
//    疊在自然恢復之上（精、氣照常自然恢復）。和自然恢復一樣：沒有飲水或
//    負重過重就不恢復，沒有食物就不回上限（無腸族沒有食物這一項，不受限）。
// 3. 每個 tick 在自己畫面顯示一句心聲（只有自己看到，不影響恢復量）：
//    第 1～9 句隨機出現，九句都出過才重新洗牌，換輪時不和上一句相同；
//    抽到第 9 句時，下一個 tick 固定接第 10 句，第 10 句不單獨出現。
// 4. 結束：神的現在值與上限都回滿自動出定；halt 自己停下；
//    被攻擊（進入戰鬥）時倉促出定；離開原地也會出定。
//    口渴、負重過重，或肚子餓而神已回到受損的上限（再坐也回不了）時，收功起身。
//    開始與結束的敘述同房的人看得到，各一句（使用者挑定）。
// 設計討論見專案執行緒「設計和尚 meditation 打坐指令」（2026-12-25）。

#include <ansi.h>
#include <action.h>

inherit F_CLEAN_UP;

#define TEMP    "meditation"

private string *STATS = ({ "sen" });

// 每 tick 的心聲（使用者挑定，逐字照用）。第 9 句之後必接第 10 句。
private string *THOUGHTS = ({
    "雜念來了由它來﹐去了由它去﹐心只管靜著。",
    "心念收攝於鼻端﹐雜念如塵埃落定﹐靈台一片清明。",
    "物我兩忘﹐耳邊聲響漸漸遠去﹐只剩下綿長呼吸。",
    "身如枯木﹐心若止水﹐空寂……",
    "下一頓齋飯多半又是青菜豆腐﹐要是能多一碗白飯就好了。",
    "為什麼客棧的饅頭都比師兄蒸的好吃呢﹐不知還在不在賣……",
    "鼻子好癢……腳好痠……",
    "嘖這蚊子﹐出家人慈悲為懷…嘖…",
    "一呼一吸﹐再細一些…",
    "一呼一吸﹐再慢一些…",
});

// 開始與結束的敘述（使用者挑定，2026-12-25）。
#define MSG_START       "$N盤腿而坐﹐低誦一聲佛號﹐周身氣息慢慢收斂。\n"
#define MSG_FULL        "$N收功起身﹐眼中神光湛然﹐臉上的倦色一掃而空。\n"
#define MSG_HALT        "$N緩緩收攝氣息﹐睜開眼睛站了起來。\n"
#define MSG_ATTACKED    "$N正自冥思﹐忽遭襲擊只得倉促迎敵。\n"

// 恢復不下去時出定（2026-12-28 修正：飲水歸零會一直卡在打坐裡）。
#define MSG_THIRSTY     "$N喉頭乾得發緊﹐再也坐不住﹐只得收功起身。\n"
#define MSG_HUNGRY      "$N腹中飢火中燒﹐心神難以安定﹐只得收功起身。\n"
#define MSG_HEAVY       "$N身上負擔太重﹐氣息難以調勻﹐只得收功起身。\n"

private void create() { seteuid(getuid()); }

// 神的現在值與上限是否都已回滿。
int is_fully_rested(object me)
{
    string st;
    int max;

    foreach(st in STATS) {
        max = me->query_stat_maximum(st);
        if( max < 1 ) continue;
        if( me->query_stat_effective(st) < max ) return 0;
        if( me->query_stat(st) < me->query_stat_effective(st) ) return 0;
    }
    return 1;
}

// 精看機敏、氣看根骨、神看靈性（和自然恢復同一組屬性）。
private string attr_for(string st)
{
    switch(st) {
    case "gin": return "dex";
    case "kee": return "con";
    }
    return "spi";
}

// 這時候還能不能靠打坐恢復；不能就回傳出定的敘述，能就回傳 0。
// 規則和自然恢復一樣：沒水或負重過重什麼都不回；沒食物不回上限，
// 所以現在值已經回到上限、上限又還沒滿時，再坐也沒用。
string blocked_msg(object me)
{
    string st;

    if( me->query_stat("water") < 1 ) return MSG_THIRSTY;
    if( me->over_encumbranced() ) return MSG_HEAVY;
    if( me->query_race() == "woochan" || me->query_stat("food") > 0 ) return 0;
    foreach(st in STATS) {
        if( me->query_stat_maximum(st) < 1 ) continue;
        if( me->query_stat(st) < me->query_stat_effective(st) ) return 0;
    }
    return MSG_HUNGRY;
}

// 一個 tick 的恢復量；回傳是否有恢復到任何一點。
int meditation_recover(object me)
{
    string st;
    int a, got;

    if( me->query_stat("water") < 1 || me->over_encumbranced() ) return 0;

    foreach(st in STATS) {
        if( me->query_stat_maximum(st) < 1 ) continue;
        a = me->query_attr(attr_for(st));
        if( a < 1 ) a = 1;
        if( me->query_race() == "woochan" || me->query_stat("food") > 0 )
            got += me->heal_stat(st, a / 2 > 0 ? a / 2 : 1);
        got += me->supplement_stat(st, a);
    }
    return got;
}

// 抽下一句心聲的編號（0～9）。
int next_thought(object me)
{
    int *deck, last, i, j, t;

    if( me->query_temp(TEMP "/after9") ) {
        me->delete_temp(TEMP "/after9");
        me->set_temp(TEMP "/last", 9);
        return 9;
    }

    deck = me->query_temp(TEMP "/deck");
    if( !arrayp(deck) || !sizeof(deck) ) {
        deck = ({ 0, 1, 2, 3, 4, 5, 6, 7, 8 });
        for(i = sizeof(deck) - 1; i > 0; i--) {
            j = random(i + 1);
            t = deck[i]; deck[i] = deck[j]; deck[j] = t;
        }
        // 換輪時不和上一句相同（第 10 句之後視同第 9 句）。
        last = me->query_temp(TEMP "/last");
        if( last == 9 ) last = 8;
        if( deck[0] == last ) {
            t = deck[0]; deck[0] = deck[1]; deck[1] = t;
        }
    }

    t = deck[0];
    me->set_temp(TEMP "/deck", deck[1..]);
    me->set_temp(TEMP "/last", t);
    if( t == 8 ) me->set_temp(TEMP "/after9", 1);
    return t;
}

private void end_meditation(object me, string msg)
{
    me->delete_temp(TEMP);
    if( msg ) message_vision(msg, me);
}

int do_meditation(object me)
{
    string msg;

    if( !me ) return 0;

    if( me->is_fighting() ) {
        end_meditation(me, MSG_ATTACKED);
        return 0;
    }
    if( environment(me) != me->query_temp(TEMP "/room") ) {
        end_meditation(me, 0);
        return 0;
    }

    if( msg = blocked_msg(me) ) {
        end_meditation(me, msg);
        return 0;
    }

    meditation_recover(me);
    tell_object(me, GRN + THOUGHTS[next_thought(me)] + "\n" NOR);

    // 第 9 句後面還要接第 10 句，所以回滿也等第 10 句說完才出定。
    if( !me->query_temp(TEMP "/after9") && is_fully_rested(me) ) {
        end_meditation(me, MSG_FULL);
        return 0;
    }
    return 1;
}

// start_busy 的中斷函式：綁定的 me 之後，依序傳入被中斷的人物、中斷者與原因。
int halt_meditation(object me, object ob, object who, string how)
{
    if( how == INTR_HALT ) end_meditation(me, MSG_HALT);
    else me->delete_temp(TEMP);
    return 1;
}

int main(object me, string arg)
{
    if( me->query_class() != "monk" )
        return notify_fail("你並非佛門弟子﹐不懂得禪坐調息的法門。\n");
    if( me->is_fighting() )
        return notify_fail("刀光劍影之中﹐如何靜得下心來打坐？\n");
    if( me->is_busy() )
        return notify_fail("你正忙著別的事﹐靜不下心來。\n");
    if( is_fully_rested(me) )
        return notify_fail("你心神清明﹐用不著打坐調息。\n");
    if( me->query_stat("water") < 1 )
        return notify_fail("你口乾舌燥﹐靜不下心來打坐。\n");
    if( me->over_encumbranced() )
        return notify_fail("你身上負擔太重﹐氣息難以調勻。\n");
    if( blocked_msg(me) )
        return notify_fail("你腹中飢餓﹐心神難以安定。\n");

    me->delete_temp(TEMP);
    me->set_temp(TEMP "/room", environment(me));
    message_vision(MSG_START, me);
    me->start_busy((: do_meditation, me :), (: halt_meditation, me :));
    return 1;
}

int help(object me)
{
    write(@HELP
指令格式﹕meditation

盤膝禪坐﹐調息養氣﹐只有佛門弟子懂得這門功夫。

打坐期間神會比平常回得快﹐受了損的神上限也會慢慢回復﹐靈性越高
回得越快﹔精與氣不受打坐影響﹐照平常一樣恢復。和平常的恢復一樣﹐
口渴或負重過重時回不了﹐肚子餓時受損的上限回不了。

神回滿時會自動出定﹐也可以用 halt 提早起身。
口渴、負重過重﹐或肚子餓到再坐也回不了時﹐也會收功起身。
戰鬥中不能打坐﹐打坐時遭人攻擊會倉促出定。

打坐調息只為恢復﹐和增加禪定修養的 zazen 不同﹐兩者不能同時進行。

相關參考：help absorption、help zazen
HELP
    );
    return 1;
}
