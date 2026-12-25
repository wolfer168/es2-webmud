// /d/pingyang/npc/feng_tzu_yen.c — 平陽寨軍師 封子硯（軍議堂常駐）。
// 原是軍中參軍，沙盤是他捏的。書生，不主動攻擊。
// 玄天派（使用者指示，2026-12-22）：玄天心法、玄天劍訣由系統依門派配給；身法一流（閃避 200）；
// 交戰時輪流施展困天訣、破氣訣、凝精訣、隱神訣。綽號「瘋子燕」（燕與硯同音）。

#include <npc.h>
inherit F_FIGHTER;
inherit F_BANDIT;   // 土匪檔：殺死的軍人得到戰場功勳（不主動攻擊，見下方 attitude）
#include "/d/pingyang/war_npc.h"

void create()
{
    seteuid(getuid());
    set_name("封子硯", ({ "feng tzu-yen", "feng", "tzu-yen", "tzu", "yen", "tzu yen" }));
    set("title", "平陽寨軍師");
    set_race("human");
    set_class("scholar");
    set_level(60);
    set("gender", "male");
    set("age", 41);
    set("attitude", "peaceful");
    set("nickname", "瘋子燕");
    set("long", "封子硯一身洗得發白的青衫，袖口沾著幾點墨跡，平日說話不急不徐，待人文質彬彬，堂中那座沙盤便是他一把土一把土捏出來的。可別看他斯文，那年公孫一笑被棄在陣前，他單劍闖陣、來回穿殺，硬是把人背了出來。真動起手來，他出劍瘋得不要命，身法又快得像燕子掠水，同袍私底下都叫他「瘋子燕」。\n");
    set("custom_faction", "scholar.sky");   // 玄天派
    set_skill("dodge", 200);                // 身法一流
    map_skill("parry", "advance-sky sword"); // 玄天劍訣可以招架
    set("chat_chance_combat", 40);
    set("chat_msg_combat", ({
        (: command, "perform sword:hold" :),
        (: command, "perform sword:kee-break" :),
        (: command, "perform sword:gin-break" :),
        (: command, "perform sword:sen-break" :),
    }));
    set("chat_chance", 2);
    set("chat_msg", ({
        (: command, "emote 拈起一面小旗，在沙盤上挪了半寸，又輕輕插了回去。" :),
        (: command, "say 寨裡的弟兄當年替朝廷賣命，換來的是什麼？被人當成棄子，扔在陣前等死罷了。" :),
    }));
    set_power("A");
    PINGYANG_WAR_BOOST;
    setup();
    carry_object("/obj/area/obj/robe")->wear();
    carry_object("/obj/area/obj/longsword")->wield();
    carry_object("/obj/area/obj/pen");
}
