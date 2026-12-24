// /d/swaylan/gambling_house.c — 水嵐縣（Q14）：如意賭坊（三顆骰子比大小，設計見 docs/GAMBLE_BIG_SMALL.md）。
//
// 原本是「被官府查封的賭場」，使用者決定重開成如意賭坊（2026-12-22）。非戰區、不可偷竊。
// 賭桌是搬不動的物件（obj/gamble_table），look table 看得到這一把所有人下的注。

#include <room.h>

inherit ROOM;

string look_table()
{
    object table = present("gamble table", this_object());

    return table ? table->long() : "堂中空蕩蕩的，賭桌不知搬到哪裡去了。";
}

string look_board()
{
    object dealer = present("hong xiu", this_object());

    return dealer ? dealer->board_string() : "水牌擦得乾乾淨淨，一個字也沒有。";
}

void create()
{
    set("short", "如意賭坊");
    set("long", @LONG
門楣上懸著一塊朱漆金字的招牌，寫著如意賭坊四個大字。堂中一張方桌鋪著墨綠氈布，用金線繡出大、小、豹子三門，桌心擱著一只黑漆骰盅。賭客一層層圍在桌邊，盅蓋沒掀開之前誰也不敢大聲喘氣，牆上還掛著一面水牌，密密麻麻寫著先前開出的點數。
LONG
    );
    set("exits", ([
        "south" : __DIR__"west_gate",
    ]));
    set("objects", ([
        __DIR__"npc/hong_xiu" : 1,
        __DIR__"obj/gamble_table" : 1,
    ]));
    set("no_fight", 1);
    set("no_steal", 1);
    set("map/area", "水嵐縣");
    setup();
}

// look 方桌、賭桌、水牌：內容隨賭局變動，所以不寫成固定的 detail。
varargs int do_look(object me, string arg)
{
    switch(arg) {
    case "方桌": case "賭桌": case "桌子":
        write(look_table());
        return 1;
    case "水牌":
        write(look_board() + "\n");
        return 1;
    }
    return ::do_look(me, arg);
}
