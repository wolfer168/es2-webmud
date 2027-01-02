// /d/xueshan/pine_wood.c — 雪嶺村：松林。敘述：新寫。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>


inherit ROOM;

void create()
{
    set("short", "松林");
    set("long", @LONG
小屋後頭是一片松林，松樹長得又高又直，樹下積著厚厚的松針與舊雪。不少松樹被砍去了半截，留下一個個平整的樹樁，樁旁堆著劈好的松柴，碼得整整齊齊，空氣裡滿是松脂的香氣。
LONG
    );
    set("exits", ([
        "east" : "/d/xueshan/hut",
    ]));
    set("objects", ([
        __DIR__"npc/gammer" : 1,   // 老太婆：浩雲槍訣的任務人物（使用者定案，2027-01-02）
    ]));
    set("outdoors", "snow");
    set("map/area", "雪嶺村");
    setup();
    replace_program(ROOM);
}
