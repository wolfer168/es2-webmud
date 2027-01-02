// /d/lee/npc/lee_yong.c
// NEW（李家村復原版新增角色，非原始 ES2 資料，由專案成員指定人設，取代原本的通用「獵戶」佔位角色）

#include <npc.h>
inherit F_VILLAGER;
#include "/d/sanyan/npc/star_quest.h"

void create()
{
    set_name("李勇", ({ "lee yong", "lee", "yong" }));
    set_race("human");
    set_class("fighter");
    set_level(15);
    set_skill("pike", 30);
    set("age", 20);
    set("long", @LONG
李勇是村子裡惟一的獵戶，雖然沒學過甚麼武功，天生的神力卻讓他足以打敗
普通好手，從他家裡滿屋子的獸皮你就能了解他的實力。
LONG
    );
    set_power("B");
    set("no_slave", 1);   // 星光指環任務人物，茅山通靈之術附不上（CLAUDE.md）
    setup();
    carry_object("/d/lee/npc/obj/leather_boots")->wear();
    carry_object("/d/npc/obj/tight_cloth")->wear();
    carry_object("/d/lee/npc/obj/hunter_pike")->wield();
}

// 星光指環（岩心）任務（/d/sanyan/npc/star_quest.h）：第十站：開價五十兩黃金替小桃贖身，收到才說岩心在哪（舊站原句，「迷霧森林」改三煙谷）。
mixed *sq_price()
{
    return ({
        ({ "act", "說道﹕俺不知道那個女娃子在哪﹐要是俺知道一定告訴你。", 1 }),
        ({ "act", "繼續說道﹕不過俺倒是知道哪裡能找到岩心﹐可俺不能白告訴你。", 1 }),
        ({ "act", "猶豫了一下﹐狠狠心說道﹕你得給俺五十兩黃金替小桃贖身﹐俺才能告訴你﹗", 0 }),
    });
}

mixed *sq_where()
{
    return ({
        ({ "act", "繼續說道﹕俺之前去三煙谷打獵見過個叫岩獸大傢伙﹐岩心就是那畜生的心臟。", 1 }),
        ({ "act", "忽然一拍腦袋﹐說道﹕瞧俺這記性﹐前些日子還跟那女娃子說過那附近有間廢棄驛館 ...", 1 }),
        ({ "act", "又說道﹕俺覺得﹐她找不到岩獸可能會在那一帶休息。", 1 }),
        ({ "act", "連忙說道﹕你把岩心給她﹐她也就回來啦。", 0 }),
    });
}

void relay_say(object who, string msg)
{
    if( is_fighting() ) return;
    if( userp(who) && sq_step(who) == 13 && sq_has(msg, ({ "岩心" }) + SQ_WORDS) ) {
        if( !sq_busy(who) && sq_talking != who ) sq_start(who, sq_where());
        return;
    }
    sq_try(who, msg, ({ "岩心", "聶晟" }) + SQ_WORDS, 11, 12, sq_price());
}

int accept_object(object who, object ob)
{
    if( !userp(who) || ob->query("money_id") != "gold" || sq_step(who) != 12 ) return 0;
    if( ob->query_amount() < 50 )
        return notify_fail(name() + "搖搖頭說道﹕這點錢不夠替小桃贖身。\n");
    if( sq_busy(who) ) return notify_fail(name() + "正忙著﹐沒空理你。\n");
    sq_set(who, 13);
    call_out("sq_take", 1, ob);
    sq_start(who, ({
        ({ "act", "看到這麼多錢嚇了一跳﹐結結巴巴的說﹕俺也不是貪財﹐俺也是沒辦法了。", 1 }),
    }) + sq_where());
    return 1;
}

void sq_take(object ob)
{
    if( objectp(ob) && environment(ob) == this_object() ) destruct(ob);
}
