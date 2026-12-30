// /d/longan/npc/a_liang.c — 龍安 NPC：阿良（舊站人物，快車伕），往返紫煙鎮渡口與龍安道。
// 舊站：坐快船到紫煙鎮，找大何或阿良坐快車到龍安（使用者定案，2026-12-30：快車保留）。
// 共用寫法照五堂鎮人力車 /d/wutang/npc/rickshaw.c（兩人不待在同一頭）。一開始在龍安道。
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
    set_name("阿良", ({ "a liang", "liang" }));
    set_race("human");
    set_class("commoner");
    set_level(1);
    set("age", 30);
    set("long", "一個精瘦的年輕車伕，手腳俐落，說話帶笑，車上的馬鈴擦得亮晶晶的，一路上叮叮噹噹地響。\n");
    set("cart_room", "/d/longan/cart_aliang");
    set("rickshaw_partner", "/d/longan/npc/da_he");
    set("rickshaw_yields", 1);      // 與大何同時到時，由阿良讓位
    set("rickshaw", ([
        "pitch" : "往$DEST去的客倌嗎？$PRICE一趟，車子又快又穩！",
        "short" : "客倌，到$DEST要$PRICE，這點錢可不夠呢。",
        "over" : "客倌給多了，到$DEST只要$PRICE，多的您收好。",
        "accept" : "好咧！客倌上車，咱們這就走！",
        "depart" : "$N扶$n上了車，輕輕一抖韁繩，馬鈴叮噹一響，車子便跑了起來。",
        "stop" : "$N收住韁繩，把車停穩，笑道：「客倌，到了！」",
        "arrive" : "$N先跳下車，伸手把$n扶了下來。",
        "farewell" : "客倌慢走，路上小心啊！",
        "ready" : "看見大何來了，笑著迎上去，順手替他牽住了馬。",
        "handover" : "大何哥，你來啦！這兒交給你，我到$DEST那頭去。",
        "leave_alone" : "$N跟大何打了聲招呼，趕著空車往大路上去了，馬鈴一路叮噹作響。",
        "arrive_alone" : "$N趕著空車跑來，把車停在路邊，替馬擦了擦汗。",
    ]));
    set("chat_chance", 15);
    set("chat_msg", ({
        "阿良一邊擦著馬鈴，一邊哼著不成調的小曲。\n",
        "阿良笑道：「坐快車最划算，省腳力，又省時辰。」\n",
        (: pitch :),
    }));
    set_power("C");
    setup();
    start_rickshaw();
}
