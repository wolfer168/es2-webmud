// /d/longan/npc/chang_tian_lei.c — 龍安 NPC：「斬魂鬼」張天雷（舊站人物）。張歷的兒子。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("張天雷", ({ "chang tian lei", "chang", "tian lei", "tian", "lei" }));
    set("nickname", "斬魂鬼");
    set_race("human");
    set_class("fighter");
    set_level(40);
    set("gender", "male");
    set("age", 30);
    set("attitude", "peaceful");
    set("long", "張歷的大兒子，生得虎背熊腰，滿臉橫肉，一桿短槍斜扛在肩上，看人的眼神像在找地方下手。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 把短槍在手裡轉了一圈，冷冷地瞪了你一眼。" :),
        (: command, "say 看什麼看？張府也是你隨便亂闖的地方？" :),
    }));
    set_power("A");
    setup();
    carry_object("/d/longan/npc/obj/steel_short_spear")->wield("pike");
}
