// /d/lingyun/ly_storeroom.c — 靈雲觀：倉庫。敘述：舊站原文。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "倉庫");
    set("long", @LONG
一間稍顯破舊的小倉庫﹐倉庫裡面堆滿了大大小小的木箱子﹐也不知道裡面都裝了些甚麼寶貝。這間倉庫打掃得十分乾淨﹐看得出是有人專門負責清理的。
LONG
    );
    set("exits", ([
        "west" : "/d/lingyun/ly_corridor",
    ]));
    set("objects", ([
        "/d/lingyun/npc/chang_zhen" : 1,
    ]));
    set("detail/木箱", "大大小小的木箱子堆得整整齊齊﹐箱蓋都用麻繩捆著﹐上頭貼著寫了字的黃紙條。");
    set("map/area", "靈雲觀");
    setup();
    replace_program(ROOM);
}
