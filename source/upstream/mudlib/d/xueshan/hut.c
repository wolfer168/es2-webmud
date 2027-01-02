// /d/xueshan/hut.c — 雪嶺村：小屋。敘述：舊資料（全文引用）。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>


inherit ROOM;

void create()
{
    set("short", "小屋");
    set("long", @LONG
這間小木屋就是雪嶺裡唯一的小店﹐除了出售一些日用品外﹐還為來這裡採藥的人準備了熱氣騰騰的食物和飲水﹐以方便採藥的人們在這一帶休息。
LONG
    );
    set("exits", ([
        "east" : "/d/xueshan/village_w",
        "west" : "/d/xueshan/pine_wood",
    ]));
    set("objects", ([
        __DIR__"npc/chang_cheng" : 1,
        __DIR__"npc/child" : 1,
    ]));
    set("map/area", "雪嶺村");
    setup();
    replace_program(ROOM);
}
