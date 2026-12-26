// /d/swaylan/temple/npc/abbot.c — 寶蓮寺 NPC：住持 無想禪師（依水嵐縣設計表）。
// 販售四本經書與迷羅香（十五兩銀子，2026-12-26 上架）。
// 2026-12-26 成為寶蓮寺（bonze.kind）的師父，設計見 docs/martial_arts/寶蓮寺_門派設計.md：
// - 拜師：平民（拜師當下成為和尚）或還沒有門派的和尚；男女都收；
//   不收刑天、夜叉、阿修羅、厭火、黑齒、釘靈（使用者定案，2026-12-26）。
// - 傳授善想禪法、大日金剛杖法與入門的基本技能；善想禪要靠打坐自然領會，不必傳授。
// - 見到醉酒的弟子會嘆氣告誡（寶蓮寺比照白象寺禁酒）。

#include <npc.h>
#include <ansi.h>
inherit F_FIGHTER;
inherit F_VENDOR;

#define FACTION "bonze.kind"
#define TICK    2

string *SKILLS = ({ "kindness magic", "vajra staff", "magic", "twohanded staff", "parry" });
string *NO_RACE = ({ "headless", "yaksa", "ashura", "yenhold", "blackteeth", "dingling" });

object talking;     // 正在跟誰說話（說完前不理別人）

void create()
{
    seteuid(getuid());
    set_name("無想禪師", ({ "wu xiang abbot", "wu xiang", "wu", "xiang", "abbot" }));
    set("title", "寶蓮寺住持");
    set_race("human");
    set_class("monk");
    set_level(65);
    set("gender", "female");
    set("age", 65);
    set("long", @LONG
一位年約六旬的老尼，面容慈祥莊嚴，一雙眼睛溫和明淨，彷彿能看進人的心底。她在寶蓮寺修行多年，一心向佛，說起話來輕聲細語，卻自有一股教人肅然起敬的氣度。你可以用 list 看寺裡結緣的經書與香，用 buy 請購。
LONG
    );
    set("custom_faction", FACTION);
    // 門派師父：不可被通靈之術附身（使用者指示，2026-12-21）。
    set("no_slave", 1);
    set_skill("unarmed", 130);
    set_skill("dodge", 130);
    set_skill("parry", 130);
    set_skill("staff", 130);
    set_skill("twohanded staff", 200);
    set_skill("vajra staff", 200);
    set_skill("magic", 200);
    set_skill("kindness magic", 200);
    set_skill("absorption", 200);
    map_skill("twohanded staff", "vajra staff");
    map_skill("parry", "vajra staff");
    map_skill("magic", "kindness magic");
    // merchandise 的數字是庫存份數，價錢是各物品自己的 value（四本經書各五兩銀子）。
    set("merchandise", ([
        "/obj/books/book_of_almsdeed_story" : 20,   // 【法華經】
        "/obj/books/book_of_mercy" : 20,            // 【大悲咒】
        "/obj/books/book_of_afterlife" : 20,        // 【往生經】
        "/obj/books/book_of_buddha" : 20,           // 【佛名經】
        "/d/swaylan/temple/npc/obj/incense" : 50,   // 迷羅香（十五兩，2026-12-26）
    ]));
    set_power("S");
    setup();
    carry_object("/d/npc/obj/zenstaff")->wield();
    carry_object("/d/swaylan/temple/npc/obj/dabei_robe")->wear();
    carry_object("/d/swaylan/temple/npc/obj/rosary")->wear();
}

private int here(object who)
{
    return objectp(who) && environment(who) == environment() && living(this_object());
}

private void done_talking() { talking = 0; }

// ------------------------------------------------------------------
// 拜師（使用者定案，2026-12-26）
// ------------------------------------------------------------------

int accept_info(object ob, string type)
{
    return type == "skills";
}

int accept_apprentice(object me)
{
    string faction = me->query("custom_faction"), cls = me->query_class();

    if( faction == FACTION ) return 1;
    if( member_array(me->query_race(), NO_RACE) >= 0 ) {
        call_out("refuse_race", 0, me);
        return 0;
    }
    if( cls != "commoner" && cls != "monk" ) {
        command("say 施主已心有所向﹐又何必來試探貧尼呢？");
        return 0;
    }
    if( stringp(faction) && faction != "" ) {
        command("say 施主已有師承﹐貧尼不便奪人之徒。");
        return 0;
    }
    return 1;
}

void refuse_race(object me)
{
    command("emote 合十垂目。");
    command("say 施主與本寺緣分未到﹐貧尼不敢強求。");
}

int init_apprentice(object me)
{
    if( ::init_apprentice(me) ) {
        if( me->query_class() != "monk" ) me->set_class("monk");   // 平民拜師當下成為和尚
        me->set("title", "寶蓮寺弟子");
        me->set("custom_faction", FACTION);
        talking = me;
        call_out("apprentice_line", 0, me, 0);
    }
    return 1;
}

void apprentice_line(object me, int i)
{
    string *lines = ({
        "入了寶蓮寺﹐便以濟世度人為本分。",
        "救人的功夫先學﹐護身的功夫其次﹐這次序可不能顛倒。",
    });

    if( !here(me) || i >= sizeof(lines) ) { done_talking(); return; }
    command("say " + lines[i]);
    if( i + 1 < sizeof(lines) ) call_out("apprentice_line", TICK, me, i + 1);
    else done_talking();
}

// ------------------------------------------------------------------
// 傳授：每門補足到剛好可以升到 1 級的經驗（比照無念大師）；學習條件照各技能的 valid_learn()。
// ------------------------------------------------------------------

int acquire_skill(object me, string skill)
{
    object art;

    if( me->query("custom_faction") != FACTION ) return 0;
    if( member_array(skill, SKILLS) == -1 ) return 0;
    if( objectp(art = SKILL_D(skill)) && function_exists("valid_learn", art) && !art->valid_learn(me) ) return 0;
    if( me->query_learn(skill) >= me->skill_threshold(skill, 1) )
        return notify_fail("無想禪師微微一笑﹕入門的道理都說給你聽了﹐往後要靠你自己體會。\n");
    me->improve_skill_exact(skill, me->skill_threshold(skill, 1) - me->query_learn(skill));
    tell_object(me, CYN + "無想禪師將「" + to_chinese(skill) + "」的入門要訣傳授給你。\n" NOR);
    return 1;
}

// ------------------------------------------------------------------
// 醉酒告誡（寶蓮寺比照白象寺禁酒，使用者定案，2026-12-26）
// ------------------------------------------------------------------

void init()
{
    object me = this_player();

    ::init();
    add_action("do_vendor_list", "list");
    if( !userp(me) || me->query("custom_faction") != FACTION || objectp(talking) ) return;
    if( me->query_condition("drunk") > 0 ) {
        talking = me;
        call_out("scold_drunk", 1, me);
    }
}

void scold_drunk(object me)
{
    if( !here(me) ) { done_talking(); return; }
    command("emote 輕輕嘆了口氣。");
    command("say 酒能亂性﹐出家人沾不得。");
    done_talking();
}
