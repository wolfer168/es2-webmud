// /d/luocheng/npc/old_huang.c — 羅城 NPC：賣藥老人（Old man，舊站人物，人稱老黃），在黃記藥鋪（d/luocheng/herb_shop.c）。
// 賣烏龍丸、龍涎草、山豬果、野山蔘（舊站羅城藥鋪的貨；烏龍丸是羅城自己做的，2026-12-29）。
// 雍和任務：霜兒是他的孫女；照舊站順序回「霜兒」「雍和」（共用流程 yonghe_quest.h）。區域文件見 docs/AREA_LUOCHENG.md。

#include <npc.h>
inherit F_VILLAGER;
inherit F_VENDOR;

#define TICK    2
#include "/d/luocheng/npc/yonghe_quest.h"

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
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("long", "一個鬚髮全白的老人﹐街坊都叫他老黃。背駝得厲害﹐一雙眼睛卻還亮﹐抓藥時手一伸就摸對了抽屜。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 拉開一格百子櫃﹐聞了聞裡頭的藥草﹐又推了回去。" :),
        (: command, "say 人都走光了﹐藥還是得有人顧著。" :),
        (: command, "emote 拿雞毛撢子輕輕撢著那幅神農試草圖。" :),
        (: command, "say 瘟疫？哼 ... 老夫抓了一輩子藥﹐沒見過那樣的瘟疫。" :),
    }));
    set("merchandise", ([
        "/d/luocheng/npc/obj/oolong_pill" : 50,   // 一次賣 50 顆（使用者指示，2026-12-29）
        "/obj/medication/dragon_saliva" : 20,
        "/obj/medication/boar_berry" : 40,
        "/obj/medication/wild_ginseng" : 10,
    ]));
    set_power("C");
    setup();
}

// ------------------------------------------------------------------
// 雍和任務（使用者確認，2026-12-30）
// ------------------------------------------------------------------
void relay_say(object who, string msg)
{
    int st;

    if( !userp(who) || yh_busy(who) ) return;
    st = yh_stage(who);
    if( yh_has(msg, "霜兒") ) {
        if( st < 1 ) {
            yh_start_lines(who, ({ ({ "say", "這名字 ... 你別在老夫面前提。", 0 }) }));
            return;
        }
        if( st > 1 ) return;
        yh_set_stage(who, 2);
        yh_start_lines(who, ({
            ({ "act", "手一抖﹐一把藥材撒了滿櫃檯﹕你 ... 你在哪兒見著她的﹖", 1 }),
            ({ "cyn", "$N扶著櫃檯站了好一會兒﹐才慢慢坐了下來。", 1 }),
            ({ "say", "霜兒是老夫的孫女﹐那年才七歲。", 1 }),
            ({ "say", "那年死的人臉色青黑﹐嘴唇發紫﹐像是中了毒。", 1 }),
            ({ "say", "老夫驗了幾十具屍首﹐一點毒也驗不出來。", 1 }),
            ({ "say", "私塾那個書生來看過一回﹐只說了兩個字﹐雍和。", 0 }),
        }));
        return;
    }
    if( yh_has(msg, "雍和") ) {
        switch( st ) {
        case 2:
            yh_set_stage(who, 3);
            yh_start_lines(who, ({
                ({ "say", "老夫只會抓藥﹐這些妖啊怪的﹐不懂。", 1 }),
                ({ "say", "那書生成天在客棧喝酒﹐掌櫃跟他熟﹐你去問問吧。", 0 }),
            }));
            return;
        case 4:
            yh_set_stage(who, 5);
            yh_start_lines(who, ({
                ({ "cyn", "$N想了一會兒﹐拉開最底下一格抽屜﹐抽出一張發黃的紙。", 1 }),
                ({ "say", "是有這麼一張﹐上頭只寫了三個字﹐火靈丹。", 1 }),
                ({ "say", "老夫抓了一輩子藥﹐沒見過這一味。", 1 }),
                ({ "say", "那書生說他知道上哪兒找﹐後來封了城﹐就再沒見過他。", 0 }),
            }));
            return;
        case 0: case 1:
            yh_start_lines(who, ({ ({ "say", "什麼雍和﹖客官要抓藥就說﹐不抓就請吧。", 0 }) }));
            return;
        }
    }
}
