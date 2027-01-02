// /d/lingyun/npc/taoist_boy.c — 靈雲觀練功場：道童（兩名）。

#include <npc.h>

inherit F_VILLAGER;

void create()
{
    set_name("道童", ({ "taoist boy", "taoist", "boy" }));
    set_race("human");
    set_class("commoner");
    set_level(4);
    set("age", 10 + random(4));
    set("long", "一個梳著雙髻的小道童，臉上還帶著稚氣，手裡抓著一疊黃紙符，正踮著腳往木樁假人身上貼。\n");
    set_power("C");
    setup();
}
