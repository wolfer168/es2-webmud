// /d/clan/npc/guard.h — 幫派護衛、寶閣護衛共用：陪幫眾比試（使用者指示，2026-12-07）。
// 照李家村廣場水井邊的小孩可以 fight；比試輸了馬上回滿精氣神，可以一直 fight 下去。
// 不擋 kill：被殺死後等房間重置再出現。

int accept_fight(object ob) { return 1; }

void lose_fight(object opponent)
{
    ::lose_fight(opponent);
    foreach(string st in ({ "gin", "kee", "sen" })) {
        if( !query_stat_maximum(st) ) continue;
        set_stat_effective(st, query_stat_maximum(st));
        set_stat_current(st, query_stat_maximum(st));
    }
    command("say 好俊的身手﹗容我喘口氣﹐咱們再來過﹗");
}
