// /d/swaylan/temple/npc/abbot.c — 寶蓮寺 NPC：住持 無想禪師（依水嵐縣設計表）。
// 販售四本經書與迷羅香（十五兩銀子，2026-12-26 上架）。
// 2026-12-26 成為寶蓮寺（bonze.kind）的師父，設計見 docs/martial_arts/寶蓮寺_門派設計.md：
// - 拜師：平民（拜師當下成為和尚）或還沒有門派的和尚；男女都收；
//   不收刑天、夜叉、阿修羅、厭火、黑齒、釘靈（使用者定案，2026-12-26）。
// - 傳授善想禪法、大日金剛杖法與入門的基本技能；善想禪要靠打坐自然領會，不必傳授。
// - 見到醉酒的弟子會嘆氣告誡（寶蓮寺比照白象寺禁酒）。
// 2026-12-27 迷羅香法學法任務（三選二，見 /d/npc/bonze_adv.h）：修為夠的人進寺門就開口；
//   答應後去找松脂（老松林入口）、陳年香屑（側殿）、菖蒲根（舊渡口），交給禪師揉成心香，
//   捧到正殿祝禱 (pray) 八段念完，回來點化。

#include <npc.h>
#include <ansi.h>
inherit F_FIGHTER;
inherit F_VENDOR;

#define FACTION "bonze.kind"
#define TICK    2

#include "/d/npc/bonze_adv.h"

int incense_greet(object me);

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
    if( userp(me) && !objectp(talking) && !objectp(adv_talking) && incense_greet(me) ) return;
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

// ------------------------------------------------------------------
// 迷羅香法學法任務（三選二，使用者定案，2026-12-27）
// 進度 bonze_adv/incense_magic：1 找香材、2 拿著心香去祝禱、3 祝禱完、-1 學成。
// ------------------------------------------------------------------
#define ADV_SKILL       "incense magic"
#define HEART       "/d/swaylan/temple/npc/obj/heart_incense"
#define GOT         "bonze_adv/incense_got/"

mapping HERBS = ([
    "/d/oldpine/obj/pine_resin":          "resin",
    "/d/swaylan/temple/obj/incense_dust": "dust",
    "/d/swaylan/obj/calamus_root":        "calamus",
]);

// 進門時看進度開口；有開口就傳回 1（不再接著做醉酒告誡）。
int incense_greet(object me)
{
    int stage = adv_stage(me, ADV_SKILL);
    object heart;

    switch( stage ) {
    case 0:
        if( !adv_ready(me, ADV_SKILL) ) return 0;
        adv_start_lines(me, ({
            ({ "cyn", "$N抬眼看了$n一會兒﹐撥念珠的手停了下來。", 1 }),
            ({ "say", me->name() + "﹐你的面相平和從容﹐想必在坐禪上頗有心得。", 1 }),
            ({ "say", "寺裡有一炷香的法門﹐貧尼留了許多年﹐一直沒等到合適的人。", 1 }),
            ({ "say", "你若願意﹐貧尼便傳給你吧。", 0 }),
        }));
        me->set_temp("bonze_adv/asked", ADV_SKILL);
        return 1;
    case 1:
        foreach(string file in keys(HERBS))
            foreach(object ob in all_inventory(me))
                if( base_name(ob) == file ) return 0;   // 帶著香材來交，不必提醒
        adv_start_lines(me, ({ ({ "say", "三味香材找齊了再來。", 0 }) }));
        return 1;
    case 2:
        heart = present("heart incense", me);
        if( objectp(heart) && base_name(heart) == HEART ) {
            adv_start_lines(me, ({ ({ "say", "香捧到正殿去祝禱 (pray) 吧。", 0 }) }));
            return 1;
        }
        adv_start_lines(me, ({
            ({ "cyn", "$N看了看$n空空的雙手。", 1 }),
            ({ "say", "散了就再揉一炷﹐不礙事。", 1 }),
            ({ "call", "give_heart", 0 }),
        }));
        return 1;
    case 3:
        adv_start_lines(me, ({
            ({ "cyn", "$N接過那炷心香湊到鼻下聞了聞﹐點了點頭。", 1 }),
            ({ "say", "念得穩。坐下吧。", 1 }),
            ({ "cyn", "$N讓$n在蒲團上坐下﹐將迷羅香法的心訣一句一句說給$n聽。", 1 }),
            ({ "call", "finish_incense", 0 }),
        }));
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
        ({ "cyn", "$N微微頷首﹐把迷羅香法的來歷與道理﹐仔仔細細地說給$n聽。", 1 }),
        ({ "cyn", "$N從袖中取出一團黑褐色的香泥﹐托在掌心給$n看了看。", 1 }),
        ({ "say", "這法門的香得自己調。香泥貧尼這裡有﹐還缺三味香材。", 1 }),
        ({ "say", "老松林的松脂、本寺側殿的陳年香屑、舊渡口泥灘上的菖蒲根﹐你去尋來交給我。", 0 }),
    }));
}

int accept_object(object who, object ob)
{
    string key = HERBS[base_name(ob)];
    int n;

    if( !stringp(key) || adv_stage(who, ADV_SKILL) != 1 || who->query(GOT + key) ) return 0;
    who->set(GOT + key, 1);
    call_out("drop_item", 1, ob);
    foreach(string k in values(HERBS))
        if( who->query(GOT + k) ) n++;
    if( n < sizeof(HERBS) ) {
        call_out("smell_herb", 0, ob->name());   // 等「交給」那行先出現，再聞（使用者指示，2026-12-30）
        return 1;
    }
    adv_set_stage(who, ADV_SKILL, 2);
    adv_start_lines(who, ({
        ({ "cyn", "$N把三味香材揉進香泥裡﹐慢慢搓成細細的一炷。", 1 }),
        ({ "call", "give_heart", 1 }),
        ({ "say", "捧到正殿去﹐對著菩薩祝禱 (pray) 一遍﹐中途不能停。", 0 }),
    }));
    return 1;
}

void smell_herb(string herb)
{
    message_vision(CYN "$N接過" + herb + "湊近聞了聞﹐收進袖裡。\n" NOR, this_object());
}

void drop_item(object ob)
{
    if( objectp(ob) && environment(ob) == this_object() ) destruct(ob);
}

void give_heart(object me)
{
    object ob = new(HEART);

    if( !ob->move(me) ) ob->move(environment());
    message_vision(CYN "$N把一炷心香放到$n手裡。\n" NOR, this_object(), me);
}

void finish_incense(object me)
{
    object heart = present("heart incense", me);

    if( objectp(heart) && base_name(heart) == HEART ) destruct(heart);
    adv_teach(me, ADV_SKILL);
}
