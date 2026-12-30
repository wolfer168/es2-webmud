// /daemon/misc/war_log_d.c — 戰事紀錄：玩家開啟的全服事件（平陽密函、李家村洗劫）由誰、何時開啟、何時終結。
// NEW（使用者指示，2026-12-30）；巫師用 warlog 指令（/cmds/wiz/warlog.c）查看。
//
// 事件程式在開戰時呼叫 war_start()，拿到一個編號；收尾時用這個編號呼叫 war_end()。
// 只留最近 MAX_RECORDS 筆，存在 data/daemon/war_log.o，遊戲重開後仍然記得。
// 遊戲重開（或事件程式被 update）時還沒收尾的事件，記成「中斷」。

#include <localtime.h>

inherit F_SAVE;

#define MAX_RECORDS 20

// 每一筆：([ "no": 編號, "event": 事件代號, "line": 戰線, "id": 開啟者 ID, "name": 開啟者名稱,
//           "start": 開啟時間, "end": 終結時間（0 表示還在進行）, "result": 結果 ])
mixed *records = ({});
int serial = 0;

// 事件代號與戰線的中文名稱。
#define EVENT_NAME ([ "pingyang": "平陽密函", "lee": "李家村洗劫" ])
#define LINE_NAME ([ "jia": "甲線 寨中突圍", "yi": "乙線 平陽來襲", "bing": "丙線 掃蕩平陽山" ])

void create()
{
    int boot = time() - uptime();
    int dirty;

    seteuid(getuid());
    restore();
    if( !arrayp(records) ) records = ({});
    // 開機以前就開始、卻沒收尾的事件：遊戲重開時被中斷了。
    foreach(mapping r in records)
        if( !r["end"] && r["start"] < boot ) {
            r["end"] = boot;
            r["result"] = "遊戲重開，事件中斷";
            dirty = 1;
        }
    if( dirty ) save();
}

string query_save_file() { return DATA_DIR + "daemon/war_log"; }

mixed *query_records() { return records; }

// 開戰：傳回這一場的編號。who 可以是玩家物件或玩家 ID。
int war_start(string event, string line, mixed who)
{
    object ob;
    string id = "", name = "";

    if( objectp(who) ) ob = who;
    else if( stringp(who) && who != "" ) {
        id = who;
        ob = find_player(who);
    }
    if( objectp(ob) ) {
        id = ob->query("id");
        name = ob->name(1);
    }
    // 同一種事件上一場還沒收尾（事件程式被 update 掉了），先記成中斷。
    foreach(mapping r in records)
        if( r["event"] == event && !r["end"] ) {
            r["end"] = time();
            r["result"] = "沒有正常收尾（事件中斷）";
        }
    serial++;
    records += ({ ([ "no": serial, "event": event, "line": line || "", "id": id, "name": name,
        "start": time(), "end": 0, "result": "" ]) });
    if( sizeof(records) > MAX_RECORDS ) records = records[sizeof(records) - MAX_RECORDS..];
    save();
    return serial;
}

// 收尾：記下終結時間與結果。
void war_end(int no, string result)
{
    if( !no ) return;
    foreach(mapping r in records)
        if( r["no"] == no && !r["end"] ) {
            r["end"] = time();
            r["result"] = stringp(result) && result != "" ? result : "結束";
            save();
            return;
        }
}

string event_name(mapping r)
{
    string s = EVENT_NAME[r["event"]] || r["event"];

    if( r["line"] != "" ) s += "．" + (LINE_NAME[r["line"]] || r["line"]);
    return s;
}

// 日期格式：2026-12-30 20:31:05（主機時區）。
string date_string(int t)
{
    mixed *lt = localtime(t);

    return sprintf("%d-%02d-%02d %02d:%02d:%02d", lt[LT_YEAR], lt[LT_MON] + 1,
        lt[LT_MDAY], lt[LT_HOUR], lt[LT_MIN], lt[LT_SEC]);
}
