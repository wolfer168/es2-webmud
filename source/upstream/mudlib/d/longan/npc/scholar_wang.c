// /d/longan/npc/scholar_wang.c — 龍安 NPC：王秀才（舊站人物）。酒店主人，賣酒；原是羅城私塾的王老師，瘟疫後搬來龍安。雍和任務：收【山海經】、說雍和的來歷、給火靈丹（舊站原句）。雨花劍法任務：收任何一本古文書、送一瓶梨花汾酒（舊站）。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_VILLAGER;
inherit F_VENDOR;

#define TICK    2
#include "/d/luocheng/npc/yonghe_quest.h"
#include "/d/longan/npc/arts_quest.h"

int archaic_book(object ob);
int accept_archaic(object me, object ob);

void init()
{
    ::init();
    add_action("do_vendor_list", "list");
}

void create()
{
    seteuid(getuid());
    set_name("王秀才", ({ "scholar wang", "scholar", "wang" }));
    set_race("human");
    set_class("scholar");
    set_level(20);
    set("gender", "male");
    set("age", 52);
    set("attitude", "peaceful");
    set("long", "一個瘦長的中年書生，青布長衫洗得發白，袖口沾著酒漬。說是開酒店，櫃上卻堆著幾疊翻爛了的舊書，他自己倒比客人喝得還多。\n");
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 捧著一本舊書搖頭晃腦地唸了兩句，又端起酒碗喝了一口。" :),
        (: command, "say 小店只賣酒，不賣菜。缸裡的白酒，客倌儘管自己舀。" :),
        (: command, "say 魏兄說今晚要來論書，這酒可得先留一罈。" :),
        (: command, "emote 望著門外出了一會兒神，低聲嘆道：羅城 ... 唉 ..." :),
    }));
    set("merchandise", ([
        "/d/npc/obj/white_wine" : 30,
        "/d/npc/obj/sweet_chrysanthemum_wine" : 30,
        "/d/longan/npc/obj/wujiapi_wine" : 30,
    ]));
    set_power("C");
    setup();
}

// ------------------------------------------------------------------
// 雍和任務（使用者確認，2026-12-30）：對話照舊站原句。
// 要先在羅城問到「書生」那一步（luocheng_yonghe/stage 6）才收書；
// 收了書記在玩家 temp yonghe/wang：1 收了書、2 說完雍和等「願意」。一本書換一顆丹。
// ------------------------------------------------------------------
int accept_object(object me, object ob)
{
    if( userp(me) && !ob->query("yonghe_book") && archaic_book(ob) ) return accept_archaic(me, ob);
    if( !userp(me) || !ob->query("yonghe_book") ) return 0;
    if( yh_busy(me) ) return notify_fail(name() + "正忙著﹐沒空理你。\n");
    if( yh_stage(me) < 6 ) {
        call_out("wang_refuse", 1, me, ob);
        return 1;
    }
    me->set_temp("yonghe/wang", 1);
    call_out("destruct_book", 1, ob);
    yh_start_lines(me, ({
        ({ "cyn", "$N「嗯」的一聲﹐一副欲言又止的樣子。", 1 }),
        ({ "act", "看了兩頁說﹕嗯﹐你從哪兒拿來我的書﹖", 0 }),
    }));
    return 1;
}

void destruct_book(object ob)
{
    if( objectp(ob) ) destruct(ob);
}

// 沒在羅城問清楚的人：翻兩頁又塞回去。
void wang_refuse(object me, object ob)
{
    if( !objectp(ob) ) return;
    if( !objectp(me) || environment(me) != environment() ) { ob->move(environment()); return; }
    message_vision(CYN "$N接過書翻了兩頁﹐又塞回給$n。\n" NOR, this_object(), me);
    command("say 這書哪兒來的﹖你先回羅城問清楚了再來。");
    if( !ob->move(me) ) ob->move(environment());
}

void relay_say(object who, string msg)
{
    if( !userp(who) || yh_busy(who) ) return;
    switch( who->query_temp("yonghe/wang") ) {
    case 1:
        if( !yh_has(msg, "羅城") && !yh_has(msg, "雍和") ) return;
        who->set_temp("yonghe/wang", 2);
        yh_start_lines(who, ({
            ({ "say", "雍和現在是藏在羅城的六甲山中。", 1 }),
            ({ "say", "你看這【山海經】中山篇。", 1 }),
            ({ "act", "唸道﹕又東南三百里﹐曰豐山。有獸焉﹐其狀如蝯﹐赤目、赤喙、黃身﹐名曰雍和﹐見則國有大恐。", 1 }),
            ({ "say", "雍和最是喜居寒冷陰暗之地﹐在其中吸取日月精華。", 1 }),
            ({ "say", "然後以人的靈魂為食﹐死者外貌看起來就像是中毒而死。", 1 }),
            ({ "say", "為了對付那孽障﹐我特地找來這至陽的火靈丹。", 1 }),
            ({ "say", "如果你願意幫我去收拾那妖孽﹐這火靈丹我就送給你。", 0 }),
        }));
        return;
    case 2:
        if( !yh_has(msg, "願意") ) return;
        yh_start_lines(who, ({
            ({ "act", "喜道﹕好﹐那我就祝你馬到功成。", 1 }),
            ({ "call", "give_pill", 0 }),
        }));
        return;
    }
}

void give_pill(object me)
{
    object pill;

    if( me->query_temp("yonghe/wang") != 2 ) return;
    me->delete_temp("yonghe/wang");     // 給了丹才清掉：話沒聽完就走開，回來再說一次願意就好
    pill = new("/d/longan/npc/obj/fire_pill");
    message_vision(CYN "$N從櫃檯底下摸出一個小瓷瓶﹐倒出一顆火靈丹交給$n。\n" NOR, this_object(), me);
    if( !pill->move(me) ) pill->move(environment());
}

// ------------------------------------------------------------------
// 雨花劍法（舊站）：給他任何一本古文書（例如喬陰買的【名山文考】），換一瓶梨花汾酒。
// 設計見 docs/martial_arts/龍安_三套武功.md。
// ------------------------------------------------------------------
int archaic_book(object ob)
{
    mapping req = ob->query("required/skill"), caps = ob->query("content");

    if( !function_exists("study_ob", ob) ) return 0;
    return (mapp(req) && !undefinedp(req["archaic attainment"]))
        || (mapp(caps) && !undefinedp(caps["archaic attainment"]));
}

int accept_archaic(object me, object ob)
{
    if( yh_busy(me) || aq_busy(me) ) return notify_fail(name() + "正忙著﹐沒空理你。\n");
    call_out("destruct_book", 1, ob);
    aq_start_lines(me, ({
        ({ "cyn", "$N一見是古書﹐連忙把書搶了過去。", 1 }),
        ({ "act", "看了兩頁說﹕明日與魏兄一同探討。", 1 }),
        ({ "act", "自嘲道﹕差點忘了你。酒給你﹐拿好。", 0 }),
        ({ "call", "give_pear_wine", 0 }),
    }));
    return 1;
}

void give_pear_wine(object me)
{
    object wine = new("/d/longan/npc/obj/pear_blossom_wine");

    message_vision(CYN "$N從櫃檯底下提出一瓶梨花汾酒交給$n。\n" NOR, this_object(), me);
    if( !wine->move(me) ) wine->move(environment());
}
