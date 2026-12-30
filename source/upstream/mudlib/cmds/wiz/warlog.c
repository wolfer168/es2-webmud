// /cmds/wiz/warlog.c — 戰事紀錄：列出最近 20 場玩家開啟的全服事件，由誰、何時開啟、何時終結。
// NEW（使用者指示，2026-12-30）；紀錄由 /daemon/misc/war_log_d.c 管理。

#define WAR_LOG_D "/daemon/misc/war_log_d"

inherit F_CLEAN_UP;

private string duration(int sec)
{
    if( sec < 60 ) return sec + " 秒";
    if( sec < 3600 ) return sprintf("%d 分 %d 秒", sec / 60, sec % 60);
    return sprintf("%d 小時 %d 分", sec / 3600, (sec % 3600) / 60);
}

int main(object me, string arg)
{
    mixed *recs;
    mapping r;
    string str, who;
    int i;

    seteuid(getuid());
    recs = WAR_LOG_D->query_records();
    if( !arrayp(recs) || !sizeof(recs) ) {
        write("目前還沒有任何戰事紀錄。\n");
        return 1;
    }
    str = sprintf("近期戰事紀錄（共 %d 筆，新的在上）：\n", sizeof(recs));
    for( i = sizeof(recs) - 1; i >= 0; i-- ) {
        r = recs[i];
        who = r["id"] == "" ? "（不明）"
            : (r["name"] != "" ? r["name"] + "(" + r["id"] + ")" : r["id"]);
        str += sprintf("\n[%d] %s\n", r["no"], WAR_LOG_D->event_name(r));
        str += sprintf("    開啟：%s　%s\n", WAR_LOG_D->date_string(r["start"]), who);
        if( r["end"] )
            str += sprintf("    終結：%s　歷時 %s　%s\n", WAR_LOG_D->date_string(r["end"]),
                duration(r["end"] - r["start"]), r["result"]);
        else
            str += sprintf("    終結：進行中（已開打 %s）\n", duration(time() - r["start"]));
    }
    me->start_more(str);
    return 1;
}

int help(object me)
{
    write(@HELP
指令格式﹕warlog

列出最近 20 場玩家開啟的全服戰事，新的在上，每場列出：
    事件名稱（平陽密函分甲、乙、丙線；李家村洗劫）
    開啟：開戰的時間、開啟的玩家
    終結：收尾的時間、打了多久、結果

開啟時間的算法：
    平陽密函  兩軍開始交戰的那一刻（甲線被發現或密函交給公孫一笑、
              乙線密函交給姜長纓後響箭放完、丙線軍鼓擂完第三通）。
    李家村洗劫  玩家把孝敬交給野羊山探子的那一刻。

紀錄只留最近 20 筆，遊戲重開後仍然記得；遊戲重開時還沒打完的
事件會記成「遊戲重開，事件中斷」。
HELP
    );
    return 1;
}
