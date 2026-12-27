// /d/qiaoyin/npc/wu_yu_nun.c — 天月庵（bonze.moon）的師父：無慾師太（舊站 Wu-yu nun）。
// 名稱、英文 ID、敘述、年紀、性別、種族、裝備取自舊站畫面紀錄（docs/LEGACY_ROOM_NPC_COMPENDIUM.md）。
// 2026-12-26 成為天月庵的師父，設計見 docs/martial_arts/天月庵_門派設計.md：
// - 拜師：只收女弟子；平民（拜師當下成為和尚）或還沒有門派的和尚；
//   不收刑天、夜叉、阿修羅、厭火、黑齒、釘靈（使用者定案，2026-12-26，同寶蓮寺）。
// - 傳授太陰秘法、太陰七損鞭、落葉身法與入門的基本技能；善想禪要靠打坐自然領會，不必傳授。
// - 見到醉酒的弟子會告誡（天月庵比照白象寺禁酒）。
// 2026-12-27 大悲咒學法任務（三選二，見 /d/npc/bonze_adv.h）：修為夠的人進別院就開口；
//   答應後暫時能用 conjure mercy 救西門外官道上的嘍囉（/d/qiaoyin/npc/wounded_lackey.c），救活回來點化。


#include <ansi.h>
inherit "/custom/legacy_npc/legacy_npc";

#define FACTION "bonze.moon"
#define TICK    2

#include "/d/npc/bonze_adv.h"

int mercy_greet(object me);

string *SKILLS = ({ "moon magic", "moon whip", "leaf steps", "magic", "whip", "dodge" });
string *NO_RACE = ({ "headless", "yaksa", "ashura", "yenhold", "blackteeth", "dingling" });

object talking;     // 正在跟誰說話（說完前不理別人）

void create()
{
    seteuid(getuid());
    set_name("無慾師太", ({ "wu-yu nun", "wu-yu", "wu yu", "nun" }));
    set("title", "太陰門弟子");
    set_race("human");
    set_class("monk");
    set_level(65);
    set("gender", "female");
    set("age", 85);
    set("long", @LONG
無慾師太是太陰門慘遭滅門之災時唯一的倖存者，太陰門的武功大半已經失傳，她又被哭笑門追殺，幸而得到柳東蘆的保護，才在喬陰縣安身，以天月庵之名傳下殘存的太陰武學。她長得虎背熊腰，看起來相當孔武有力。
LONG
    );
    set("custom_faction", FACTION);
    // 門派師父：不可被通靈之術附身（使用者指示，2026-12-21）。
    set("no_slave", 1);
    set_skill("unarmed", 130);
    set_skill("parry", 130);
    set_skill("dodge", 200);
    set_skill("leaf steps", 200);
    set_skill("whip", 200);
    set_skill("moon whip", 200);
    set_skill("magic", 200);
    set_skill("moon magic", 200);
    set_skill("absorption", 200);
    map_skill("dodge", "leaf steps");
    map_skill("whip", "moon whip");
    map_skill("magic", "moon magic");
    set_power("S");
    setup();
    carry_object("/d/qiaoyin/npc/obj/golden_buddha_duster")->wield();   // 金絲拂塵
    carry_object("/d/qiaoyin/npc/obj/nun_robe")->wear();                // 僧衣
    carry_object("/d/npc/obj/psakaml")->wear();                         // 金剛念珠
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
    if( me->query("gender") != "female" ) {
        command("say 庵裡只收女弟子﹐施主請回吧。");
        return 0;
    }
    if( cls != "commoner" && cls != "monk" ) {
        command("say 施主另有所學﹐貧尼不便多事。");
        return 0;
    }
    if( stringp(faction) && faction != "" ) {
        command("say 施主已有師承﹐請回吧。");
        return 0;
    }
    return 1;
}

void refuse_race(object me)
{
    command("emote 搖了搖頭。");
    command("say 施主與太陰門無緣。");
}

int init_apprentice(object me)
{
    if( ::init_apprentice(me) ) {
        if( me->query_class() != "monk" ) me->set_class("monk");   // 平民拜師當下成為和尚
        me->set("title", "天月庵弟子");
        me->set("custom_faction", FACTION);
        talking = me;
        call_out("apprentice_line", 0, me, 0);
    }
    return 1;
}

void apprentice_line(object me, int i)
{
    string *lines = ({
        "太陰門只剩貧尼一人﹐這點香火往後就落在妳身上了。",
        "四破破的是自己心裡的魔障﹐不是拿去逞強鬥狠的。",
    });

    if( !here(me) || i >= sizeof(lines) ) { done_talking(); return; }
    command("say " + lines[i]);
    if( i + 1 < sizeof(lines) ) call_out("apprentice_line", TICK, me, i + 1);
    else done_talking();
}

