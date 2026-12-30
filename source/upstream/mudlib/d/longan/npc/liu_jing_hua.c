// /d/longan/npc/liu_jing_hua.c — 龍安 NPC：劉景華（舊站人物）。鎮上的地痞，覬覦龍卿；龍頭杖法與星光指環任務的線索人。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("劉景華", ({ "liu jing hua", "liu", "jing hua", "jing", "hua" }));
    set_race("human");
    set_class("thief");
    set_level(30);
    set("gender", "male");
    set("age", 33);
    set("attitude", "peaceful");
    set("long", "一個歪戴帽子的漢子，敞著衣襟，露出一片黑毛胸膛。他翹著腿坐在破桌子上，嘴裡叼著一根草，看人的眼神又賊又滑。\n");
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 把腳翹到桌上，哼起了不成調的小曲。" :),
        (: command, "say 龍家那小妞，嘖嘖 ... 可惜有個老不死的看著。" :),
        (: command, "emote 嘿嘿地乾笑了兩聲，也不知道想到了什麼。" :),
    }));
    set_power("B");
    setup();
    carry_object("/d/npc/obj/cruel_dagger")->wield("dagger");
}
