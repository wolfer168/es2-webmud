#include <ansi.h>
// /d/swaylan/lunmay/npc/may_yin_fong.c — 冷梅莊莊主 梅影風（檔案沿用五堂鎮的位置，人在冷梅莊正廳）。
/*
CUSTOM NPC (NEW). 設定來源：使用者提供（外觀敘述、裝備、技能、拜師與傳授條件）。
在冷梅莊正廳出生，不走動（使用者指示，2026-10-30；原本在五堂鎮交叉路口走動）。
冷梅劍法不再傳授，要到冷梅莊前院自行練穿環（d/swaylan/lunmay/front_yard.c）。武功見 docs/martial_arts/冷梅莊_劍士武功.md。
戰鬥行為（使用者定案，2026-10-28）：開打即進入明鏡止水之境；精氣神或 HP 任一項低於一成時
服九轉冰心丹補滿（每次重生最多四次）。
冷梅莊劍士進階（使用者定案，2027-01-02；docs/martial_arts/冷梅莊_劍士進階.md）：收下梅夫人給的寒梅玉珮，
點撥劍法、膽識 +2、稱號改「冷梅莊劍士」，再把玉珮交還玩家。對話照舊站劍士任務紀錄，交還玉珮一段新補。
*/
#include <npc.h>
#include <command.h>

inherit F_FIGHTER;

#define FACTION         "fighter.lunmay"
#define WHITE_GIRTH     "/d/swaylan/lunmay/npc/obj/white_girth"
#define SILVER_GIRTH    "/d/npc/obj/silver_girth"

#define TICK 2
#include "/d/npc/storm_chaser.h"
#include "/d/npc/lunmay_swordsman.h"
#define LS_JADE "/d/swaylan/lunmay/npc/obj/lunmay_jade"


void create()
{
    object girth;

    seteuid(getuid());
    set_name("梅影風", ({ "may yin fong", "yin fong", "may", "yin", "fong" }));
    set("title", "冷梅莊莊主");
    set_race("human");
    set_class("fighter");
    set_level(60);
    set("gender", "male");
    set("age", 55);
    set("long",
        "你面前的是一位兩鬢霜白的中年人，眉宇之間流露著一股冷傲的神情。冷梅莊莊\n"
        "主梅影風看來便是他了。從他的臉上你可以看出他似乎是很煩惱的樣子。\n");

    set_skill("lunmay", 180);
    set_skill("sword", 180);
    set_skill("force", 190);
    set_skill("hainmay force", 200);
    set_skill("secondhand sword", 180);
    set_skill("secondhand dagger", 180);
    set_skill("advance_lunmay", 180);
    set_skill("parry", 160);
    set_skill("dodge", 150);
    set_skill("mayin", 160);
    set_skill("unarmed", 140);
    set_skill("seven", 160);
    map_skill("sword", "lunmay");
    map_skill("parry", "lunmay");
    map_skill("secondhand dagger", "advance_lunmay");
    map_skill("secondhand sword", "advance_lunmay");
    map_skill("force", "hainmay force");
    map_skill("dodge", "mayin");
    map_skill("unarmed", "seven");

    set("custom_faction", FACTION);   // 門派記號（docs/CUSTOM_NPC_SKILL.md）
    // 精、氣、神固定為 2200／2500／800（使用者指示，2026-11-12），不隨強度自動計算。
    set_stat_maximum("gin", 2200);
    set_stat_maximum("kee", 2500);
    set_stat_maximum("sen", 800);
    set_power("S");
    setup();
    set_recovery(4);   // 恢復丹藥（共用機制，見 std/char/npc.c）
    set("recovery_msg",
        HIG "$N從懷中掏出一粒九轉冰心丹，含入口中吞下。\n" NOR);
    foreach( string st, int v in ([ "gin": 2200, "kee": 2500, "sen": 800 ]) ) {
        set_stat_effective(st, v);
        set_stat_current(st, v);
    }

    carry_object("/d/swaylan/lunmay/npc/obj/silver_platemail_of_frost")->wear();
    carry_object("/d/swaylan/lunmay/npc/obj/boots_of_flying_cloud")->wear();
    carry_object("/d/swaylan/lunmay/npc/obj/white_robe")->wear();
    carry_object("/d/npc/obj/white_ring")->wear();
    // 白玉腰帶世上只有一條；已經在別人手上時改穿銀彎束腰。
    if( clonep() ) {
        girth = carry_object(WHITE_GIRTH);
        if( !objectp(girth) || base_name(girth) != WHITE_GIRTH )
            girth = carry_object(SILVER_GIRTH);
        if( objectp(girth) ) girth->wear();
    }
    carry_object("/d/swaylan/lunmay/npc/obj/sword_of_frost_edge")->wield();
    carry_object("/d/swaylan/lunmay/npc/obj/dagger_of_frost_edge")->wield("secondhand dagger");

}

// ------------------------------------------------------------------
// 戰鬥行為：明鏡止水（效果結束後再運）；精氣神或 HP 任一項低於一成時服九轉冰心丹補滿，最多四次。
// ------------------------------------------------------------------

static void heart_beat()
{
    ::heart_beat();
    if( !this_object() || !living(this_object()) || !is_fighting() ) return;

    if( !query_temp("hainmay/mirror") && !is_busy() )
        exert_function("mirror");
}

