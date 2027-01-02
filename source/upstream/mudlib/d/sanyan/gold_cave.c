// /d/sanyan/gold_cave.c — 三煙谷：石穴。敘述：新寫。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "石穴");
    set("long", @LONG
岩壁上開著一個人工鑿出的石穴，穴口的木樑早已朽爛，歪斜地撐著頭頂的岩石。地上丟著一把斷柄的鐵鎬和幾隻破竹筐，穴壁滿是東一塊西一塊的鑿痕，卻不見半點金光，當年那陣淘金的熱潮，終究只是一場空。
LONG
    );
    set("exits", ([
        "southeast" : "/d/sanyan/stone_steps",
    ]));
    set("detail/鐵鎬", "一把斷了柄的鐵鎬﹐鎬頭鏽得發紅﹐看來被丟在這裡已經很久了。");
    set("map/area", "三煙谷");
    set("map/layer", "洞穴");
    setup();
    replace_program(ROOM);
}
