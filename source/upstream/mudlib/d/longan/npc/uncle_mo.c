// /d/longan/npc/uncle_mo.c — 龍安 NPC：莫大叔（舊站人物，鑄杖匠）。玄烏杖、饕餮法杖的鑄杖任務之後另外做；舊站沒記他在哪一格，放在西大街市集是推測。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("莫大叔", ({ "uncle mo", "uncle", "mo" }));
    set_race("human");
    set_class("commoner");
    set_level(25);
    set("gender", "male");
    set("age", 55);
    set("attitude", "peaceful");
    set("long", "一個打鐵的大叔，兩條胳膊被爐火燻得黝黑，圍裙上燒了好幾個洞。他的攤子上只擺杖，一根刀劍也沒有。\n");
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 拿小錘子在一根鐵杖上敲了敲，側耳聽著聲音。" :),
        (: command, "say 現在的人都喜歡用刀用劍，難道沒人知道杖才是最好的兵器嗎？" :),
        (: command, "say 好的材料，都給那些不識貨的人拿去鑄劍了 ... 可惜啊。" :),
    }));
    set_power("B");
    setup();
}
