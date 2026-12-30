// /d/longan/npc/da_he.c — 龍安 NPC：大何（舊站人物，快車伕），往返紫煙鎮渡口與龍安道。
// 舊站：坐快船到紫煙鎮，找大何或阿良坐快車到龍安（使用者定案，2026-12-30：快車保留）。
// 共用寫法照五堂鎮人力車 /d/wutang/npc/rickshaw.c（兩人不待在同一頭）。一開始在紫煙鎮渡口。
// 區域文件見 docs/AREA_LONGAN.md。

#include <npc.h>
inherit F_VILLAGER;
inherit "/d/wutang/npc/rickshaw";

void create()
{
    seteuid(getuid());
    // 快車的兩頭：紫煙鎮渡口、龍安道；錢要剛好，十兩碎銀一趟（寫法照五堂鎮人力車）。
    STOPS  = ({ "/d/ziyan/ferry", "/d/longan/longan_road" });
    PLACES = ({ "紫煙鎮", "龍安" });
    FARES  = ({ 1000, 1000 });
    PRICES = ({ "十兩碎銀", "十兩碎銀" });
    set_name("大何", ({ "da her", "her" }));
    set_race("human");
    set_class("commoner");
    set_level(1);
    set("age", 30);
    set("long", "五大三粗的車伕，一臉絡腮鬍子，嗓門大得像打雷，手裡的馬鞭甩得劈啪作響，馬卻從來捨不得打一下。\n");
    set("cart_room", "/d/longan/cart_dahe");
    set("rickshaw_partner", "/d/longan/npc/a_liang");
    set("rickshaw", ([
        "pitch" : "往$DEST的快車嘍！$PRICE一趟，天黑前包您到！",
        "short" : "這位客倌，打這兒到$DEST，車錢是$PRICE，少一文都不成。",
        "over" : "多了多了！到$DEST就$PRICE，俺大何不貪這個便宜。",
        "accept" : "好咧！客倌坐穩，俺這就上路！",
        "depart" : "$N等$n上了車，一甩鞭子，兩匹馬撒開四蹄往大路上奔去。",
        "stop" : "$N一勒韁繩，把車停住，回頭嚷道：「客倌，到嘍！」",
        "arrive" : "$N把車停在路邊，伸手把$n扶下車來。",
        "farewell" : "客倌慢走，回頭再來坐俺的車！",
        "ready" : "瞧見阿良來了，跳下車轅，拍了拍馬脖子。",
        "handover" : "阿良，這兒交給你，俺上$DEST那頭攬客去。",
        "leave_alone" : "$N朝阿良揮揮手，跳上車轅，趕著空車往大路上去了。",
        "arrive_alone" : "$N趕著空車得得地跑來，把車停在路邊，抹了把汗。",
    ]));
    set("chat_chance", 15);
    set("chat_msg", ({
        "大何拍著馬脖子，咧嘴笑道：「這兩匹馬跟了俺七八年，比親兄弟還親！」\n",
        "大何扯開嗓子喊道：「往龍安的快車，還有空位嘍！」\n",
        (: pitch :),
    }));
    set_power("C");
    setup();
    start_rickshaw();
}
