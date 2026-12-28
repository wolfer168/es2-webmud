// /d/luocheng/peak_zi.c — 羅城（六甲山）：甲子中峰。敘述：舊站原文。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "甲子中峰");
    set("long", @LONG
你幾經辛苦﹐終於爬過了甲寅峰﹐你往下一望﹐不禁手足發軟。原來你不經不覺﹐已經爬上了六合山的最高峰﹐下面的羅城已經變得微不及視﹐而你亦覺得身上越來越冷。你再沒膽爬落山了﹐有道是上山容易落山難﹐看來你為有繼續向上爬了。在險盡惡絕的環境之下﹐你四眼張望有沒有可以暫時棲身之所﹐卻隱約看到峰頂有個山洞﹐你不及細看﹐還是快上去看看吧。
LONG
    );
    set("exits", ([
        "down" : __DIR__"peak_yin",
        "enter" : __DIR__"peak_cave",
    ]));
    set("map/area", "六甲山");
    set("map/layer", "峰頂");
    setup();
    replace_program(ROOM);
}
