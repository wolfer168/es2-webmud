// /d/lingyun/npc/chang_zheng_xuan.c — 靈雲觀書庫：靈雲觀道士 張正弦（舊站 Zhang zheng xuan；張拼 chang）。
// 茅山步法：茅山弟子（茅山法術 6 以上、還沒學過）走進書庫，他請人幫忙整理書籍；說「好」之後
// 到書架前 organize 書籍（見 ../ly_library.c），摔一跤就學會茅山步法。第一句照舊站原句，
// 舊站第二句「( organize 書籍 )」是指令提示，遊戲文字不寫指令，改放在 look 書架。
// 追月流星劍、孤魂野鬼（符紙咒傘）的對話之後另做。
// 設計：專案設計頁 sanyan/design/index.html 六之一（使用者確認，2027-01-02）。

#include <npc.h>
#include <ansi.h>

inherit F_VILLAGER;

#define STEPS   "mao-shan steps"
#define ASKED   "lingyun/organize_asked"
#define TICK    2

void teach(object me);

int is_maoshan(object me)
{
    return member_array(me->query("custom_faction"),
        ({ "mao-shan.fog", "mao-shan.wind", "mao-shan.cloud" })) >= 0;
}

int knows_steps(object me)
{
    return me->query_skill(STEPS, 1) > 0 || me->query_learn(STEPS) > 0;
}

void create()
{
    seteuid(getuid());
    set_name("張正弦", ({ "chang zheng xuan", "chang", "zheng xuan", "zheng", "xuan" }));
    set("title", "靈雲觀道士");
    set_race("human");
    set_class("taoist");
    set_level(30);
    set("gender", "male");
    set("age", 52);
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("long", "張正弦是個五十來歲的道人，身形微胖，一張圓臉笑瞇瞇的，袖口沾著墨漬與灰塵。他整天埋在書庫裡翻揀舊書，嘴裡念念有詞，看上去不像法力高強的茅山道士，倒像是個迂腐的老帳房。\n");
    set("custom_faction", "mao-shan.cloud");
    set_skill("sword", 60);
    set_skill("dodge", 60);
    set_skill("parry", 60);
    set_power("B");
    setup();
    carry_object("/d/npc/obj/green_robe")->wear();
}

void greet(object me)
{
    if( !objectp(me) || environment(me) != environment() || is_fighting() ) return;
    if( !is_maoshan(me) ) {
        command("emote 抬頭看了你一眼﹐又低頭翻他的書﹐似乎沒把你放在心上。");
        return;
    }
    if( knows_steps(me) ) {
        message_vision("$N笑道﹕" HIG "書架多虧道友收拾過﹐貧道現在找書可省事多了。\n" NOR, this_object());
        return;
    }
    if( me->query_skill("mao-shan magic", 1) < 6 ) {
        message_vision("$N笑道﹕" HIG "道友的火候還淺﹐這些書搬上搬下也不輕鬆﹐過些日子再來幫貧道吧。\n" NOR, this_object());
        return;
    }
    me->set_temp(ASKED, 1);
    message_vision("$N笑瞇瞇的說道﹕" HIG "天下茅山是一家﹐這位道友是否可以幫貧道整理一下書籍啊﹖\n" NOR, this_object());
}

void init()
{
    ::init();
    if( userp(this_player()) ) call_out("greet", TICK, this_player());
}

void relay_say(object who, string msg)
{
    if( !userp(who) || !who->query_temp(ASKED) || knows_steps(who) ) return;
    if( strsrch(msg, "好") < 0 && strsrch(msg, "可以") < 0 && strsrch(msg, "沒問題") < 0 ) return;
    who->set_temp("lingyun/organize_ok", 1);
    call_out("say_ok", 1);
}

void say_ok() { command("say 你只要把書分類擺好就可以了。"); }

void accept_inquiry(object who, string key) { relay_say(who, key); }

/* 書庫 organize 書籍 摔一跤之後（../ly_library.c 呼叫）：說兩句，傳授茅山步法（基本學習點數，之後自己修練到練成）。 */
void after_fall(object me)
{
    if( !objectp(me) ) return;
    if( environment(me) == environment() ) {
        message_vision("$N撫掌笑道﹕" HIG "妙哉﹐這一跤摔得好﹐道友可看清自己是怎麼滾開的﹖\n" NOR, this_object());
        call_out("teach", TICK, me);
    } else
        teach(me);
}

void teach(object me)
{
    if( !objectp(me) || knows_steps(me) ) return;
    if( environment(me) == environment() )
        command("say 茅山步法就藏在這一絆一滾裡﹐貧道當年也是這麼摔出來的。");
    if( me->query_learn(STEPS) < me->skill_threshold(STEPS, 1) )
        me->improve_skill_exact(STEPS, me->skill_threshold(STEPS, 1) - me->query_learn(STEPS));
    me->delete_temp(ASKED);
    me->delete_temp("lingyun/organize_ok");
    tell_object(me, HIY "你學會了茅山步法。\n" NOR);
}
