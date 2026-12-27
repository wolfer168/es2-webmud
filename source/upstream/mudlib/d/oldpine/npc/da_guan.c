// /d/oldpine/npc/da_guan.c — 老松林 NPC：彤雲寺住持 大觀和尚（依老松林設計表）。
// 2026-12-27 長生禪法學法任務（三選二，見 /d/npc/bonze_adv.h）：修為夠的人進大雄寶殿就開口；
//   答應後在玩家眉心點一記，玩家靠它在蘆葦叢認路（/d/oldpine/reeds_mark.h），
//   找到小沙彌了塵（/d/oldpine/npc/liao_chen.c）護送回寺，回來點化。

#include <npc.h>
#include <ansi.h>


inherit F_FIGHTER;
inherit F_VENDOR;

#define TICK    2

#include "/d/npc/bonze_adv.h"

int longevity_greet(object me);

void init()
{
    ::init();
    add_action("do_vendor_list", "list");
    if( userp(this_player()) && !objectp(adv_talking) ) longevity_greet(this_player());
}

void create()
{
    seteuid(getuid());
    set_name("大觀和尚", ({ "abbot da-guan", "abbot", "da-guan", "da", "guan", "da guan" }));
    set_race("human");
    set_class("monk");
    set_level(30);
    set("title", "彤雲寺住持");
    set("age", 60);
    // 任務 NPC：不可被通靈之術附身（使用者指示，2026-12-21）。
    set("no_slave", 1);
    set("long", @LONG
大觀和尚是彤雲寺的住持，到南方雲遊七年，幾天前才剛回來。
LONG
    );
    // 販售佛經（使用者指定，2026-10-16）。數字是庫存份數。
    set("merchandise", ([
        "/obj/books/book_of_buddhology" : 10,      // 【般若波羅密多心經】
        "/obj/books/book_of_life" : 10,            // 【無量壽經】
        "/obj/books/book_of_mercy" : 10,           // 【大悲咒】
        "/obj/books/book_of_afterlife" : 10,       // 【往生經】
    ]));
    set_power("A");
    setup();
    carry_object("/d/oldpine/npc/obj/wither_zenstaff")->wield();
    carry_object("/d/oldpine/npc/obj/animitta_kasaya")->wear();
    carry_object("/d/npc/obj/psakaml")->wear();
}

// ------------------------------------------------------------------
// 長生禪法學法任務（三選二，使用者定案，2026-12-27）
// 進度 bonze_adv/longevity_magic：1 去蘆葦叢找了塵、-1 學成。
// ------------------------------------------------------------------
#define ADV_SKILL   "longevity magic"

int longevity_greet(object me)
{
    switch( adv_stage(me, ADV_SKILL) ) {
    case 0:
        if( !adv_ready(me, ADV_SKILL) ) return 0;
        adv_start_lines(me, ({
            ({ "cyn", "$N呵呵一笑﹐把手裡的念珠往腕上一套。", 1 }),
            ({ "say", "好﹐好﹐這一身修為沒白坐。", 1 }),
            ({ "say", "老衲在南邊走了七年﹐撿回一門長生禪法﹐正愁沒人可傳。", 1 }),
            ({ "say", "這樣吧﹐你我有緣﹐只要幫老衲辦成一件事﹐這門禪法就傳給你。", 0 }),
        }));
        me->set_temp("bonze_adv/asked", ADV_SKILL);
        return 1;
    case 1:
        if( objectp(me->query_temp("bonze_adv/liao_chen")) ) return 0;   // 帶著了塵回來，由了塵通報
        adv_start_lines(me, ({ ({ "say", "了塵還在蘆葦叢裡﹐眉心那一記會替你指路﹐去吧。", 0 }) }));
        return 1;
    }
    return 0;
}

void relay_say(object who, string msg)
{
    if( who->query_temp("bonze_adv/asked") != ADV_SKILL || adv_stage(who, ADV_SKILL) != 0 ) return;
    if( !adv_yes(msg) || objectp(adv_talking) ) return;
    who->delete_temp("bonze_adv/asked");
    adv_set_stage(who, ADV_SKILL, 1);
    adv_start_lines(who, ({
        ({ "cyn", "$N伸出兩根手指﹐在$n眉心輕輕一按。", 1 }),
        ({ "say", "疼不疼﹖不疼就好。", 1 }),
        ({ "say", "寺裡的小沙彌了塵進蘆葦叢採蘆根﹐到這會兒還沒回來。", 1 }),
        ({ "say", "那蘆葦叢可不好走﹐老衲在你身上點了一記﹐替你指路。", 1 }),
        ({ "say", "去幫我把他帶回來吧。", 0 }),
    }));
}

/* 了塵跟著玩家進了大雄寶殿（/d/oldpine/npc/liao_chen.c 呼叫）。 */
void liao_chen_back(object me, object boy)
{
    if( adv_stage(me, ADV_SKILL) != 1 ) return;
    adv_start_lines(me, ({
        ({ "cyn", "$N見了塵一瘸一拐地跟著$n進了殿﹐長長吁了一口氣。", 1 }),
        ({ "cyn", "$N在了塵光溜溜的腦袋上拍了兩下﹐轉頭看著$n﹐眉開眼笑。", 1 }),
        ({ "say", "好﹐好﹐一根頭髮也沒多﹐哈哈哈。", 1 }),
        ({ "say", "說好的事老衲不賴帳﹐坐下吧。", 1 }),
        ({ "cyn", "$N盤膝坐上蒲團﹐把長生禪法的心訣一句一句說給$n聽。", 1 }),
        ({ "call", "finish_longevity", 0 }),
    }));
}

void finish_longevity(object me)
{
    object boy = me->query_temp("bonze_adv/liao_chen");

    adv_teach(me, ADV_SKILL);
    me->delete_temp("bonze_adv/liao_chen");
    if( objectp(boy) ) boy->go_rest();
}
