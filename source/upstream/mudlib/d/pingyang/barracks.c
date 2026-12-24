// /d/pingyang/barracks.c — 平陽山：營房。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "營房");
    set("long", @LONG
一長排木屋裡搭著兩溜通鋪，鋪上墊的是曬乾的茅草，一捲捲鋪蓋都靠牆碼著。每張鋪頭釘著一塊小木牌，寫明屬哪一伍、叫什麼名字。牆上懸著一塊舊木板，刻的是軍中號令，字口裡的朱漆早已褪成了暗紅。
LONG
    );
    set("exits", ([
        "west" : __DIR__"front_camp",
    ]));
    set("detail/號令", "木板上刻著幾條軍中號令，頭一條便是「不得擾民」，刻痕深淺如一，看得出刻的人下了功夫。");
    set("detail/木牌", "每塊小木牌上都寫著伍名和人名，字跡不一，有的歪歪扭扭，像是剛學會寫自己的名字。");
    set("objects", ([
        __DIR__"npc/bandit" : 1,
    ]));
    set("map/area", "平陽寨");
    set("map/layer", "前寨");
    setup();
    replace_program(ROOM);
}
