// /d/longan/npc/long_yi.c — 龍安 NPC：龍義（舊站人物）。龍家子弟。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("龍義", ({ "long yi", "long", "yi" }));
    set_race("human");
    set_class("fighter");
    set_level(35);
    set("gender", "male");
    set("age", 26);
    set("attitude", "peaceful");
    set("long", "龍家的年輕子弟，身形魁梧，手裡一根古銅杖從不離身，閒下來便在閣樓前一招一式地練。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 把古銅杖往地上一頓，震得地板嗡嗡作響。" :),
        (: command, "say 伯父說了，張家的人來一個打一個。" :),
    }));
    set_power("B");
    setup();
    carry_object("/d/longan/npc/obj/copper_staff")->wield("twohanded staff");
    carry_object("/d/longan/npc/obj/buskins")->wear();
}
