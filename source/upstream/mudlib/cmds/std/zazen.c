// zazen：和尚打坐，增加禪定修養（使用者定案，2026-10-19；2026-12-25 起不再增加善想禪要）。實際內容見 /daemon/skill/absorption.c。

inherit F_CLEAN_UP;

private void create() { seteuid(getuid()); }

int main(object me, string arg)
{
    return SKILL_D("absorption")->start_zazen(me);
}

int help(object me)
{
    write(@HELP
指令格式﹕zazen

盤膝打坐﹐收攝心念﹐增加禪定修養。只有佛門弟子能夠打坐。
打坐期間每隔一會兒增加禪定修養﹐多寡看慧根﹔同時會持續耗神﹐
神上限也會慢慢受損﹐神不足時便會出定﹐也可以用 halt 隨時停下。

善想禪要要靠研讀佛經提升﹐打坐不會增加善想禪要。
寶蓮寺弟子善想禪法練到相當火候﹐打坐時有機會進入佛化。

相關參考：help absorption、help meditation
HELP
    );
    return 1;
}
