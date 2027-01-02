// /d/rongfu/npc/li_xue_xing.c — 榮府 NPC：「折花手」麗雪行（舊站 Li xue xing），在後花園。
// 舊站身上：繡花旗袍、針織手套、束腰帶、繡花鞋（es2_pal 衣服／護手／腰帶／靴子表）。
// 武者 50 級、強度 A，ID 照舊站（使用者定案，2027-01-02；麗拼 li）。
// 區域文件見 docs/AREA_RONGFU.md；設計頁 rongfu/design/index.html（使用者確認，2027-01-02）。

#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("麗雪行", ({ "li xue xing", "li", "xue xing", "xue", "xing" }));
    set("nickname", "折花手");
    set_race("human");
    set_class("fighter");
    set_level(50);
    set("gender", "female");
    set("age", 24);
    set("attitude", "peaceful");
    set("long", "一個身穿大紅繡花旗袍的女子，眉目如畫，笑起來帶著幾分慵懶。她一雙手生得纖細白淨，指尖卻隱隱有一層薄繭，不像是只會拈花繡線的手。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 隨手摘下一朵花，在指間轉了兩轉，輕輕一捏便揉碎了。" :),
        (: command, "emote 倚著涼亭的欄杆，望著池裡的錦鯉出神。" :),
    }));
    set_power("A");
    setup();
    carry_object("/d/npc/obj/embroidery_dress")->wear();   // 繡花旗袍
    carry_object("/d/rongfu/npc/obj/embroidery_gloves")->wear();   // 針織手套
    carry_object("/d/npc/obj/girl_girth")->wear();   // 束腰帶
    carry_object("/d/rongfu/npc/obj/embroidery_boots")->wear();   // 繡花鞋
}
