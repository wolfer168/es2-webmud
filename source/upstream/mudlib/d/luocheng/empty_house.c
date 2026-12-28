// /d/luocheng/empty_house.c — 羅城：空民房。敘述：新寫。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "空民房");
    set("long", @LONG
一間尋常人家的堂屋﹐桌上還擺著四副碗筷﹐碗裡的飯早就乾成了黑塊﹐筷子橫在碗沿上﹐像是吃到一半便放下了。牆角米缸翻倒在地﹐灶裡的灰冷透了。後頭的門虛掩著﹐看得見一個荒廢的院子。
LONG
    );
    set("exits", ([
        "south" : __DIR__"north_street",
        "north" : __DIR__"manor",
    ]));
    set("detail/碗筷", "四副碗筷擺得端端正正﹐其中一副特別小﹐像是給孩子用的。");
    set("map/area", "羅城");
    setup();
    replace_program(ROOM);
}
