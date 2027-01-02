// /d/rongfu/npc/ou_yang_zhong.c — 榮府 NPC：總管 歐陽鐘（舊站 Ou yang zhong），在丹房煉藥。
// 舊站任務（之後另做）：冷梅莊劍士的蛇膽煉九轉冰心丹、趙欽差與錢富貴的岩心、藥杵換俠客帖。
// 區域文件見 docs/AREA_RONGFU.md；設計頁 rongfu/design/index.html（使用者確認，2027-01-02）。

#include <npc.h>
inherit F_VILLAGER;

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
