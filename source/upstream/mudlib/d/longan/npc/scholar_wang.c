// /d/longan/npc/scholar_wang.c — 龍安 NPC：王秀才（舊站人物）。酒店主人，賣酒；原是羅城私塾的王老師，瘟疫後搬來龍安。雍和任務（火靈丹）等雍和一起做。
// 區域文件見 docs/AREA_LONGAN.md。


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
    set_name("王秀才", ({ "scholar wang", "scholar", "wang" }));
    set_race("human");
    set_class("scholar");
    set_level(20);
    set("gender", "male");
    set("age", 52);
    set("attitude", "peaceful");
    set("long", "一個瘦長的中年書生，青布長衫洗得發白，袖口沾著酒漬。說是開酒店，櫃上卻堆著幾疊翻爛了的舊書，他自己倒比客人喝得還多。\n");
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 捧著一本舊書搖頭晃腦地唸了兩句，又端起酒碗喝了一口。" :),
        (: command, "say 小店只賣酒，不賣菜。缸裡的白酒，客倌儘管自己舀。" :),
        (: command, "say 魏兄說今晚要來論書，這酒可得先留一罈。" :),
        (: command, "emote 望著門外出了一會兒神，低聲嘆道：羅城 ... 唉 ..." :),
    }));
    set("merchandise", ([
        "/d/npc/obj/white_wine" : 30,
        "/d/npc/obj/sweet_chrysanthemum_wine" : 30,
        "/d/longan/npc/obj/wujiapi_wine" : 30,
    ]));
    set_power("C");
    setup();
}
