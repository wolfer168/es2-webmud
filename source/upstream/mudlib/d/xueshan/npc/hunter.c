// /d/xueshan/npc/hunter.c — 雪嶺村 NPC：獵戶（Hunter），在獵戶人家。傳授解牲技巧。
// 任務（使用者定案，2027-01-01；docs/AREA_XUESHAN.md「解牲技巧」）：
//   1. 拿肉塊（/d/npc/obj/meat）給他 → 他嫌這肉處理得不像樣、還有怪味，叫你自己去打野獸帶回來
//      （玩家記 butchery_quest = 1）。
//   2. 任務中親手打死野獸，有 5% 機會另外掉一具「獵物的屍體」（/d/obj/prey_corpse，見 adm/daemons/chard.c）。
//   3. 把獵物的屍體交給他 → 收 10 兩銀子，一邊支解一邊講三句訣竅 → 有「悟性」% 的機會學會
//      解牲技巧（生活技能，從 0 級開始）；沒學會就再去打一頭、再聽一遍。
// 設計：專案設計頁 snowmt/design/index.html；區域文件 docs/AREA_XUESHAN.md（使用者定案，2027-01-01）。
#include <npc.h>

inherit F_VILLAGER;

#define TICK 2
#include "/d/npc/storm_chaser.h"   // 借用一段段說話的共用寫法（sc_start_lines）

#define QUEST   "butchery_quest"
#define MEAT    "/d/npc/obj/meat"
#define FEE     1000    // 10 兩銀子

void create()
{
    seteuid(getuid());
    set_name("獵戶", ({ "hunter" }));
    set_race("human");
    set_class("commoner");
    set_level(20);
    set("gender", "male");
    set("age", 52);
    set("attitude", "peaceful");
    set("long", "一個滿臉風霜的老獵戶，腰間掛著一柄磨得發亮的剝皮刀，粗糙的手掌上滿是刀口留下的舊疤，一輩子靠這片雪嶺過活。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 拿一塊油石慢慢磨著剝皮刀，刀口映著火光一閃一閃。" :),
        (: command, "say 打得到獵物不算本事，收拾得乾淨才賣得上價。" :),
        (: command, "emote 把一張硝好的獸皮攤在膝上，一根根拔去殘毛。" :),
    }));
    // 任務 NPC：不可被通靈之術附身（使用者指示，2026-12-21）。
    set("no_slave", 1);
    set_skill("unarmed", 60);
    set_skill("dodge", 60);
    set_power("B");
    setup();
    carry_money("silver", 5);
}

private int learned(object who) { return !undefinedp(who->query_skills()["butchery"]); }

int accept_object(object who, object ob)
{
    if( sc_busy(who) ) {
        command("say 等等，俺這兒還忙著呢。");
        return 0;
    }
    if( base_name(ob) == MEAT ) {
        if( learned(who) ) {
            command("say 你的手藝俺瞧過了，用不著再拿這個來。");
            return 0;
        }
        call_out("drop_item", 1, ob);
        sc_start_lines(who, ({
            ({ "say", "這是拿來給俺的？", 1 }),
            ({ "cyn", "$N接過肉塊翻來覆去看了看﹐眉頭越皺越緊。", 1 }),
            ({ "act", "一臉嫌棄地說﹕哪有這樣處理獵物的？筋沒挑、骨頭也沒剔乾淨。", 1 }),
            ({ "act", "湊近聞了聞﹕這肉的顏色不對，聞著還有股怪味。", 1 }),
            ({ "cyn", "$N把肉塊往門外一扔。", 1 }),
            ({ "say", "你真想學，就自己去打一頭野獸，趁新鮮扛回來給俺瞧瞧。", 0 }),
            ({ "call", "start_quest", 0 }),
        }));
        return 1;
    }
    if( ob->query("butchery_prey") ) {
        if( who->query(QUEST) != 1 || learned(who) ) {
            command("say 這獵物是你打的？留著自個兒收拾吧。");
            return 0;
        }
        if( !who->can_afford(FEE) ) {
            command("say 光扛頭獵物來就想學手藝？俺不白教，十兩銀子，湊齊了再來。");
            return 0;
        }
        who->pay_money(FEE);
        call_out("drop_item", 1, ob);
        // 付錢的訊息排在「你交給獵戶一具獵物的屍體」之後（give 指令在收下後才顯示交出的訊息）。
        sc_start_lines(who, ({
            ({ "act", "瞧了瞧獵物，又瞧了瞧你﹕光扛頭獵物來就想學手藝？", 1 }),
            ({ "say", "十兩銀子，俺不白教。收拾下來的肉，也得歸俺。", 1 }),
            ({ "cyn", "$n付給$N十兩銀子。", 1 }),
            ({ "act", "把獵物往案上一擱﹕看仔細了，俺只講一遍。", 1 }),
            ({ "act", "一刀劃開獵物的喉頭﹕頭一件事是放血，血放乾淨了肉才不腥。", 1 }),
            ({ "act", "順著肚腹剖開獸皮﹕刀要貼著皮底下走，皮才剝得完整。", 1 }),
            ({ "act", "把筋骨一節節卸開﹕關節都有縫，刀往縫裡送，用不著蠻力。", 1 }),
            ({ "call", "teach", 0 }),
        }));
        return 1;
    }
    return 0;
}

void drop_item(object ob)
{
    if( objectp(ob) && environment(ob) == this_object() ) destruct(ob);
}

void start_quest(object who)
{
    if( objectp(who) && !learned(who) ) who->set(QUEST, 1);
}

void teach(object who)
{
    if( !sc_here(who) ) return;
    if( random(100) < who->query_attr("int") ) {
        who->improve_skill_exact("butchery", 1);
        who->delete(QUEST);
        message_vision(CYN "$n看著$N的手法﹐心裡漸漸有了譜。\n" NOR, this_object(), who);
        command("say 學得挺快。往後打了野獸，自己收拾就行了。");
        message_vision(CYN "$N把剔好的獸肉一塊塊掛上牆頭的鐵鉤。\n" NOR, this_object());
        tell_object(who, HIY "你學會了解牲技巧。\n" NOR);
    } else {
        command("emote 瞧了瞧你，搖了搖頭。");
        command("say 看你這副模樣，八成沒看懂。再去打一頭來，俺再教你一遍。");
        message_vision(CYN "$N把剔好的獸肉一塊塊掛上牆頭的鐵鉤。\n" NOR, this_object());
    }
}
