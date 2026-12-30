// /d/longan/npc/maid.c — 龍安 NPC：婢女。龍卿身邊的丫鬟。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("婢女", ({ "maid" }));
    set_race("human");
    set_class("commoner");
    set_level(5);
    set("gender", "female");
    set("age", 16);
    set("attitude", "peaceful");
    set("long", "一個梳著雙髻的小丫鬟，手腳伶俐，一雙眼睛滴溜溜地轉，總跟在小姐身邊。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 拿著小剪子修剪花枝。" :),
        (: command, "say 小姐，日頭大了，回閣樓歇歇吧。" :),
    }));
    set_power("C");
    setup();
}
