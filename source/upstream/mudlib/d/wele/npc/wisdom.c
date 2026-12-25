// /d/wele/npc/wisdom.c — 白象寺 NPC：人靈之僕（舊站人物 Wisdom，藏經塔底）。
// 舊站只留下名字；這裡做成守著石窟的老僕，偶爾提一句石壁上的口訣。
// 區域文件見 docs/AREA_WELE.md。

#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("人靈之僕", ({ "wisdom", "servant" }));
    set_race("human");
    set_class("commoner");
    set_level(40);
    set("gender", "male");
    set("age", 90);
    set("attitude", "peaceful");
    set("long", "一個佝僂的老人，看不出有多大年紀，一雙眼睛卻清亮得出奇，像是把這石窟裡每一個字都記在了心裡。\n");
    set("chat_chance", 2);
    set("chat_msg", ({
        (: command, "say 能走到這裡的人﹐身上的殺氣多半不輕。" :),
        (: command, "emote 抬頭望著石壁上的口訣﹐輕輕搖了搖頭。" :),
    }));
    set_power("B");
    setup();
    carry_object("/d/npc/obj/coarse_cloth")->wear();
}
