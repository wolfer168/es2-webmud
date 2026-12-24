// soldier.c — 武威軍營的巡營士兵。分佈在營道上巡邏。
#include <npc.h>
#include <ansi.h>

inherit F_SOLDIER;
#include "/d/pingyang/war_npc.h"   // 「平陽密函」事件：分身提升、NPC 之間只打暈（docs/AREA_PINGYANG.md）
#include "/d/wuwei/wuwei_pike.h"   // 平時就配武威槍法

void create()
{
    seteuid(getuid());
    set_name("巡營士兵", ({ "patrol soldier", "patrol", "soldier" }));
    set_race("human");
    set_class("soldier");
    set_level(35);
    set("gender", "male");
    set("age", 26);
    set("long", "武威軍營的巡營士兵，一身整齊的軍裝，走起路來步伐方正。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 列隊走過，靴聲整齊。" :),
        (: command, "emote 警覺地四下張望。" :),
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

int accept_fight() { return 0; }

// 任務三：認錯人的巡營士兵只回一句不解的話。
void accept_inquiry(object who, string key)
{
    message_vision("$N一臉不解地看著$n。\n", this_object(), who);
}
