// /d/longan/cart_aliang.c — 快車上（阿良的車）：紫煙鎮渡口 － 龍安道的路上。
// 沒有出口，車伕到站時會把乘客帶下車（共用檔 /d/wutang/npc/rickshaw.c）。非戰區。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "快車上");
    set("long", @LONG
一輛半舊的篷車，車廂不大，卻收拾得乾乾淨淨，長凳上還墊了一層棉墊。阿良在前頭趕著馬，嘴裡哼著小調，車子跑得又快又穩，只聽得馬鈴叮叮噹噹地一路響個不停。
LONG
    );
    set("no_fight", 1);
    set("map/area", "快車");
    set("map/layer", "阿良的車");   // 兩輛車各一層，地圖上只顯示自己這一輛
    setup();
    replace_program(ROOM);
}
