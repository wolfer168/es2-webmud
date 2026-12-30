// /d/luocheng/npc/innkeeper.c — 羅城 NPC：掌櫃（Innkeeper，舊站人物），在羅城客棧（d/luocheng/inn.c）。
// 賣饅頭與小水袋。雍和任務：照舊站順序回「雍和」「書生」（共用流程 yonghe_quest.h）。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <npc.h>
inherit F_VILLAGER;
inherit F_VENDOR;

#define TICK    2
#include "/d/luocheng/npc/yonghe_quest.h"

void init()
{
    ::init();
    add_action("do_vendor_list", "list");
}

void create()
{
    seteuid(getuid());
    set_name("掌櫃", ({ "innkeeper" }));
    set_race("human");
    set_class("commoner");
    set_level(5);
    set("gender", "male");
    set("age", 52);
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("long", "一個瘦瘦乾乾的中年人﹐守著櫃檯撥算盤﹐算盤珠子撥得慢吞吞的﹐好像也不在乎算出來是多少。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 撥了兩下算盤﹐又停下來發呆。" :),
        (: command, "say 城裡就剩我這一家還開著﹐不開又能去哪兒呢。" :),
        (: command, "emote 往門外望了一眼﹐搖搖頭﹐低頭擦起櫃檯。" :),
        (: command, "say 客官在街上聽見有人叫你﹐千萬別回頭。" :),
    }));
    set("merchandise", ([
        "/obj/food/manto" : 30,
        "/d/npc/obj/small_waterskin" : 20,
    ]));
    set_power("C");
    setup();
}

// ------------------------------------------------------------------
// 雍和任務（使用者確認，2026-12-30）
// ------------------------------------------------------------------
void relay_say(object who, string msg)
{
    int st;

    if( !userp(who) || yh_busy(who) ) return;
    st = yh_stage(who);
    if( yh_has(msg, "雍和") && st == 3 ) {
        yh_set_stage(who, 4);
        yh_start_lines(who, ({
            ({ "act", "撥算盤的手停了下來﹐壓低了聲音道﹕這兩個字﹐客官少在城裡大聲講。", 1 }),
            ({ "say", "那書生喝醉了說過﹐雍和是書上寫的山裡怪獸﹐專吃人的魂。", 1 }),
            ({ "say", "大夥兒都當他說醉話﹐後來城裡死了一半的人﹐就沒人笑了。", 1 }),
            ({ "say", "封城前一晚﹐他託我拿了張單子給賣藥的老黃。", 0 }),
        }));
        return;
    }
    if( yh_has(msg, "書生") && st == 5 ) {
        yh_set_stage(who, 6);
        yh_start_lines(who, ({
            ({ "say", "你說我們以前的那個私塾王老師吧﹖", 1 }),          // 舊站原句
            ({ "say", "瘟疫爆發後聽說他到龍安賣書去了。", 1 }),          // 舊站原句
            ({ "say", "說也奇怪﹐他那幾箱書一本也沒帶走﹐聽說都鎖在私塾底下。", 0 }),
        }));
        return;
    }
    if( (yh_has(msg, "雍和") || yh_has(msg, "書生")) && st < 3 )
        yh_start_lines(who, ({ ({ "say", "客官要住店還是要吃飯﹖", 0 }) }));
}
