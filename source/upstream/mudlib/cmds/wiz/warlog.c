// /cmds/wiz/warlog.c — 戰事紀錄：列出最近 20 場玩家開啟的全服事件，由誰、何時開啟、何時終結。
// NEW（使用者指示，2026-12-30）；紀錄由 /daemon/misc/war_log_d.c 管理。

#define WAR_LOG_D "/daemon/misc/war_log_d"

inherit F_CLEAN_UP;

// 短日期：12-30 20:31
private string short_date(int t)
{
    return WAR_LOG_D->date_string(t)[5..15];
}

int main(object me, string arg)
{
    mixed *recs;
    mapping r;
    string str, name;
    int i;

    seteuid(getuid());
    recs = WAR_LOG_D->query_records();
    if( !arrayp(recs) || !sizeof(recs) ) {
        write("目前還沒有任何戰事紀錄。\n");
        return 1;
    }
    str = "";
    for( i = sizeof(recs) - 1; i >= 0; i-- ) {
        r = recs[i];
        // 事件名稱都是中文，補全形空白對齊（sprintf 的寬度算的是位元組，不是畫面寬度）。
        name = WAR_LOG_D->event_name(r);
        while( strlen(name) < 18 ) name += "　";
        str += sprintf("#%-3d %s %-12s %s ~ %s\n", r["no"], name,
            r["id"] == "" ? "?" : r["id"], short_date(r["start"]),
            !r["end"] ? "進行中" : short_date(r["end"]) + (r["interrupted"] ? " 中斷" : ""));
    }
    me->start_more(str);
    return 1;
}

int help(object me)
{
    write(@HELP
指令格式﹕warlog

列出最近 20 場玩家開啟的戰事，新的在上，一場一行：
編號、事件、開啟者、開啟時間 ~ 終結時間。

遊戲重開時還沒打完的，終結時間後面標「中斷」。
HELP
    );
    return 1;
}
