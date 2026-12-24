// gate_guard.c — 武威軍營轅門的守門士兵。武威軍營的軍人進出轅門時，順便更新稱號上的軍階。
#include <npc.h>
#include <ansi.h>
#include "/d/wuwei/wuwei.h"

inherit F_SOLDIER;
#include "/d/pingyang/war_npc.h"   // 「平陽密函」事件：分身提升、NPC 之間只打暈（docs/AREA_PINGYANG.md）
#include "/d/wuwei/wuwei_pike.h"   // 平時就配武威槍法

void create()
{
    seteuid(getuid());
    set_name("守門士兵", ({ "gate guard", "guard", "soldier" }));
    set_race("human");
    set_class("soldier");
    set_level(35);
    set("gender", "male");
    set("age", 28);
    set("long", "武威軍營轅門的守兵，持槍立在門旁，目光冷硬地掃過來往的行人。\n");
    set("chat_chance", 2);
    set("chat_msg", ({
        (: command, "emote 持槍而立，目光冷硬地掃過來往行人。" :),
    }));
    set_power("C");
    PINGYANG_WAR_BOOST;
    WUWEI_PIKE;
    setup();
    carry_object("/d/npc/obj/helmet")->wear();
    carry_object("/d/npc/obj/leather_armor")->wear();
    carry_object("/d/npc/obj/clothboot")->wear();
    carry_object("/custom/weapon/pike/war_lance")->wield("twohanded pike");
}

void init()
{
    object who = this_player();

    ::init();
    // 軍人進出轅門時，稱號依現在的軍階更新（晉階了稱號就跟著換）。
    if( userp(who) ) RANK_D->refresh_title(who);
}

int accept_fight() { return 0; }

void accept_inquiry(object who, string key)
{
    command("say 營中的事，請找裡面的長官。");
}
