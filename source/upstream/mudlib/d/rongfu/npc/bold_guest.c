// /d/rongfu/npc/bold_guest.c — 榮府 NPC：江湖豪客，持帖來英雄樓作客的江湖人。
// 區域文件見 docs/AREA_RONGFU.md；設計頁 rongfu/design/index.html（使用者確認，2027-01-02）。

#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("江湖豪客", ({ "bold guest", "guest" }));
    set_race("human");
    set_class("fighter");
    set_level(30);
    set("gender", "male");
    set("age", 35);
    set("attitude", "peaceful");
    set("long", "一個滿臉虯髯的江湖漢子，衣襟敞著，腰間插著一把短刀，正大口喝酒、大塊吃肉。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 一拍桌子，哈哈大笑起來。" :),
        (: command, "say 榮老爺子好大的手面，這一桌酒菜怕不值幾十兩銀子。" :),
    }));
    set_power("C");
    setup();
    carry_object(STOCK_WEAPON("dagger"))->wield();
    carry_object(STOCK_ARMOR("cloth"))->wear();
}
