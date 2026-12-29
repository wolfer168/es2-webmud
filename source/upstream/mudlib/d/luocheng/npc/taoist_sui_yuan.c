// /d/luocheng/npc/taoist_sui_yuan.c — 羅城 NPC：「半吊子」隨緣老道，在法壇小院（d/luocheng/altar_yard.c）。
// 收魂傘任務的起點：當下看得見鬼的人走進法壇小院，他才搭話。嘴硬、符畫得歪，相信先收再說；
// 法力不夠，要靠空空和尚加持。和空空和尚一見面就鬥嘴，誰也少不了誰。
// 任務流程與台詞見 soul_umbrella.h、docs/AREA_LUOCHENG.md（使用者定案，2026-12-28）。

#include <npc.h>
#define UMB_ROLE "taoist"
#include "/d/luocheng/npc/soul_umbrella.h"

void create()
{
    seteuid(getuid());
    set_name("隨緣老道", ({ "taoist sui-yuan", "taoist", "sui-yuan", "sui yuan" }));
    set("nickname", "半吊子");
    set_race("human");
    set_class("taoist");
    set_level(20);
    set("gender", "male");
    set("age", 58);
    set("attitude", "peaceful");
    set("long", "一個乾瘦的老道士﹐道袍洗得發白﹐下巴上稀稀落落幾根鬍子﹐背後斜插著一柄桃木劍。手上沾滿硃砂﹐指甲縫裡都是紅的。\n");
    set("no_slave", 1);   // 任務 NPC：茅山通靈之術附不上去（CLAUDE.md）
    set("chat_chance", 2);
    set("chat_msg", ({
        (: command, "emote 蘸了蘸硃砂﹐在黃紙上畫了一道符﹐端詳半天﹐揉成一團扔了。" :),
        (: command, "say 畫符講究一氣呵成﹐老道今天手氣不順。" :),
        (: command, "emote 斜眼瞄了空空和尚一眼﹐鼻子裡哼了一聲。" :),
    }));
    set_power("B");
    setup();
    carry_object("/d/npc/obj/peachwood_sword")->wield();
}

void init()
{
    object me = this_player();

    ::init();
    if( objectp(me) && userp(me) && !umb_busy() )
        call_out("greet", 1, me);
}

void greet(object me)
{
    int yin, yang;

    if( !objectp(me) || environment(me) != environment() || !living(this_object()) ) return;
    if( umb_busy() || environment()->query_temp("luocheng_boss") ) return;
    if( !me->query_temp("apply/vision_of_ghost") ) return;   // 看不見鬼的人，老道不理
    switch( umb_stage(me) ) {
    case 0:
        umb_set_stage(me, 1);
        umb_start(me, TALK_OPEN);
        return;
    case 1:
        if( time() - me->query_temp(UMB_KEY "reminded") < 300 ) return;
        me->set_temp(UMB_KEY "reminded", time());
        yin = umb_need(me, "yin", UMB_YIN_NEED);
        yang = umb_need(me, "yang", UMB_YANG_NEED);
        command("say 符紙帶來了沒有？" + (yin > 0 ? "少陰符還差" + chinese_number(yin) + "張" : "少陰符夠了")
            + "﹐" + (yang > 0 ? "正陽符還差" + chinese_number(yang) + "張。" : "正陽符夠了。"));
        return;
    }
}
