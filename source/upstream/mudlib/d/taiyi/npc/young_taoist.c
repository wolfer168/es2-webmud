// /d/taiyi/npc/young_taoist.c — 太乙觀 NPC：小道童（Young taoist），在觀門前陪人切磋（docs/AREA_TAIYI.md）。
// 強度比照百花村小學童（/d/baihua/npc/student.c），身穿青衣道袍；可以反覆 fight（使用者定案，2026-12-10）。

#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("小道童", ({ "young taoist", "young", "taoist" }));
    set_race("human");
    set_class("commoner");
    set_level(3);
    set("gender", "male");
    set("age", 10);
    set("long", @LONG
一個梳著小髻的小道童，青衣道袍的下襬拖得有些長。他在觀門前一板一眼地比劃著剛學會的拳腳，見有人走近，眼睛便亮了起來，巴不得找個人過過招。
LONG
    );
    set_power("C");
    setup();
    carry_object("/d/npc/obj/green_robe")->wear();
}

/* 反覆切磋：每次都先把精氣神回滿，只要不是正在比試就接招。 */
int accept_fight(object ob)
{
    string st;

    if( is_fighting() ) {
        command("say 一個一個來，師父說以多欺少不是正道。");
        return 0;
    }
    foreach(st in ({ "gin", "kee", "sen" })) {
        set_stat_effective(st, query_stat_maximum(st));
        set_stat_current(st, query_stat_maximum(st));
    }
    clear_statistic_flags();
    command("emote 拍拍道袍上的塵土，抱拳行了個禮，架勢擺得一本正經。");
    command("say 請賜教！");
    return 1;
}
