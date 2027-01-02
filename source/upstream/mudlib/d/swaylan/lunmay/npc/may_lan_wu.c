// /d/swaylan/lunmay/npc/may_lan_wu.c — 舊站 NPC：梅嵐武（May lan-wu）。
/*
LEGACY NPC. 名稱、英文 ID、敘述、年紀、性別、種族、裝備取自舊站畫面紀錄（DOCUMENTED，
docs/LEGACY_ROOM_NPC_COMPENDIUM.md）；職業、等級、強度、門派、行為依使用者提供的
「舊有 NPC 待製作清單」（2026-10-15）。尚未放入地圖。
舊站區域：冷梅莊、文國縣；房間：冷梅莊前院、清水鄉。
追風劍任務（使用者定案，2027-01-01；docs/AREA_XUESHAN.md）：收下雪山挖出的追風劍，
託你去跟楊子陵說劍找到了。對話照舊站 es2tips〈青絲釣竿 + 追風劍 + 霹靂雷火彈〉。
*/
inherit "/custom/legacy_npc/legacy_npc";
#include "/d/sanyan/npc/star_quest.h"

#define TICK 2
#include "/d/npc/storm_chaser.h"

#define STORM_SWORD "/d/xueshan/obj/storm_chasers_sword"

void create()
{
    seteuid(getuid());
    set_name("梅嵐武", ({ "may lan-wu", "may", "lan-wu", "lan", "wu", "lan wu" }));
    set("nickname", "追風劍");
    set_race("human");
    set_class("fighter");
    set_level(30);
    set("gender", "male");
    set("age", 25);
    set("long",
        "梅嵐武是冷梅莊莊主梅影風的長子，雖然只有二十多歲，但一手冷梅劍法已經\n"
        "盡得乃父真傳，江湖上的朋友送他一個外號叫做「追風劍」。梅嵐武相貌十分\n"
        "俊美，平常也頗為倜儻自喜，縣城裡不少姑娘都為他著迷，一聽說梅大公子進\n"
        "城，都會忍不住躲在樓上偷偷瞧上幾眼。\n");
    set("custom_faction", "fighter.lunmay");   // 冷梅莊（docs/martial_arts/門派武功對照表.md）
    // 任務 NPC：不可被通靈之術附身（使用者指示，2026-12-21）。
    set("no_slave", 1);
    set_power("B");
    setup();
    carry_object("/d/swaylan/lunmay/npc/obj/umber_robe")->wear();   // 繭綢長袍
    carry_object("/d/swaylan/lunmay/npc/obj/chain_shirt")->wear();   // 鎖鏈背心
    carry_object("/obj/area/obj/shortsword")->wield();   // 短劍
    carry_object("/obj/area/obj/longsword");   // 長劍
}

int accept_object(object who, object ob)
{
    if( base_name(ob) != STORM_SWORD ) return 0;
    if( sc_busy(who) || sc_stage(who) != 2 ) return 0;
    sc_set_stage(who, 3);
    call_out("drop_item", 1, ob);
    sc_start_lines(who, ({
        ({ "act", "臉一紅，不好意思的說道﹕原來是被她拿去了啊，這真是麻煩閣下了。", 1 }),
        ({ "act", "繼續說道﹕可否煩勞閣下去跟楊師兄說此劍已經找到了呢。", 1 }),
        ({ "act", "猶豫了一下，又說道﹕此事只有我、閣下和楊師兄三人知道，請千萬不要告訴家父。", 0 }),
    }));
    return 1;
}

void drop_item(object ob)
{
    if( objectp(ob) && environment(ob) == this_object() ) destruct(ob);
}

// 星光指環（岩心）任務（/d/sanyan/npc/star_quest.h）：第五站，台詞照舊站原句。
void relay_say(object who, string msg)
{
    if( is_fighting() ) return;
    sq_try(who, msg, SQ_WORDS, 4, 5, ({
        ({ "act", "聽後一愣﹐說﹕最近﹐淫賊應曉天常常在此出沒﹐難道 ...", 1 }),
        ({ "act", "接著說﹕前日我本可將他斬死劍下﹐豈料他越戰越勇﹐最後 ...", 1 }),
        ({ "emote", "轉過頭去﹐似乎不願再多說。", 0 }),
    }));
}
