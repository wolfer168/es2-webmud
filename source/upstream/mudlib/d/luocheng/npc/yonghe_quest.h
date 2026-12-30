// /d/luocheng/npc/yonghe_quest.h — 雍和任務：羅城問話的共用進度與說話節奏。
// 小女孩（/d/npc/ghost/ghost_child.c）、賣藥老人老黃（old_huang.c）、掌櫃（innkeeper.c）、
// 龍安王秀才（/d/longan/npc/scholar_wang.c）共用。設計見 docs/AREA_LUOCHENG.md「雍和任務」
// 與專案設計頁（使用者確認，2026-12-30）。
//
// 進度記在玩家 luocheng_yonghe/stage：
//   1 小女孩說了那晚的事（霜兒）      2 老黃說霜兒是孫女、書生說過雍和（霜兒）
//   3 老黃叫你去問掌櫃（雍和）          4 掌櫃說書生託單子給老黃（雍和）
//   5 老黃翻出寫著火靈丹的單子（雍和）  6 掌櫃說王老師去了龍安（書生）→ 王秀才才收書
// 問完一次就記住，之後再打雍和不必重問。
//
// 用法：#include 這個檔，自己定義 TICK（一 tick 幾秒）。

#include <ansi.h>

#define YH_STAGE    "luocheng_yonghe/stage"

int yh_stage(object me) { return me->query(YH_STAGE); }

void yh_set_stage(object me, int n)
{
    if( yh_stage(me) < n ) me->set(YH_STAGE, n);
}

/* 玩家說的話裡有這個字就算（舊站是 say 霜兒、say 雍和、say 書生）。 */
int yh_has(string msg, string word)
{
    return stringp(msg) && strsrch(msg, word) >= 0;
}

/* ------------------------------------------------------------------
 * 一段段說話：lines 每項是 ({ 種類, 文字, 之後停幾 tick })。
 * 種類：say（NPC 說話）、act（「$N動作﹕話」同一行，冒號後 HIG）、
 * cyn（青色敘述，$N 是 NPC、$n 是玩家）、hik（鬼魂的灰字，$N 換成名字）、
 * call（呼叫 NPC 自己的函式，文字是函式名稱，帶玩家當參數）。
 * 說完前不理別人（yh_talking）；玩家走開就停。
 * ------------------------------------------------------------------ */
object yh_talking;

int yh_here(object who)
{
    return objectp(who) && environment(who) == environment() && living(this_object());
}

void yh_say_lines(object me, mixed *lines, int i)
{
    mixed *ln;
    string *part;

    if( !yh_here(me) || i >= sizeof(lines) ) { yh_talking = 0; return; }
    yh_talking = me;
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
    case "hik":
        message("vision", HIK + replace_string(ln[1], "$N", this_object()->name(1)) + "\n" NOR, environment());
        break;
    case "call":
        call_other(this_object(), ln[1], me);
        break;
    }
    if( i + 1 >= sizeof(lines) ) { yh_talking = 0; return; }
    call_out("yh_say_lines", ln[2] * TICK, me, lines, i + 1);
}

void yh_start_lines(object me, mixed *lines)
{
    yh_talking = me;
    call_out("yh_say_lines", 1, me, lines, 0);
}

/* 正在對別人說話時，回 1（呼叫的人就不理這次的話）。 */
int yh_busy(object me)
{
    return objectp(yh_talking) && yh_talking != me && yh_here(yh_talking);
}

/* 說話說到一半時不插平常的閒聊。 */
int chat()
{
    if( objectp(yh_talking) && yh_here(yh_talking) ) return 0;
    return ::chat();
}
