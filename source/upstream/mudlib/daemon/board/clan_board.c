/*---
description: 幫派佈告欄。每個幫派的大廳各掛一面，留言各自分開存；設計見 docs/CLAN_HALL.md（使用者指示，2026-12-07）。
---*/
// 由 /daemon/misc/clan_d.c 複製、設好 board_id（clan_<幫派序號>）後呼叫 setup() 讀回留言，再掛進該幫大廳。
// 大廳只有該幫幫眾與巫師進得去，所以只有自己人看得到、寫得了。
inherit BULLETIN_BOARD;

private void
create()
{
  set_name("幫派佈告欄", ({ "clan board", "board" }));
  set("capacity", 50);
  set("long", "這是一面掛在大廳牆上的木製佈告欄﹐幫中弟子有什麼消息、約定或交代﹐都在這裡留字互通﹐外人看不到。\n");
}

// 名稱後面顯示「Clan Board」（預設只會把第一個字母大寫）。
string query_id() { return "Clan Board"; }
