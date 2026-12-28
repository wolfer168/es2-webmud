// /d/luocheng/herb_shop.c — 羅城：黃記藥鋪。敘述：舊站原文。
// 安全區。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "黃記藥鋪");
    set("long", @LONG
這間小藥鋪裡的陳設頗為不少﹐一個個五六呎高的百子櫃﹐還在散發出強烈的山草藥的氣味。牆上掛著三四幅的掛畫。有一張神農試草圖最顯眼﹐畫風很有名家的風骨。黑漆金字的招牌﹐和這個死靜的城市顯得格格不入。奇怪的是﹐在這人煙罕至的窮村僻壤裡﹐開再大的藥鋪也不見得有人會來買吧。
LONG
    );
    set("exits", ([
        "south" : __DIR__"east_street2",
    ]));
    set("detail/神農試草圖", "畫上的神農氏披著樹葉﹐手裡拈著一株草正往嘴裡送﹐筆法蒼勁﹐落款卻被人刮掉了。");
    set("objects", ([
        __DIR__"npc/old_huang" : 1,
    ]));
    set("no_fight", 1);
    set("map/area", "羅城");
    setup();
    replace_program(ROOM);
}
