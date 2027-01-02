// /d/wutang/npc/yang_zlin.c — 五堂鎮 NPC：冷梅莊一代弟子 楊子陵（依五堂鎮設計表）。
// 追風劍任務（使用者定案，2027-01-01；docs/AREA_XUESHAN.md）：梅嵐武託話後，跟他說「追風劍」，
// 他叫你去河邊找釣魚的老伯。對話照舊站 es2tips〈青絲釣竿 + 追風劍 + 霹靂雷火彈〉。
// 冷梅莊劍士進階（使用者定案，2027-01-02）：古大叔託話後，跟他說「藥材」或「夫人」，
// 他說出雪山蛇膽與榮府歐陽總管。對話照舊站劍士任務紀錄。

#include <npc.h>
inherit F_FIGHTER;
#include "/d/sanyan/npc/star_quest.h"

#define TICK 2
#include "/d/npc/storm_chaser.h"
#include "/d/npc/lunmay_swordsman.h"

void create()
{
    seteuid(getuid());
    set_name("楊子陵", ({ "yang zlin", "yang", "zlin" }));
    set_race("human");
    set_class("fighter");
    set_level(45);
    set("title", "冷梅莊一代弟子");
    set("age", 30);
    set("long", @LONG
楊子陵在冷梅派第一代弟子中排行第四, 為梅影風某日出外於路上所遇到的棄嬰, 因機緣而入冷梅派, 目前劍術內功已略有小成, 一手真冷梅劍法在武林中也頗有微名。
LONG
    );
    // 約 5～7 tick 說一句（每 tick 16% 機率）。
    set("chat_chance", 15);
    set("chat_msg", ({
        "楊子陵負手而立，望著遠處的羿水，似乎在等什麼人。\n",
    }));
    set("custom_faction", "fighter.lunmay");   // 門派記號（docs/CUSTOM_NPC_SKILL.md）
    // 任務 NPC：不可被通靈之術附身（使用者指示，2026-12-21）。
    set("no_slave", 1);
    set_power("A");
    setup();
    carry_object("/d/wutang/npc/obj/black_sword")->wield();
    carry_object("/d/npc/obj/black_iron_dagger")->wield();
    carry_object("/d/npc/obj/silk_cloth")->wear();
    carry_object("/d/wutang/npc/obj/wolf_boots")->wear();
    carry_object("/d/wutang/npc/obj/woof_hat")->wear();
}

// 星光指環（岩心）任務（/d/sanyan/npc/star_quest.h）：第四站，台詞照舊站原句。
void relay_say(object who, string msg)
{
    if( !userp(who) || sc_busy(who) || is_fighting() ) return;
    if( sq_try(who, msg, SQ_WORDS, 3, 4, ({
        ({ "act", "仔細聽過後﹐回憶了一下說﹕數日前我確有見過這樣一位少女。", 1 }),
        ({ "act", "又說﹕不過﹐在下此行的目的並不是要替家師物色弟子。", 1 }),
        ({ "act", "繼續說﹕所以我請她去冷梅莊找梅嵐武﹐並請他引見。", 0 }),
    })) ) return;
    if( ls_stage(who) == 1 && ls_disciple(who) && (sc_has(msg, "藥材") || sc_has(msg, "夫人")) ) {
        ls_set_stage(who, 2);
        sc_start_lines(who, ({
            ({ "act", "聽過後，說道﹕師妹去雪山找尋蛇膽已有數日了。", 1 }),
            ({ "act", "又說﹕把蛇膽交給榮府的歐陽總管就可以了。", 1 }),
            ({ "act", "猶豫了一下，繼續說﹕不過，我前些天在水月村見到了蔚大俠。", 1 }),
            ({ "act", "稍有顧慮的說﹕他提到他師兄，也是師母的義兄，好像有另外一個方子。", 0 }),
        }));
        return;
    }
    if( sc_stage(who) != 3 || !sc_has(msg, "追風劍") ) return;
    sc_set_stage(who, 4);
    sc_start_lines(who, ({
        ({ "act", "鬆了口氣，說道﹕既然找到了，那就 ... 那就無所謂啦。", 1 }),
        ({ "act", "感激的說道﹕閣下真是幫了少莊主的大忙啊 ...", 1 }),
        ({ "act", "繼續說道﹕你去河邊找那個釣魚的老伯，提及在下的名字，他自會替在下報答你。", 0 }),
    }));
}