// ------------------------------------------------------------------
// 傳授：每門補足到剛好可以升到 1 級的經驗（比照無想禪師）；學習條件照各技能的 valid_learn()。
// ------------------------------------------------------------------

int acquire_skill(object me, string skill)
{
    object art;

    if( me->query("custom_faction") != FACTION ) return 0;
    if( member_array(skill, SKILLS) == -1 ) return 0;
    if( objectp(art = SKILL_D(skill)) && function_exists("valid_learn", art) && !art->valid_learn(me) ) return 0;
    if( me->query_learn(skill) >= me->skill_threshold(skill, 1) )
        return notify_fail("無慾師太淡淡地道﹕入門的道理都教過妳了﹐往後要靠自己用功。\n");
    me->improve_skill_exact(skill, me->skill_threshold(skill, 1) - me->query_learn(skill));
    tell_object(me, CYN + "無慾師太將「" + to_chinese(skill) + "」的入門要訣傳授給你。\n" NOR);
    return 1;
}

// ------------------------------------------------------------------
// 醉酒告誡（天月庵比照白象寺禁酒，使用者定案，2026-12-26）
// ------------------------------------------------------------------

void init()
{
    object me = this_player();

    ::init();
    if( userp(me) && !objectp(talking) && !objectp(adv_talking) && mercy_greet(me) ) return;
    if( !userp(me) || me->query("custom_faction") != FACTION || objectp(talking) ) return;
    if( me->query_condition("drunk") > 0 ) {
        talking = me;
        call_out("scold_drunk", 1, me);
    }
}

void scold_drunk(object me)
{
    if( !here(me) ) { done_talking(); return; }
    command("emote 皺起眉頭。");
    command("say 出家人沾了酒﹐佛前怎生交代？");
    done_talking();
}

// ------------------------------------------------------------------
// 大悲咒學法任務（三選二，使用者定案，2026-12-27）
// 進度 bonze_adv/mercy_magic：1 去救嘍囉（暫時能對他念 conjure mercy）、2 救活了、-1 學成。
// 嘍囉斷氣時記 bonze_adv/mercy_failed，回來挨一句，之後等嘍囉重新出現再救。
// ------------------------------------------------------------------
#define ADV_SKILL   "mercy magic"

int mercy_greet(object me)
{
    switch( adv_stage(me, ADV_SKILL) ) {
    case 0:
        if( !adv_ready(me, ADV_SKILL) ) return 0;
        adv_start_lines(me, ({
            ({ "cyn", "$N拂塵一擺﹐上上下下打量了$n一遍。", 1 }),
            ({ "say", "底子挺實。", 1 }),
            ({ "mutter", "這大悲咒總得有人傳下去。", 1 }),
            ({ "say", "城外官道上躺著一個黑風寨的賊﹐還剩半口氣。", 1 }),
            ({ "say", "若願意﹐這大悲咒入門 (mercy) 便傳了你﹐領悟多少看你造化了。", 0 }),
        }));
        me->set_temp("bonze_adv/asked", ADV_SKILL);
        return 1;
    case 1:
        if( me->query("bonze_adv/mercy_failed") ) {
            me->delete("bonze_adv/mercy_failed");
            adv_start_lines(me, ({
                ({ "cyn", "$N拂塵往臂彎裡一擱。", 1 }),
                ({ "say", "死了﹖過幾天再去看看﹐官道上不缺快死的人。", 0 }),
            }));
            return 1;
        }
        adv_start_lines(me, ({ ({ "say", "人還在西門外﹐去吧。", 0 }) }));
        return 1;
    case 2:
        adv_start_lines(me, ({
            ({ "cyn", "$N聽$n說完﹐半晌沒有作聲。", 1 }),
            ({ "say", "當年哭笑門殺上山﹐也有人把我從死人堆裡拖了出來。", 1 }),
            ({ "say", "坐下。", 1 }),
            ({ "cyn", "$N平靜地將大悲咒一字一句傳授給$n。", 1 }),
            ({ "call", "finish_mercy", 0 }),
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
        ({ "cyn", "$N把大悲咒的頭幾句念給$n聽﹐要$n跟著念了三遍。", 1 }),
        ({ "say", "人在西門外﹐去吧。", 0 }),
    }));
}

void finish_mercy(object me)
{
    adv_teach(me, ADV_SKILL);
}
