// /d/luocheng/peak_xu.c — 羅城（六甲山）：甲戌峰。敘述：新寫。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "甲戌峰");
    set("long", @LONG
甲戌峰是六峰裡最矮的一座﹐據說當年六甲相爭﹐甲戌最先認輸﹐從此峰頂連一棵樹也不肯長。光禿禿的岩石上滿是蝕出的孔洞﹐山風穿過去嗚嗚咽咽的﹐聽來像有人躲在石頭裡哭。
LONG
    );
    set("exits", ([
        "west" : __DIR__"peak_shen",
    ]));
    set("map/area", "六甲山");
    setup();
    replace_program(ROOM);
}
