// /d/xueshan/npc/lee_ying_xiao.c — 雪嶺村 NPC：鬼蝶 李影蕭（Li ying xiao → 姓氏照表拼 lee），肖麗穎的姐姐。
// 舊站只在雲羅絲衣、冷雪手護的持有人名單裡留下「鬼蝶 李影蕭」，沒有敘述與對話；
// 敘述、等級新寫，和妹妹同住雪山客棧（使用者定案，2027-01-01；docs/AREA_XUESHAN.md）。
// 身上的雪白手套是新做的（使用者定案：行動力 10、守勢等級 25、防禦力 10）。

#include <npc.h>
#include <ansi.h>

inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("李影蕭", ({ "lee ying xiao", "lee", "ying xiao", "ying", "xiao" }));
    set("nickname", "鬼蝶");
    set_race("human");
    set_class("alchemist");
    set_level(30);
    set("gender", "female");
    set("age", 27);
    set("long", "一個身穿白衣的女子，眉目清冷，容貌竟不在妹妹之下，只是神情鬱鬱，獨自倚窗望著遠處的雪峰，彷彿心事全壓在那一片白茫茫裡。\n");
    set("chat_chance", 2);
    set("chat_msg", ({
        (: command, "emote 望著窗外的雪峰出神，良久才輕輕嘆了一口氣。" :),
        (: command, "emote 低頭看著手上的雪白手套，指尖在腕口的蝶紋上輕輕撫過。" :),
    }));
    set_skill("unarmed", 100);
    set_skill("dodge", 100);
    set_skill("parry", 100);
    set_power("A");
    setup();
    carry_object(__DIR__"obj/cloudy_silk_cloth")->wear();   // 雲羅絲衣
    carry_object(__DIR__"obj/snow_white_gloves")->wear();   // 雪白手套
}
