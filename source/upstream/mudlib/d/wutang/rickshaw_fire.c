// /d/wutang/rickshaw_fire.c — 人力車上（老火的車）：青邪廣場 － 五堂鎮口的路上。
// 沒有出口，車伕到站時會把乘客帶下車（d/wutang/npc/rickshaw.c）。非戰區。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "人力車上");
    set("long", @LONG
一輛老舊的人力車，轅木被手掌磨得油亮，車篷上打了好幾塊補丁。老火在前頭拉著車，腳步不快卻極穩，每一步都踏得紮紮實實，車子走得平平穩穩，只聽得見車輪吱呀吱呀地響個不停。
LONG
    );
    set("no_fight", 1);
    set("map/area", "人力車");
    set("map/layer", "老火的車");   // 兩輛車各一層，地圖上只顯示自己這一輛
    setup();
    replace_program(ROOM);
}
