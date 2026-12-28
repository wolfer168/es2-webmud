// /d/luocheng/npc/old_huang.c — 羅城 NPC：賣藥老人（Old man，舊站人物，人稱老黃），在黃記藥鋪（d/luocheng/herb_shop.c）。
// 賣龍涎草、山豬果、野山蔘（舊站還有烏龍丸，遊戲裡沒有這樣藥）。
// 舊站雍和任務的談話對象之一；雍和任務等龍安做好再一起做。區域文件見 docs/AREA_LUOCHENG.md。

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
    set_name("賣藥老人", ({ "old man", "man" }));
    set_race("human");
    set_class("commoner");
    set_level(8);
    set("gender", "male");
    set("age", 71);
    set("long", "一個鬚髮全白的老人﹐街坊都叫他老黃。背駝得厲害﹐一雙眼睛卻還亮﹐抓藥時手一伸就摸對了抽屜。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 拉開一格百子櫃﹐聞了聞裡頭的藥草﹐又推了回去。" :),
        (: command, "say 人都走光了﹐藥還是得有人顧著。" :),
        (: command, "emote 拿雞毛撢子輕輕撢著那幅神農試草圖。" :),
        (: command, "say 瘟疫？哼 ... 老夫抓了一輩子藥﹐沒見過那樣的瘟疫。" :),
    }));
    set("merchandise", ([
        "/obj/medication/dragon_saliva" : 20,
        "/obj/medication/boar_berry" : 40,
        "/obj/medication/wild_ginseng" : 10,
    ]));
    set_power("C");
    setup();
}
