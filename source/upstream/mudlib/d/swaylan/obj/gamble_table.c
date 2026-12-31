// /d/swaylan/obj/gamble_table.c — 如意賭坊的賭桌：搬不動，look table 看這一把所有人下的注。
// 設計見 docs/GAMBLE_BIG_SMALL.md（使用者指示，2026-12-22）。

inherit ITEM;

void create()
{
    set_name("賭桌", ({ "gamble table", "table" }));
    set_weight(200000);
    set("unit", "張");
    set("no_get", "賭桌重得很，你根本搬不動。\n");
    set("value", 0);
    // 敘述含指令列表或表格，look 時照原排版顯示，不重排（2026-12-31）。
    set("preformatted_long", 1);
}

varargs string long(int raw)
{
    object dealer = environment() ? present("hong xiu", environment()) : 0;

    return "一張鋪著墨綠氈布的方桌，用金線繡出大、小、豹子三門，\n桌心擱著一只黑漆骰盅。\n\n"
        + (dealer ? dealer->bets_string() : "桌上還沒有人下注。\n")
        + @RULE

桌邊用硃筆寫著押注 (bet) 的規矩，每門一兩到一百兩黃金，最多三門，
賭注從錢莊的存款扣，贏的錢也存回去：
  大　　　　　bet 10 for big　　  十一點以上，一賠一
  小　　　　　bet 10 for small　　十點以下，一賠一
  任何豹子　　bet 10 for same　　 一賠三十
  豹子五　　　bet 10 for 555　　　111 到 666，一賠一百八十
  總點五　　　bet 10 for 5　　　　3 到 18，賠率看點數
  單骰五　　　bet 10 for 05　　　 01 到 06，出現幾顆賠幾倍
開出豹子時，押大押小都算輸。總點的賠率見賭坊的說明 (help gamble2)。
RULE;
}
