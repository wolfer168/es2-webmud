// /d/wutang/rickshaw_mouse.c — 人力車上（小鼠兒的車）：青邪廣場 － 五堂鎮口的路上。
// 沒有出口，車伕到站時會把乘客帶下車（d/wutang/npc/rickshaw.c）。非戰區。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "人力車上");
    set("long", @LONG
一輛半新的人力車，車座上鋪著洗得發白的藍布墊子，坐上去倒也挺軟和。小鼠兒在前頭彎著腰拉車，兩條腿跑得飛快，路旁的樹木田埂一路往後退去，車輪碾過石子時，車身便跟著輕輕一晃。
LONG
    );
    set("no_fight", 1);
    set("map/area", "人力車");
    set("map/layer", "小鼠兒的車");   // 兩輛車各一層，地圖上只顯示自己這一輛
    setup();
    replace_program(ROOM);
}