// ------------------------------------------------------------------
// 拜師
// ------------------------------------------------------------------

int accept_info(object ob, string type)
{
    return type == "skills";
}

int accept_apprentice(object me)
{
    if( me->query_class() != "commoner" ) {
        command("say 閣下的志向相當明確，又何必來糾纏老朽呢？");
        return 0;
    }
    if( member_array(me->query_race(), ({ "ashura", "malik", "rainner" })) != -1 ) {
        command("say 閣下似乎不適合修習本門武功。");
        return 0;
    }
    return 1;
}

int init_apprentice(object me)
{
    if( ::init_apprentice(me) ) {
        me->set_class("fighter");
        me->set("title", "冷梅莊弟子");
        me->set("custom_faction", FACTION);
        do_chat(({
            "梅影風微微頷首，神情稍霽：好，從今日起，你便是我冷梅莊弟子。\n",
            "梅影風目光一凝，沉聲說道：入我門下，便當勤練不輟，莫要辱沒了冷梅莊的名聲。\n",
        }));
    }
    return 1;
}

// ------------------------------------------------------------------
// 傳授：冷梅莊弟子才教；每門只補足到剛好可以升到 1 級的經驗。
// ------------------------------------------------------------------

int acquire_skill(object me, string skill)
{
    if( me->query("custom_faction") != FACTION ) return 0;

    switch( skill ) {
    case "lunmay":
        return notify_fail("梅影風說道：「冷梅劍法的要訣需要自行體會，到前院去練習，等你能夠一劍七環時就算有所小成了。」\n");
    case "mayin":
    case "seven":
    case "sword":
    case "secondhand sword":
    case "secondhand dagger":
    case "parry":
    case "dodge":
    case "unarmed":
        break;
    case "hainmay force":
    case "force":
        if( me->query_level() < 15 )
            return notify_fail("梅影風搖頭道：你根基尚淺，還承受不住本門的清冷真氣。\n");
        break;
    case "advance_lunmay":
        if( me->query_level() < 30 || me->query_skill("hainmay force", 1) < 100 )
            return notify_fail("梅影風搖頭道：你的寒梅心法尚未大成，傲梅暗劍訣還不是你能碰的。\n");
        break;
    default:
        return 0;
    }

    if( me->query_learn(skill) >= me->skill_threshold(skill, 1) )
        return notify_fail("梅影風淡淡說道：入門的要訣已經傳給你了，往後全看你自己。\n");

    me->improve_skill_exact(skill, me->skill_threshold(skill, 1) - me->query_learn(skill));
    tell_object(me, CYN + "梅影風將「" + to_chinese(skill) + "」的入門要訣傳授給你。\n" NOR);
    return 1;
}

// ------------------------------------------------------------------
// 冷梅莊劍士進階：收寒梅玉珮、點撥劍法，再把玉珮交還
// ------------------------------------------------------------------

int accept_object(object who, object ob)
{
    if( base_name(ob) != LS_JADE ) return 0;
    if( !userp(who) || ls_stage(who) != 5 || !ls_disciple(who) || sc_busy(who) || is_fighting() ) return 0;
    ls_set_stage(who, 6);     // 先記下，免得說話中途有人走開就卡住
    sc_start_lines(who, ({
        ({ "act", "接過玉珮，微笑道﹕此藥真是雪中送炭啊 ...", 1 }),
        ({ "act", "接著說道﹕就讓為師再點撥一下你的劍法 ...", 1 }),
        ({ "cyn", "$N抽出腰間配劍，將冷梅劍法的真諦演示了一遍 ...", 1 }),
        ({ "act", "微笑著說﹕至於能否領悟就看你的悟性了。", 0 }),
        ({ "call", "become_swordsman", 1 }),
        ({ "cyn", "$N低頭看著玉珮上的梅花，出神了片刻，又把它遞還給$n。", 0 }),
        ({ "act", "說道﹕這是你師母的一番心意，你就好生收著吧。", 0 }),
        ({ "call", "return_jade", 0 }),
    }));
    call_out("finish_anyway", 30, who);
    return 1;
}

void become_swordsman(object who)
{
    if( !objectp(who) || who->query("lunmay_swordsman/promoted") ) return;
    who->set("lunmay_swordsman/promoted", 1);
    who->set_attr("cor", who->query_attr("cor", 1) + 2);
    who->set("title", "冷梅莊劍士");
    tell_object(who, HIY "你領悟了冷梅劍法的真諦，膽識有所提高！(+2)\n" NOR);
}

void return_jade(object who)
{
    object jade;

    // 玉珮收下後先留在身上，說完話再交還。
    if( !objectp(who) ) return;
    if( !objectp(jade = present("lunmay jade", this_object())) ) return;
    if( environment(who) == environment() )
        message_vision(CYN "$N交給$n一條寒梅玉珮。\n" NOR, this_object(), who);
    if( !jade->move(who) ) jade->move(environment(who));
}

/* 說話中途玩家走開：屬性、稱號與玉珮照樣給，不讓進度卡住。 */
void finish_anyway(object who)
{
    if( !objectp(who) ) return;
    become_swordsman(who);
    if( present("lunmay jade", this_object()) ) {
        tell_object(who, CYN "梅影風差人把寒梅玉珮送還給你。\n" NOR);
        return_jade(who);
    }
}
