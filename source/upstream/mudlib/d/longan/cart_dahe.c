// /d/longan/cart_dahe.c — 快車上（大何的車）：紫煙鎮渡口 － 龍安道的路上。
// 沒有出口，車伕到站時會把乘客帶下車（共用檔 /d/wutang/npc/rickshaw.c）。非戰區。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "快車上");
    set("long", @LONG
一輛兩匹馬拉的篷車，車廂裡鋪著乾草，兩旁釘著木條長凳，坐上去硌得人屁股生疼。大何坐在前頭揮著鞭子，馬蹄得得，車輪一路顛簸，篷布縫裡透進來的風帶著一股泥土與青草的氣味。
LONG
    );
    set("no_fight", 1);
    set("map/area", "快車");
    set("map/layer", "大何的車");   // 兩輛車各一層，地圖上只顯示自己這一輛
    setup();
    replace_program(ROOM);
}
