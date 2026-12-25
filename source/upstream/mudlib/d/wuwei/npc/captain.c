// captain.c — 武威校尉：在校場操練士兵。
#include <npc.h>
#include <ansi.h>

inherit F_SOLDIER;
#include "/d/pingyang/war_npc.h"   // 「平陽密函」事件：分身提升、NPC 之間只打暈（docs/AREA_PINGYANG.md）
#include "/d/wuwei/wuwei_pike.h"   // 平時就配武威槍法

void create()
{
    seteuid(getuid());
    set_name("武威校尉", ({ "wuwei captain", "wuwei", "captain" }));
    set_race("human");
    set_class("soldier");
    set_level(40);
    set("gender", "male");
    set("age", 34);
    set("long", "武威軍營的校尉，專管校場操練，嗓門洪亮，神情嚴肅。\n");
    set("chat_chance", 4);
    set("chat_msg", ({
        (: command, "say 腰挺直！槍端平！" :),
        (: command, "say 再來一遍，動作要齊！" :),
    }));
    set_power("B");
    PINGYANG_WAR_BOOST;
    WUWEI_PIKE;
    setup();
    carry_object("/d/npc/obj/iron_helmet")->wear();
    carry_object("/d/npc/obj/ring_armor")->wear();
    carry_object("/d/npc/obj/clothboot")->wear();
    carry_object("/custom/weapon/pike/war_lance")->wield("twohanded pike");
}

int accept_fight() { return 0; }

// 「平陽密函」丙線：帶隊的校尉交戰時由事件程式叫他擺陣（虎賁陣訣）。
void force_tactic(string name)
{
    if( living(this_object()) && is_fighting() ) command("tactic " + name);
}
