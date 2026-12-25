// /d/wele/npc/peddler.c — 白象寺 NPC：行腳商人（新做，使用者確認人物名單，2026-12-24）。
// 在十里長亭歇腳的小販，賣乾糧、火摺子、金創藥（金創藥是「怒目低眉」任務救白鹿要用的）。
// 區域文件見 docs/AREA_WELE.md。

#include <npc.h>
inherit F_VILLAGER;
inherit F_VENDOR;

void init()
{
    ::init();
    add_action("do_vendor_list", "list");
}

void create()
{
    seteuid(getuid());
    set_name("行腳商人", ({ "peddler" }));
    set_race("human");
    set_class("commoner");
    set_level(10);
    set("gender", "male");
    set("age", 40);
    set("attitude", "peaceful");
    set("long", "一個挑著擔子走南闖北的小販，擔子兩頭的竹簍裡塞滿了乾糧、火摺子和成包的草藥，一張嘴從坐下就沒停過。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "say 往南再走一段就是兆隱縣城﹐客官要上白象寺進香﹐乾糧可得帶足了。" :),
        (: command, "say 白象寺那些大和尚個個練過功夫﹐聽說寺底下還有一條銅人巷﹐闖得過的沒幾個。" :),
        (: command, "emote 捶了捶肩膀﹐把擔子往亭柱邊挪了挪。" :),
    }));
    set("merchandise", ([
        "/obj/food/ricedough" : 30,
        "/d/wele/npc/obj/fire_stick" : 20,
        "/d/wele/npc/obj/salve" : 20,
    ]));
    set_power("C");
    setup();
    carry_object("/d/npc/obj/coarse_cloth")->wear();
}
