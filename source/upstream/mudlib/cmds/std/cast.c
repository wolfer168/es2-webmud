

#include <ansi.h>
#include <skill.h>

inherit F_CLEAN_UP;

// 視同對目標下 kill：做法與 kill 指令的 do_kill() 相同。
void start_kill(object me, object obj)
{
    me->kill_ob(obj);

    if( obj->is_fighting(me) && obj->is_killing(me) ) return;

    if( userp(obj) ) {
        obj->fight_ob(me);
        tell_object(obj, HIR "如果你要和" + me->name()
            + "性命相搏，請你也對這個人下一次 kill 指令。\n" NOR);
    } else {
        if( function_exists("accept_kill", obj)
        &&  !obj->is_killing(me)
        &&  obj->accept_kill(me) )
            return;
        if( !obj->is_killing(me) ) obj->kill_ob(me);
        else if( !obj->is_fighting(me) ) obj->fight_ob(me);
    }
}

int main(object me, string arg)
{
    string spells, spl, trg;
    object target;
    int started, result;
        
    if( me->query("life_form") == "ghost" )
        return notify_fail("人死了就一了百了, 快去找城隍復活吧!!\n");

    if( me->is_busy() ) return notify_fail("你現在沒有空！\n");

    if( !arg ) return notify_fail("指令格式﹕cast <咒文名稱> [on <施咒對象>]\n");

    if( sscanf(arg, "%s on %s", spl, trg)==2 ) {
	target = present(trg, environment(me));
	if( !target ) target = present(trg, me);
	if( !target ) return notify_fail("這裡沒有 " + trg + "。\n");

	// add by dragoon, modified by annihilator
	if( userp(target) && !interactive(target) ) {
	     write("你不能對斷線中的人施法。\n");
	     return 1;
	}
    } else {
	spl = arg;
	target = 0;
    }

    if( environment(me)->query("no_magic")
    && !me->is_fighting(target)
    && !(objectp(target) && target->query("unprotect_mark")) ) {
	    tell_object(me, "這裡不准戰鬥。\n");
	    return 1;
    }

    spl = replace_string( spl, " ", "_");

    // 攻擊性的咒文（各咒文系用 is_attack_spell() 回報哪些咒文是攻擊）：
    // 1. 禁止戰鬥的房間（no_fight：客棧、廟宇、商店、渡口等）不能施展。
    // 2. 比試落敗的人氣力已盡（氣被補正回 0），不能立刻再施咒重新開打；
    //    對方是落敗的人也一樣；雙方 kill 的生死相搏不受限。
    //    治療、召喚、祈天這類非攻擊的咒文不受影響。
    if( stringp(spells = me->skill_mapped("spells")) ) {
        object art = SKILL_D(spells);

        if( objectp(art) && function_exists("is_attack_spell", art)
        &&  art->is_attack_spell(spl) ) {
            if( environment(me)->query("no_fight") )
                return notify_fail("這裡禁止戰鬥。\n");
            if( me->query_stat_current("kee") <= 0 )
                return notify_fail("你氣力已盡，沒有餘力再施展咒法。\n");
            if( objectp(target) && living(target) && target != me
            &&  target->query_stat_maximum("kee") > 0
            &&  target->query_stat_current("kee") <= 0
            &&  !me->is_killing(target) && !target->is_killing(me) )
                return notify_fail(target->name() + "已經落敗，無力再戰了。\n");

            // 已經在比試（fight）中施咒，維持比試，不會變成性命相搏；
            // 不在戰鬥中施咒，視同對目標下 kill（使用者指示，2026-12-05）。
            if( !objectp(target) && sizeof(me->query_enemy()) )
                target = me->query_enemy()[0];
            if( objectp(target) && living(target) && target != me
            &&  !me->is_fighting(target) ) {
                if( wizardp(target) || target->query("no_fight") )
                    return notify_fail("不行。\n");
                if( userp(target) && !interactive(target) )
                    return notify_fail("這人現在不在線上。\n");
                // 先確定咒法施展得出來（符紙、神、火候等），才算對目標出手；
                // 施展不出來就不開打（使用者指示，2026-12-12）。
                if( function_exists("can_cast", art)
                &&  !art->can_cast(me, spl, target) )
                    return 0;
                me->set_temp("pending/hidden", 0);
                start_kill(me, target);
                started = 1;
            }
        }
    }

    // 禁止戰鬥的房間（no_fight：客棧、廟宇、商店、渡口等）不能施展攻擊性的咒文；
    // 治療、召喚、祈天這類非攻擊的咒文不受影響。各咒文系用 is_attack_spell() 回報哪些咒文是攻擊。
    if( environment(me)->query("no_fight") && stringp(spells = me->skill_mapped("spells")) ) {
        object art = SKILL_D(spells);

        if( objectp(art) && function_exists("is_attack_spell", art)
        &&  art->is_attack_spell(spl) )
            return notify_fail("這裡禁止戰鬥。\n");
    }

    notify_fail("你請先用 enable 指令選擇你要使用的咒文系。\n");
    if( stringp(spells = me->skill_mapped("spells")) ) {
	result = (int)SKILL_D(spells)->cast_spell(me, spl, target);
	// 施咒沒成功（神不足、沒有符紙等）就取消剛才視同的 kill。
	if( started && !result && objectp(target) ) {
	    me->remove_killer(target);
	    target->remove_killer(me);
	}
	return result;
    }

    return 0;
}

int help (object me)
{
    write(@HELP
指令格式﹕cast <咒文名稱> [on <施咒對象>]

施展法術，你必需要指定<咒文名稱>，<施咒對象>若已處於戰門狀態則可省略。

在你使用某一個咒文之前，你必須先用 enable 指令來指定你要使用的咒文系，並
使用的該咒文系中的咒文，咒文名稱可參考 help taoism。

天師四系攻擊咒術在施展時立即結算命中與傷害，之後才進入行動延遲。
以 enable spells with taoism-fire 等指令選擇火、冰、風、雷系，
每系只有四道咒文。請輸入 cast <咒文英文名> on <目標>，
也可用 cast 1 至 cast 4 作為該系四道咒文的簡寫。
HELP
    );
    return 1;
}

