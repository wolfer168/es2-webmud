// /d/sanyan/post_yard.c — 三煙谷：驛館後院。敘述：新寫。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "驛館後院");
    set("long", @LONG
穿過坍塌的東牆，便是驛館從前的後院，一排馬廄只剩幾根焦黑的木樁，石槽翻倒在地，裂成了兩半。院角一口水井被亂石填了半滿，井欄上壓著半截燒剩的匾額，隱約還認得出「三煙」兩個字。
LONG
    );
    set("exits", ([
        "west" : "/d/sanyan/post_house",
    ]));
    set("detail/匾額", "半截燒剩的匾額﹐黑漆剝落﹐只認得出「三煙」兩個字﹐底下那個字已經燒沒了。");
    set("outdoors", "sanyan");
    set("map/area", "三煙谷");
    setup();
    replace_program(ROOM);
}
