// /d/sanyan/npc/star_quest.h — 星光指環（岩心）任務共用的進度與說話節奏。
// 黑衣老人、白衣女子、素衣女子、楊子陵、梅嵐武、應曉天、劉景華、龍卿、聶晟、李勇、李璐雯、余天山共用。
// 設計：專案設計頁 sanyan/design/index.html（第五版，使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。
//
// 進度記在玩家 sanyan_star/step（下線不會不見）：
//   1 黑衣老人開口  2 白衣女子  3 素衣女子  4 楊子陵  5 梅嵐武  6 應曉天  7 劉景華（嘲笑）
//   8 應曉天（改口）  9 劉景華（說實話）  10 龍卿  11 聶晟  12 李勇開價  13 付了五十兩黃金
// 帶著岩心到三煙谷廢棄驛館交給李璐雯，一半機率掉星光指環、一半掉舊銀髮簪，進度清掉，可以再走一次。
// 玩家說的話裡有關鍵字（女娃、女兒，或上一站的人名）就接話；ask 某人 about 關鍵字 也一樣。
//
// 用法：#include 這個檔；NPC 在 relay_say 裡呼叫 sq_try()。這個檔也提供 accept_inquiry()。

#include <ansi.h>

#define SQ_KEY   "sanyan_star/step"
#define SQ_TICK  2
#define SQ_WORDS ({ "女娃", "女兒" })

object sq_talking;

int sq_step(object me) { return me->query(SQ_KEY); }
void sq_set(object me, int n) { me->set(SQ_KEY, n); }

int sq_has(string msg, string *words)
{
    string w;

    if( !stringp(msg) ) return 0;
    foreach( w in words ) if( strsrch(msg, w) >= 0 ) return 1;
    return 0;
}

int sq_here(object who)
{
    return objectp(who) && environment(who) == environment() && living(this_object());
}

/* lines 每項是 ({ 種類, 文字, 之後停幾 tick })。
 * 種類：say（NPC 說話）、act（「$N動作﹕話」同一行，冒號後 HIG）、emote、
 * cyn（青色敘述，$N 是 NPC、$n 是玩家）、call（呼叫 NPC 自己的函式，帶玩家當參數）。 */
void sq_lines(object me, mixed *lines, int i)
{
    mixed *ln;
    string *part;

    if( i >= sizeof(lines) || !living(this_object()) || (ln = lines[i])[0] != "call" && !sq_here(me) ) {
        sq_talking = 0;
        return;
    }
    sq_talking = me;
    switch( ln[0] ) {
    case "say":   command("say " + ln[1]); break;
    case "emote": command("emote " + ln[1]); break;
    case "act":
        part = explode(ln[1], "﹕");
        message_vision("$N" + part[0] + "﹕" HIG + implode(part[1..], "﹕") + "\n" NOR, this_object(), me);
        break;
    case "cyn":   message_vision(CYN + ln[1] + "\n" NOR, this_object(), me); break;
    case "call":  call_other(this_object(), ln[1], me); break;
    }
    if( i + 1 >= sizeof(lines) ) { sq_talking = 0; return; }
    call_out("sq_lines", ln[2] * SQ_TICK, me, lines, i + 1);
}

void sq_start(object me, mixed *lines)
{
    sq_talking = me;
    call_out("sq_lines", 1, me, lines, 0);
}

int sq_busy(object me)
{
    return objectp(sq_talking) && sq_talking != me && sq_here(sq_talking);
}

/* 玩家說的話裡有 words：進度剛好是 need 就說 lines 並把進度設成 done；進度已經是 done 就再說一遍；
 * 還沒走到這一步就搖頭（不洩漏劇情）。回傳 1 表示這句話處理掉了。 */
int sq_try(object who, string msg, string *words, int need, int done, mixed *lines)
{
    int st;

    if( !userp(who) || !sq_has(msg, words) ) return 0;
    if( sq_busy(who) || sq_talking == who ) return 1;
    st = sq_step(who);
    if( st == need || st == done ) {
        if( st == need ) sq_set(who, done);
        sq_start(who, lines);
        return 1;
    }
    if( st < need ) {
        command("emote 搖了搖頭﹐似乎不明白你在說甚麼。");
        return 1;
    }
    return 0;
}

void accept_inquiry(object who, string key)
{
    call_other(this_object(), "relay_say", who, key);
}
