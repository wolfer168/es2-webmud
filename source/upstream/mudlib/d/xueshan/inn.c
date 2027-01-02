// /d/xueshan/inn.c — 雪嶺村：雪山客棧。敘述：新寫。
// 戰區：不是安全區、不能存檔，店小二照常賣東西（使用者指示，2027-01-01；原本是 INN 存檔點）。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "雪山客棧");
    set("long", @LONG
客棧不大，堂中一座磚砌的火塘燒得正旺，松柴劈啪作響，烤得滿屋暖烘烘的。幾張粗木桌旁散坐著進山採藥的客人和行商，低聲談著山上的雪情；牆上掛滿了獸皮與獵具，倒像是一間獵戶的大屋。
LONG
    );
    set("exits", ([
        "west" : "/d/xueshan/inn_front",
    ]));
    set("objects", ([
        __DIR__"npc/waiter" : 1,
        __DIR__"npc/hsiao_li_ying" : 1,
        __DIR__"npc/lee_ying_xiao" : 1,
    ]));
    set("map/area", "雪嶺村");
    setup();
}
