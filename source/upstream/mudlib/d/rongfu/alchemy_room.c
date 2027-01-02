// /d/rongfu/alchemy_room.c — 榮府：丹房。敘述：舊站原文（全文引用，使用者提供的冷梅莊劍士進階紀錄）。
// 設計：專案設計頁 rongfu/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_RONGFU.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "丹房");
    set("long", @LONG
這裡是榮府的煉丹房﹐房間的通風效果相當不錯﹐雖然正點著烈火煮著一個大大的丹爐﹐但你萬全不覺得有多麼炎熱。環繞著丹房四週﹐幾個藥架上放著已經練好了的丹藥。
LONG
    );
    set("exits", ([
        "west" : "/d/rongfu/east_corridor",
    ]));
    set("objects", ([
        "/d/rongfu/npc/ou_yang_zhong" : 1,
    ]));
    set("map/area", "榮府");
    setup();
    replace_program(ROOM);
}
