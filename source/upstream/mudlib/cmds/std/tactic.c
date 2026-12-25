// tactic.c — 施展戰術兵法的指令（使用者指示，2026-11-26）。
// 戰術兵法（strategy）是一類技能，比照咒術（spells）與 cast：兵法技能要先 enable 在 strategy 上，
// tactic <陣式> [for 目標] 交給該技能檔的 tactic_action() 處理。

#include <skill.h>

inherit F_CLEAN_UP;

int main(object me, string arg)
{
    string art, act, trg;
    object target;

    if( me->query("life_form") == "ghost" )
        return notify_fail("人死了就一了百了, 快去找城隍復活吧!!\n");

    if( me->is_busy() ) return notify_fail("你現在沒有空！\n");

    if( !arg ) return notify_fail("指令格式﹕tactic <陣式名稱> [for <目標>]\n");

    if( sscanf(arg, "%s for %s", act, trg) == 2 ) {
        target = present(trg, environment(me));
        if( !target ) return notify_fail("這裡沒有 " + trg + "。\n");
    } else if( strsrch(arg, " on ") != -1 ) {
        // 指定目標的介詞改用 for（使用者指示，2026-12-25），舊寫法提示正確格式。
        return notify_fail("指令格式﹕tactic <陣式名稱> [for <目標>]\n");
    } else {
        act = arg;
        target = 0;
    }

    if( environment(me)->query("no_fight") )
        return notify_fail("這裡不准戰鬥。\n");

    act = replace_string(act, " ", "_");

    notify_fail("你請先用 enable 指令選擇你要使用的戰術兵法。\n");
    if( stringp(art = me->skill_mapped("strategy")) && art != "strategy" )
        return (int)SKILL_D(art)->tactic_action(me, act, target);

    return 0;
}

int help(object me)
{
    write(@HELP
指令格式﹕tactic <陣式名稱> [for <目標>]

在戰鬥中布下所學戰術兵法的陣式。

指定目標﹕後面加上 for <目標>，例如 tactic snake for bandit。
          目標必須是正在和你交手的人。只護住自己的陣式不用指定。
不寫目標﹕已用 charge 指令選定首要攻擊目標時，就對他施展；
          沒有選定時，從眼前和你交手的對手中隨機挑一個。

兵法要先用 enable 指令選擇，例如
enable strategy with tiger_array，陣式的名稱與用法可以參考該兵法的說明
(help tiger_array)。

HELP
    );
    return 1;
}
