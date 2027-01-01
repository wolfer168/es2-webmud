// /d/longan/npc/arts_quest.h — 龍安三套武功任務（龍頭杖法、斷魂槍法、雨花劍法）共用的說話節奏。
// 龍騰、劉景華、張歷、張天雲、王秀才、老漢共用。設計見 docs/martial_arts/龍安_三套武功.md。
//
// 用法：#include 這個檔，自己定義 TICK（一 tick 幾秒）。
// 和雍和任務的 yonghe_quest.h 同一套寫法，函式名稱另取，兩個檔可以同時 include。

#include <ansi.h>

/* 玩家說的話裡有這個字就算（舊站是 say 龍頭杖法、say 是）。 */
int aq_has(string msg, string word)
{
    return stringp(msg) && strsrch(msg, word) >= 0;
}

/* ------------------------------------------------------------------
 * 一段段說話：lines 每項是 ({ 種類, 文字, 之後停幾 tick })。
 * 種類：say（NPC 說話）、act（「$N動作﹕話」同一行，冒號後 HIG）、
 * emote（NPC 的表情）、cyn（青色敘述，$N 是 NPC、$n 是玩家）、
 * call（呼叫 NPC 自己的函式，文字是函式名稱，帶玩家當參數）。
 * 說完前不理別人（aq_talking）；玩家走開就停。
 * ------------------------------------------------------------------ */
object aq_talking;

int aq_here(object who)
{
    return objectp(who) && environment(who) == environment() && living(this_object());
}

void aq_say_lines(object me, mixed *lines, int i)
{
    mixed *ln;
    string *part;

    if( !aq_here(me) || i >= sizeof(lines) ) { aq_talking = 0; return; }
    aq_talking = me;
    ln = lines[i];
    switch( ln[0] ) {
    case "say":
        command("say " + ln[1]);
        break;
    case "emote":
        command("emote " + ln[1]);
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
    if( i + 1 >= sizeof(lines) ) { aq_talking = 0; return; }
    call_out("aq_say_lines", ln[2] * TICK, me, lines, i + 1);
}

void aq_start_lines(object me, mixed *lines)
{
    aq_talking = me;
    call_out("aq_say_lines", 1, me, lines, 0);
}

/* 正在對別人說話時，回 1（呼叫的人就不理這次的話）。 */
int aq_busy(object me)
{
    return objectp(aq_talking) && aq_talking != me && aq_here(aq_talking);
}

/* 傳授武功：還不會的人補足到剛好練成（同雪亭鎮鐵匠傳撼山鎚法）；已經會的不再傳授。
 * 傳回 1 表示這次有傳。 */
int aq_teach(object who, string skill)
{
    if( who->query_skill(skill, 1) > 0 || who->query_learn(skill) > 0 ) return 0;
    who->improve_skill_exact(skill,
        who->skill_threshold(skill, who->skill_entry_level(skill)) - who->query_learn(skill));
    return 1;
}

/* 把東西還給玩家；拿不動就放地上。 */
void aq_return(object who, object ob)
{
    if( !objectp(ob) ) return;
    if( !objectp(who) || environment(who) != environment() || !ob->move(who) )
        ob->move(environment());
}
