// /d/swaylan/lunmay/npc/goo.c — 冷梅莊 NPC：古大叔（依水嵐縣設計表）。
// 冷梅莊劍士進階（使用者定案，2027-01-02；docs/martial_arts/冷梅莊_劍士進階.md）：
// 五套冷梅武功都練到天賦上限的弟子走進正廳，他就託你去找楊師兄；說「願意」才開始。對話照舊站劍士任務紀錄。

#include <npc.h>
inherit F_VILLAGER;

#define TICK 2
#include "/d/npc/storm_chaser.h"
#include "/d/npc/lunmay_swordsman.h"

#define ASKED   "lunmay_swordsman/goo_asked"
#define WAIT    60      // 問了之後等多久沒回話就作罷（秒）

void create()
{
    seteuid(getuid());
    set_name("古大叔", ({ "goo" }));
    set("title", "冷梅莊老僕");
    set_race("human");
    set_class("commoner");
    set_level(5);
    set("gender", "male");
    set("age", 70);
    set("long", @LONG
梅家的老長工，背已經有些駝了，手腳卻還俐落，整天在莊裡忙進忙出。他在冷梅莊待了大半輩子，莊裡大小事沒有他不知道的。
LONG
    );
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set_skill("unarmed", 10);
    set_skill("dodge", 10);
    set_skill("parry", 10);
    set_power("C");
    setup();
    carry_object("/obj/area/obj/cloth")->wear();
}

void init()
{
    object me = this_player();

    ::init();
    if( !userp(me) || ls_stage(me) || !ls_qualified(me) ) return;
    if( me->query_temp(ASKED) || sc_busy(me) || is_fighting() ) return;
    me->set_temp(ASKED, 1);
    sc_start_lines(me, ({
        ({ "act", "忽然說道﹕小俠客，你來冷梅莊也很久了吧。", 1 }),
        ({ "act", "繼續說﹕願不願意幫莊裡做點事啊？", 0 }),
    }));
    call_out("give_up", WAIT, me);
}

void give_up(object me)
{
    if( !objectp(me) || !me->query_temp(ASKED) || ls_stage(me) ) return;
    me->delete_temp(ASKED);
    if( sc_here(me) ) message_vision("$N捶了捶腰﹐喃喃道﹕" HIG "年紀大了，跑不動嘍。\n" NOR, this_object());
}

void relay_say(object who, string msg)
{
    if( !userp(who) || !who->query_temp(ASKED) || ls_stage(who) ) return;
    if( !sc_has(msg, "願意") || sc_has(msg, "不願意") ) return;
    who->delete_temp(ASKED);
    ls_set_stage(who, 1);
    remove_call_out("give_up");
    call_out("entrust", 1, who);
}

void entrust(object who)
{
    if( !sc_here(who) ) return;
    tell_object(who, sprintf("%s告訴你﹕" HIG "你快去找你楊師兄告訴他，莊裡給夫人準備的藥材已經用光了。\n" NOR, name()));
}
