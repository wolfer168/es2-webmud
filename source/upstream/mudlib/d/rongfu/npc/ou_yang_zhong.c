// /d/rongfu/npc/ou_yang_zhong.c — 榮府 NPC：總管 歐陽鐘（舊站 Ou yang zhong），在丹房煉藥。
// 冷梅莊劍士進階（使用者定案，2027-01-02；docs/martial_arts/冷梅莊_劍士進階.md）：收蛇膽、收五十兩黃金，
// 給九轉冰心丹。對話照舊站劍士任務紀錄。
// 舊站任務（之後另做）：趙欽差與錢富貴的岩心、藥杵換天神回夢丹。
// 區域文件見 docs/AREA_RONGFU.md；設計頁 rongfu/design/index.html（使用者確認，2027-01-02）。

#include <npc.h>
inherit F_VILLAGER;

#define TICK 2
#include "/d/npc/storm_chaser.h"
#include "/d/npc/lunmay_swordsman.h"
#define LS_PILL "/d/rongfu/npc/obj/ice_heart_pill"

#define PRICE   500000      // 五十兩黃金（錢的 value() 以文計）

void create()
{
    seteuid(getuid());
    set_name("歐陽鐘", ({ "ou-yang zhong", "ou-yang", "ou yang", "zhong" }));
    set("title", "榮府總管");
    set_race("human");
    set_class("commoner");
    set_level(20);
    set("gender", "male");
    set("age", 52);
    set("attitude", "peaceful");
    set("long", "一個瘦小精明的中年人，留著兩撇鼠鬚，衣袖上沾著點點藥漬。他一邊盯著丹爐的火候，一邊撥著算盤，嘴裡念念有詞，似乎總有忙不完的事。\n");
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 掀開丹爐的蓋子看了一眼，又趕緊蓋上。" :),
        (: command, "say 火候差一分，這一爐就白費了。" :),
        (: command, "emote 撥了幾下算盤，皺著眉頭嘀咕了幾句。" :),
    }));
    set_power("C");
    setup();
    carry_object(STOCK_ARMOR("cloth"))->wear();
}

// ------------------------------------------------------------------
// 冷梅莊劍士：蛇膽煉九轉冰心丹
// ------------------------------------------------------------------

int accept_object(object who, object ob)
{
    if( !userp(who) ) return 0;

    if( ob->query("liuh_ken_gall") ) {     // 雪山千年白蟒的蛇膽（d/xueshan/npc/obj/python_gall）
        // 楊子陵說過之後（2），或丹藥弄丟了再來（4 且身上沒有丹）。
        if( !ls_disciple(who) || !(ls_stage(who) == 2 || ls_stage(who) == 4 && !present("ice heart pill", who)) ) {
            message_vision("$N瞄了一眼﹐擺擺手說﹕" HIG "這玩意兒我這裡用不著，你拿回去吧。\n" NOR, this_object());
            return 0;
        }
        if( sc_busy(who) ) return 0;
        ls_set_stage(who, 3);
        call_out("drop_item", 1, ob);
        sc_start_lines(who, ({
            ({ "act", "說道﹕嗯，其他材料費外加手工費還要五十兩黃金。", 1 }),
            ({ "act", "不耐煩的說﹕一手交錢一手交藥，快拿來吧，我還有其他事要忙。", 0 }),
        }));
        return 1;
    }

    if( ob->query("money_id") && ls_stage(who) == 3 && ls_disciple(who) ) {
        if( ob->value() < PRICE ) {
            message_vision("$N把算盤一撥﹐頭也不抬的說﹕" HIG "五十兩黃金，少一分都不成。\n" NOR, this_object());
            return 0;
        }
        if( sc_busy(who) ) return 0;
        ls_set_stage(who, 4);
        sc_start_lines(who, ({ ({ "act", "說道﹕嗯，拿去吧，應該夠用半年左右了。", 0 }) }));
        call_out("give_pill", 2, who);     // 錢已收下：人走開了也照樣把丹交到他身上
        return 1;
    }
    return 0;
}

void give_pill(object who)
{
    if( !objectp(who) ) return;
    if( environment(who) == environment() )
        message_vision(CYN "$N交給$n一粒九轉冰心丹。\n" NOR, this_object(), who);
    else tell_object(who, CYN "歐陽鐘差人送來一粒九轉冰心丹。\n" NOR);
    ls_hand_over(who, LS_PILL);
}

void drop_item(object ob)
{
    if( objectp(ob) && environment(ob) == this_object() ) destruct(ob);
}
