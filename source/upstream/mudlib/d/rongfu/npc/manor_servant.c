// /d/rongfu/npc/manor_servant.c — 榮府 NPC：家丁，在前院跑腿（殺業練功的對象）。
// 區域文件見 docs/AREA_RONGFU.md；設計頁 rongfu/design/index.html（使用者確認，2027-01-02）。

#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("家丁", ({ "manor servant", "servant" }));
    set_race("human");
    set_class("commoner");
    set_level(10);
    set("gender", "male");
    set("age", 22);
    set("attitude", "peaceful");
    set("long", "一個穿著青布短打的家丁，手腳勤快，捧著東西在府裡來回奔走，見了客人便低頭讓到一旁。\n");
    set("chat_chance", 2);
    set("chat_msg", ({
        (: command, "emote 捧著一疊帳簿匆匆走過。" :),
    }));
    set_power("C");
    setup();
    carry_object(STOCK_ARMOR("cloth"))->wear();
}
