// /d/npc/storm_chaser.h — 追風劍任務（雪山）的共用進度與說話節奏。
// 雪嶺村肖麗穎（/d/xueshan/npc/hsiao_li_ying.c）、冷梅莊梅嵐武（/d/swaylan/lunmay/npc/may_lan_wu.c）、
// 五堂鎮楊子陵（/d/wutang/npc/yang_zlin.c）、煙波釣叟（/d/wutang/npc/smoke_fisher.c）共用；
// 雪山老松山腰（/d/xueshan/old_pine.c）也讀進度。對話照舊站 es2tips〈青絲釣竿 + 追風劍 + 霹靂雷火彈〉。
// 設計見 docs/AREA_XUESHAN.md「追風劍任務」（使用者定案，2027-01-01）。
//
// 進度記在玩家 storm_chaser/stage：
//   1 肖麗穎收下霹靂雷火彈、說出埋寶的地方   2 在老松樹下挖出追風劍
//   3 把追風劍交給梅嵐武                     4 楊子陵叫你去找河邊釣魚的老伯
//   5 煙波釣叟送了青絲釣竿（任務完成）
//
// 用法：#include 這個檔，自己定義 TICK（一 tick 幾秒）。

#include <ansi.h>

#define SC_STAGE    "storm_chaser/stage"

int sc_stage(object me) { return me->query(SC_STAGE); }

void sc_set_stage(object me, int n)
{
    if( sc_stage(me) < n ) me->set(SC_STAGE, n);
}

int sc_has(string msg, string word)
{
    return stringp(msg) && strsrch(msg, word) >= 0;
}

/* 一段段說話：lines 每項是 ({ 種類, 文字, 之後停幾 tick })。
 * 種類：say（NPC 說話）、act（「$N動作﹕話」同一行，冒號後 HIG）、
 * cyn（青色敘述，$N 是 NPC、$n 是玩家）、call（呼叫 NPC 自己的函式，帶玩家當參數）。
 * 說完前不理別人（sc_talking）；玩家走開就停。 */
object sc_talking;

int sc_here(object who)
{
    return objectp(who) && environment(who) == environment() && living(this_object());
}

void sc_say_lines(object me, mixed *lines, int i)
{
    mixed *ln;
    string *part;

    if( !sc_here(me) || i >= sizeof(lines) ) { sc_talking = 0; return; }
    sc_talking = me;
    ln = lines[i];
    switch( ln[0] ) {
    case "say":
        command("say " + ln[1]);
        break;
    case "act":
        part = explode(ln[1], "﹕");
        message_vision("$N" + part[0] + "﹕" HIG + implode(part[1..], "﹕") + "\n" NOR, this_object(), me);
        break;
    case "cyn":
        message_vision(CYN + ln[1] + "\n" NOR, this_object(), me);
        break;
    case "call":
        call_other(this_object(), ln[1], me);
        break;
    }
    if( i + 1 >= sizeof(lines) ) { sc_talking = 0; return; }
    call_out("sc_say_lines", ln[2] * TICK, me, lines, i + 1);
}

void sc_start_lines(object me, mixed *lines)
{
    sc_talking = me;
    call_out("sc_say_lines", 1, me, lines, 0);
}

/* 這個 NPC 還在說上一段話（不論對誰），就先不理，免得同一段話重複說。 */
int sc_busy(object me)
{
    return objectp(sc_talking) && sc_here(sc_talking);
}
