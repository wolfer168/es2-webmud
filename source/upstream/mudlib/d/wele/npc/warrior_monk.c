// /d/wele/npc/warrior_monk.c — 白象寺 NPC：武僧（新做，使用者確認人物名單，2026-12-24）。
// 練武坪上練功的武僧，可以找他們切磋。
// 區域文件見 docs/AREA_WELE.md。

#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("武僧", ({ "warrior monk", "warrior", "monk" }));
    set_race("human");
    set_class("monk");
    set_level(30);
    set("gender", "male");
    set("age", 25);
    set("attitude", "peaceful");
    set("long", "一個精壯的年輕僧人，僧衣下擺紮在腰間，赤著兩條臂膀，臂上筋肉一塊塊墳起，正對著木樁一拳一掌地打。\n");
    set("custom_faction", "bonze.wele");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 沉腰坐馬﹐一掌拍在木樁上﹐震得樁頂落下一層灰。" :),
        (: command, "emote 收了架子﹐抹了抹額上的汗。" :),
    }));
    set_skill("buddha hands", 90);
    set_skill("chi-yung steps", 90);
    set_skill("luohan force", 90);
    map_skill("unarmed", "buddha hands");
    map_skill("parry", "buddha hands");
    map_skill("dodge", "chi-yung steps");
    map_skill("force", "luohan force");
    set_power("B");
    setup();
    carry_object("/d/wele/npc/obj/monk_robe")->wear();
}
