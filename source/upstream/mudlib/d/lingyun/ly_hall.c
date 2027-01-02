// /d/lingyun/ly_hall.c — 靈雲觀：正殿。敘述：新寫。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "正殿");
    set("long", @LONG
殿中燈火長明，正中供著一尊茅山祖師的坐像，衣袂飄飄，神態肅穆，像前供桌上擺著一柄古樸的桃木劍與一疊黃紙符。兩旁的蒲團排得整整齊齊，檀香繚繞，靜得連香灰落下的聲音都聽得見。
LONG
    );
    set("exits", ([
        "out" : "/d/lingyun/ly_terrace",
    ]));
    set("objects", ([
        "/d/lingyun/npc/lin_zheng_yang" : 1,
    ]));
    set("map/area", "靈雲觀");
    setup();
    replace_program(ROOM);
}
