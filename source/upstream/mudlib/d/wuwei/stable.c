// /d/wuwei/stable.c — 武威軍營：馬廄。房間敘述見 docs/AREA_WUWEI.md 第十節。

#include <room.h>
#include "/d/wuwei/wuwei.h"

inherit ROOM;

void create()
{
    set("short", "馬廄");
    set("long", @LONG
長長的馬廄分成一格一格，每格都釘著厚木欄，戰馬低頭在馬槽裡嚼草，鼻息噴得草屑亂飛。馬糞與乾草的氣味濃得化不開，牆上掛著成排的韁繩與馬鞍，皮革被汗水浸得發黑。
LONG
    );
    set("exits", ([
        "north" : __DIR__"granary",
        "east" : __DIR__"road_w",
        "south" : __DIR__"barracks",
    ]));
    set("objects", ([
        "/d/wuwei/npc/lao_wan" : 1,
        "/d/wuwei/npc/war_horse" : 2,
    ]));
    set("map/area", "武威軍營");
    setup();
}

void init()
{
    ::init();
    add_action("do_search", "search");
}

// 任務三：進度 2 時翻出密信（進度 3）；進度 3 時弄丟了可以再翻一次；其他時候什麼也沒有。
varargs int do_look(object me, string arg)
{
    if( arg == "馬槽" || arg == "靠邊的馬槽" ) {
        write("最靠邊的一格馬槽，草料堆得比別格高出一截，\n"
              "底下隱約露出一角白紙，翻找 (search) 一下也許有發現。\n");
        return 1;
    }
    return ::do_look(me, arg);
}

int do_search(string arg)
{
    object who = this_player(), letter, ob;
    int stage;

    if( !arg || (arg != "馬槽" && arg != "靠邊的馬槽") ) return 0;
    stage = who->query(GS_STAGE);
    if( stage != 2 && stage != 3 ) {
        write("你翻找了一下馬槽裡的草料，沒有發現什麼。\n");
        return 1;
    }
    foreach(ob in all_inventory(who))
        if( ob->query("wuwei_clue") == "letter" ) {
            write("你已經翻出過那封信了。\n");
            return 1;
        }
    message_vision("$N撥開最靠邊那格馬槽裡的草料，仔細翻找。\n", who);
    write("草料底下壓著一封折得極小的信。\n");
    letter = new("/d/wuwei/obj/secret_letter");
    if( !letter->move(who) ) letter->move(this_object());
    if( stage == 2 ) who->set(GS_STAGE, 3);
    return 1;
}
