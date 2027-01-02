// /d/rongfu/hall.c — 榮府：大廳。敘述：新寫。
// 設計：專案設計頁 rongfu/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_RONGFU.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "大廳");
    set("long", @LONG
大廳寬敞軒昂，八根合抱粗的楠木柱子撐起高高的屋頂。正中擺著一張紫檀太師椅，椅後屏風繡著猛虎下山，兩壁掛滿御賜的匾額與名家字畫，處處透著官宦世家的威勢，連空氣裡都浮著一縷沉沉的檀香。
LONG
    );
    set("exits", ([
        "south" : "/d/rongfu/front_yard",
        "north" : "/d/rongfu/inner_gate",
    ]));
    set("objects", ([
        "/d/rongfu/npc/rong_shi_guo" : 1,
    ]));
    set("map/area", "榮府");
    setup();
    replace_program(ROOM);
}
