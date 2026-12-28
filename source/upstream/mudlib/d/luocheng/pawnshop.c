// /d/luocheng/pawnshop.c — 羅城：當鋪。敘述：舊站原文。
// 荒廢的當鋪，沒有掌櫃；安全區。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "當鋪");
    set("long", @LONG
這間當鋪的規模相當的大﹐單是這個大堂就能和雪亭的當鋪不相上下。但是這當鋪卻早已荒廢﹐當票飄了滿地﹐從傢俱上的腐爛程度看來﹐這裡已經掉空了至少十年。奇怪的是﹐當鋪內有的東西﹐當票﹐璽印﹐甚至連銀票也還被棄置在裡面。可見這當鋪是在緊急的狀況下被迫放棄的﹐但無可置異的是﹐從這裡的規模看來﹐這羅城以前應該相當繁榮。
LONG
    );
    set("exits", ([
        "north" : __DIR__"east_street1",
    ]));
    set("detail/當票", "滿地的當票都寫著同一個年號﹐日期擠在同一個月裡﹐最後一張只寫了一半﹐墨跡拖得老長。");
    set("no_fight", 1);
    set("map/area", "羅城");
    setup();
    replace_program(ROOM);
}
