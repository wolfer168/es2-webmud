// /d/wele/npc/abbot_wu_nian.c — 白象寺方丈 無念大師（舊站 NPC Abbot wu-nian）。
/*
LEGACY NPC. 名稱、英文 ID、敘述、年紀、性別、種族、裝備取自舊站畫面紀錄（DOCUMENTED，
docs/LEGACY_ROOM_NPC_COMPENDIUM.md）；職業、等級、強度依使用者提供的「舊有 NPC 待製作清單」（2026-10-15）。
2026-12-24 從 custom/legacy_npc/ 搬進白象寺方丈室（/d/wele/abbot），成為白象寺（bonze.wele）的師父。
設計見 docs/martial_arts/白象寺_門派設計.md（使用者定案，2026-12-21～2026-12-24）：
- 敘述照舊站全文，「均以達」改「已達」；頭銜「白象寺方丈」。
- 拜師：和尚、男性，種族不是刑天、夜叉、阿修羅，沒有別的門派。拜師時叮嚀佛武雙修。
- 傳授羅漢降魔功、千葉掌法、杞庸火焰刀、區冥杖法、杞庸步法與善想禪要。
- 提點任務「怒目低眉」：善想禪要個人上限不到 180、已練到頂，且本門武功卡在「善想禪要 + 10」的弟子，
  解完後善想禪要的個人上限提高到 180。一人一生一次。
- 見到醉酒的弟子會搖頭告誡。
- 六合玲瓏靴是唯一物品，沒有替代裝備：拿不到時就不穿。
*/
#include <ansi.h>

inherit "/custom/legacy_npc/legacy_npc";

#define FACTION     "bonze.wele"
#define TICK        2
#define STYLE_CHANCE 30                     // 打鬥中每個心跳施展羅漢四式的機率（%）
#define Q           "wele/nuhmu/"           // 玩家身上的任務記號
#define COOLDOWN    1800                    // 失敗後要隔 30 分鐘才能再試
#define PATH_ROOM   "/d/wele/path"
#define ROAD_ROOM   "/d/wele/zroad"

// 善想禪要不必傳授：和尚打坐（zazen）自然領會（使用者指示，2026-12-25）。
string *SKILLS = ({ "luohan force", "buddha hands", "chi-yung blaze blade", "anima staff", "chi-yung steps",
    "force", "unarmed", "parry", "dodge", "twohanded blade", "twohanded staff" });
string *ARTS = ({ "luohan force", "buddha hands", "chi-yung blaze blade", "anima staff", "chi-yung steps" });

// 讀理一關的三問：題目、答案關鍵詞（說出其中一個就算答對）。
mixed *QUESTIONS = ({
    ({ "戒是規矩。拿到武學上﹐戒的是甚麼﹖", ({ "分寸" }) }),
    ({ "定是不動心。臨敵之時﹐定的是甚麼﹖", ({ "不亂", "心不亂" }) }),
    ({ "慧是看得清。一掌打出去之前﹐要看清的是甚麼﹖", ({ "收手", "該不該出手", "出手" }) }),
});

object talking;     // 正在跟誰說話（說完前不理別人）

void deer_saved(object me);

void create()
{
    object boots;

    seteuid(getuid());
    set_name("無念大師", ({ "abbot wu-nian", "abbot", "wu-nian", "wu", "nian" }));
    set("title", "白象寺方丈");
    set_race("human");
    set_class("monk");
    set_level(70);
    set("gender", "male");
    set("age", 85);
    set("long",
        "這位瘦小的老人就是天朝境內備受推崇的武學大師，白象寺的方丈\n"
        "無念大師。他自幼在白象寺內演習佛法修練武功，時至今日，其佛\n"
        "學修養和武學修為均已達登峰造極的境界，實在是讓人敬佩啊。\n");
    set("custom_faction", FACTION);
    // 門派師父：不可被通靈之術附身（使用者指示，2026-12-21）。
    set("no_slave", 1);
    set_skill("luohan force", 200);
    set_skill("anima staff", 200);
    set_skill("buddha hands", 200);
    set_skill("chi-yung steps", 200);
    set_skill("absorption", 200);
    set_skill("chi-yung blaze blade", 200);
    // 基本技能：弟子才向他學得到入門（使用者指示，2026-12-25）。
    set_skill("force", 200);
    set_skill("unarmed", 200);
    set_skill("parry", 200);
    set_skill("dodge", 200);
    set_skill("twohanded blade", 200);
    set_skill("twohanded staff", 200);
    map_skill("force", "luohan force");
    map_skill("twohanded staff", "anima staff");
    map_skill("parry", "anima staff");
    map_skill("unarmed", "buddha hands");
    map_skill("dodge", "chi-yung steps");
    // 強度、精氣神與根骨（使用者指示，2026-12-24）：70 S；精 2000、氣 2500、神 1000、根骨 60，
    // 不隨強度自動計算（作法同劉乙忘玄）。
    set_attr("con", 60);
    set_attr("str", 45);   // 膂力 45（使用者指示，2026-12-24）
    set_attr("cor", 45);   // 膽識 45（使用者指示，2026-12-24）
    set_stat_maximum("gin", 2000);
    set_stat_maximum("kee", 2500);
    set_stat_maximum("sen", 1000);
    // 羅漢降魔功四式不必領悟、不耗羅漢真氣（使用者指示，2026-12-24）。
    set("luohan_force/free_style", 1);
    set_power("S");
    setup();
    // 五次恢復（共用機制，見 std/char/npc.c）：以佛法與內力回復（使用者指示，2026-12-24）。
    set_recovery(5);
    set("recovery_msg",
        HIY "\n$N低宣一聲佛號﹐雙掌合十垂目入定。\n"
        "一股精純的內力自丹田湧遍周身﹐轉眼間$N神完氣足﹐寶相莊嚴更勝先前。\n\n" NOR);
    foreach( string st, int v in ([ "gin": 2000, "kee": 2500, "sen": 1000 ]) ) {
        set_stat_effective(st, v);
        set_stat_current(st, v);
    }
    // 六合玲瓏靴是唯一物品、沒有替代裝備：拿得到才穿（docs/NPC_ITEM_PLACEMENT 與 CLAUDE.md 唯一裝備規則）。
    boots = carry_object("/custom/armor/feet/wonder_boots");   // 六合玲瓏靴
    // 照蔚楓的寫法：拿得到六合玲瓏靴就穿它；它還在世上別人手裡，才穿羅漢鞋（使用者指示，2026-12-24）。
    if( objectp(boots) && environment(boots) == this_object() ) boots->wear();
    else carry_object("/d/wele/npc/obj/luohan_shoes")->wear();   // 羅漢鞋
    carry_object("/d/npc/obj/black_doli")->wear();   // 黑斗笠
    carry_object("/d/npc/obj/psakaml")->wear();   // 金剛念珠
    carry_object("/custom/weapon/staff/flower_cane")->wield();   // 蓮花禪杖
    carry_object("/d/snowkeep/npc/obj/gold_robe")->wear();   // 金線僧袍
    carry_object("/obj/books/book_of_wordless_sutra");   // 【無字真經】（使用者指示，2026-12-25）
}

private int here(object who)
{
    return objectp(who) && environment(who) == environment() && living(this_object());
}

private void done_talking() { talking = 0; }

// ------------------------------------------------------------------
// 拜師（使用者定案，2026-12-21、2026-12-24）
// ------------------------------------------------------------------

int accept_info(object ob, string type)
{
    return type == "skills";
}

/* 拜師條件（使用者同意，2026-12-25）：平民拜師當下成為和尚；已是和尚但還沒有門派的也收；
 * 其他職業不能改投。只收男眾，不收刑天、夜叉、阿修羅（這三族本來就不能當和尚）。 */
int accept_apprentice(object me)
{
    string faction = me->query("custom_faction"), race = me->query_race(), cls = me->query_class();

    if( faction == FACTION ) return 1;
    if( race == "headless" || race == "yaksa" || race == "ashura" ) {
        call_out("refuse_race", 0, me);
        return 0;
    }
    if( me->query("gender") == "female" ) {
        command("say 本寺向來不收女弟子﹐施主的向佛之心﹐老衲心領了。");
        return 0;
    }
    if( cls != "commoner" && cls != "monk" ) {
        command("say 施主已心有所向﹐又何必來試探老衲呢？");
        return 0;
    }
    if( stringp(faction) && faction != "" ) {
        command("say 施主已有師承﹐老衲不便奪人之徒。");
        return 0;
    }
    return 1;
}

void refuse_race(object me)
{
    command("emote 合十低眉。");
    command("say 施主身上的殺伐之氣太重﹐老衲……");
    message_vision("$N口中喃喃有詞﹐不再搭理$n。\n", this_object(), me);
}

int init_apprentice(object me)
{
    if( ::init_apprentice(me) ) {
        if( me->query_class() != "monk" ) me->set_class("monk");   // 平民拜師當下成為和尚
        me->set("title", "白象寺弟子");
        me->set("custom_faction", FACTION);
        talking = me;
        call_out("apprentice_line", 0, me, 0);
    }
    return 1;
}

void apprentice_line(object me, int i)
{
    string *lines = ({
        "本寺武學出自佛門﹐佛法參透一分﹐武功才精進一分。",
        "我派以禪入武、護國濟民﹐習武鍛體也得修佛養性﹐不可偏廢。",
    });

    if( !here(me) || i >= sizeof(lines) ) { done_talking(); return; }
    command("say " + lines[i]);
    if( i + 1 < sizeof(lines) ) call_out("apprentice_line", TICK, me, i + 1);
    else done_talking();
}

// ------------------------------------------------------------------
// 傳授：每門補足到剛好可以升到 1 級的經驗（比照利丰華）；學習條件照各技能的 valid_learn()。
// ------------------------------------------------------------------

int acquire_skill(object me, string skill)
{
    object art;

    if( me->query("custom_faction") != FACTION ) return 0;
    if( member_array(skill, SKILLS) == -1 ) return 0;
    // 內功與羅漢降魔功：人物等級 5 才教（使用者指示，2026-12-25，比照利丰華）。
    if( (skill == "force" || skill == "luohan force") && me->query_level() < 5 )
        return notify_fail("無念大師搖頭道﹕你的根基尚淺﹐內功的門道還摸不透﹐先把底子打穩再來。\n");
    if( objectp(art = SKILL_D(skill)) && function_exists("valid_learn", art) && !art->valid_learn(me) ) return 0;
    if( me->query_learn(skill) >= me->skill_threshold(skill, 1) )
        return notify_fail("無念大師微微一笑﹕入門的道理都說給你聽了﹐往後要靠你自己參悟。\n");
    me->improve_skill_exact(skill, me->skill_threshold(skill, 1) - me->query_learn(skill));
    tell_object(me, CYN + "無念大師將「" + to_chinese(skill) + "」的入門要訣傳授給你。\n" NOR);
    return 1;
}

// ------------------------------------------------------------------
// 弟子進方丈室：醉酒告誡、提點任務「怒目低眉」
// ------------------------------------------------------------------

// ------------------------------------------------------------------
// 戰鬥行為（使用者指示，2026-12-24）：打鬥中每個心跳有 30% 機會施展羅漢降魔功四式，
// 不耗羅漢真氣：舉缽伏虎式、托塔過江式各 40%，騎象笑獅式 20%（正蓄著時改用舉缽）。
// 不施展歡喜看門式：掌門不脫離戰鬥（使用者指示，2026-12-24）。
// ------------------------------------------------------------------

static void heart_beat()
{
    string style;
    int r;

    ::heart_beat();
    if( !this_object() || !living(this_object()) || !is_fighting() || is_busy() ) return;
    if( random(100) >= STYLE_CHANCE ) return;
    r = random(100);
    if( r < 40 ) style = "bowl";
    else if( r < 80 ) style = "pagoda";
    else style = query_temp("luohan_force/elephant") ? "bowl" : "elephant";
    SKILL_D("luohan force")->exert_function(this_object(), style);
}

void init()
{
    object me = this_player();

    ::init();
    if( !userp(me) || me->query("custom_faction") != FACTION || objectp(talking) ) return;
    if( me->query_condition("drunk") > 0 ) {
        talking = me;
        call_out("scold_drunk", 1, me);
        return;
    }
    call_out("check_quest", 1, me);
}

void scold_drunk(object me)
{
    if( !here(me) ) { done_talking(); return; }
    command("emote 看了你一眼﹐緩緩搖頭。");
    command("say 酒能亂性﹐出家人沾不得。");
    done_talking();
}

/* 觸發條件：善想禪要個人上限不到 180、已練到頂，且本門武功有一項卡在「善想禪要 + 10」。 */
private int need_hint(object me)
{
    int cap, abs;

    if( me->query(Q "done") ) return 0;
    cap = me->query("skill_cap/absorption");
    abs = me->query_skill("absorption", 1);
    if( cap <= 0 || cap >= 180 || abs < cap ) return 0;
    foreach( string sk in ARTS )
        if( me->query_skill(sk, 1) >= abs + 10 ) return 1;
    return 0;
}

void check_quest(object me)
{
    int stage;

    if( !here(me) || objectp(talking) ) return;
    if( me->query(Q "done") ) return;
    stage = me->query(Q "stage");

    if( intp(me->query(Q "fail")) && me->query(Q "fail") > 0 ) {
        if( time() - me->query(Q "fail") < COOLDOWN ) {
            if( !me->query_temp(Q "fail_said") ) {
                me->set_temp(Q "fail_said", 1);
                command("emote 閉目半晌﹐才緩緩開口。");
                command("say " + (me->query(Q "fail_why") == "deer" ? "你這一刀斬錯了。" : "該出手的時候﹐你卻走開了。"));
            }
            return;
        }
        me->delete(Q "fail");
        me->delete(Q "fail_why");
        me->delete_temp(Q "fail_said");
    }

    switch( stage ) {
    case 0:
        if( !need_hint(me) ) return;
        talking = me;
        me->set(Q "stage", 1);
        call_out("hint_line", 0, me, 0);
        return;
    case 1:
        if( !me->query(Q "read") ) return;
        talking = me;
        call_out("ask_question", 0, me, 0);
        return;
    case 2:
        if( me->query(Q "deer") ) return;
        talking = me;
        call_out("send_deer", 0, me);
        return;
    case 3:
        talking = me;
        if( me->query(Q "robber") ) call_out("finish_line", 0, me, 0);
        else call_out("send_robber", 0, me);
        return;
    }
}

void hint_line(object me, int i)
{
    if( !here(me) ) { done_talking(); return; }
    switch( i ) {
    case 0: command("emote 上下打量你一眼﹐緩緩點頭。"); break;
    case 1: command("say 你這些日子練功﹐是不是覺得再怎麼苦練也不見長進？"); break;
    default:
        command("say 武功到了這一步﹐缺的是佛理。你去藏經閣把護法的經卷讀懂了﹐再來見我。");
        done_talking();
        return;
    }
    call_out("hint_line", TICK, me, i + 1);
}

// 讀理：三問，用 say 回答關鍵詞。
void ask_question(object me, int i)
{
    if( !here(me) ) { done_talking(); return; }
    if( i == 0 ) command("say 經卷讀過了﹖老衲問你幾句。");
    command("say " + QUESTIONS[i][0]);
    set_temp("asking", ({ me, i }));
    call_out("give_up_asking", 120, me, i);
}

void give_up_asking(object me, int i)
{
    mixed asking = query_temp("asking");

    if( !arrayp(asking) || asking[0] != me || asking[1] != i ) return;
    delete_temp("asking");
    done_talking();
}

void relay_say(object who, string arg)
{
    mixed asking = query_temp("asking");
    int i, ok;

    if( !arrayp(asking) || asking[0] != who || !stringp(arg) ) return;
    i = asking[1];
    foreach( string key in QUESTIONS[i][1] )
        if( strsrch(arg, key) != -1 ) ok = 1;
    delete_temp("asking");
    remove_call_out("give_up_asking");
    if( !ok ) {
        call_out("wrong_answer", 1, who);
        return;
    }
    if( i + 1 < sizeof(QUESTIONS) ) {
        call_out("ask_question", TICK, who, i + 1);
        return;
    }
    who->set(Q "stage", 2);
    call_out("send_deer", TICK, who);
}

void wrong_answer(object me)
{
    if( here(me) ) {
        command("emote 搖了搖頭。");
        command("say 再回去讀一讀﹐讀懂了再來。");
    }
    if( objectp(me) ) me->delete(Q "read");
    done_talking();
}

// 這個人的任務 NPC（白鹿或惡徒）還在不在那個房間。
private object quest_npc(object room, object me)
{
    foreach( object ob in all_inventory(room) )
        if( ob->query("wele_quest_owner") == me->query("id") ) return ob;
    return 0;
}

// 低眉：青石小徑竹林裡受困的白鹿。
void send_deer(object me)
{
    object room, deer;

    if( !here(me) ) { done_talking(); return; }
    room = load_object(PATH_ROOM);
    if( objectp(room) && quest_npc(room, me) ) {
        command("say 竹林裡那頭生靈還在受苦﹐你還站在這裡做甚麼﹖");
        done_talking();
        return;
    }
    command("say 經卷讀懂了﹐還得做得到。");
    command("say 青石小徑旁的竹林裡﹐有生靈正在受苦﹐你去看看。");
    if( objectp(room) ) {
        deer = new("/d/wele/npc/white_deer");
        deer->set("wele_quest_owner", me->query("id"));
        deer->move(room);
    }
    done_talking();
}

// 怒目：兆隱官道攔路的惡徒（救完白鹿後出現；失敗後隔一段時間再來見方丈，重新出現）。
void send_robber(object me)
{
    object room;

    if( !here(me) ) { done_talking(); return; }
    room = load_object(ROAD_ROOM);
    if( objectp(room) && quest_npc(room, me) )
        command("say 兆隱官道上有人在作惡﹐你還不快去﹖");
    else {
        command("say 兆隱官道上不太平﹐你去看看。");
        deer_saved(me);
    }
    done_talking();
}

void finish_line(object me, int i)
{
    if( !here(me) ) { done_talking(); return; }
    switch( i ) {
    case 0: command("emote 聽你說完﹐雙手合十﹐良久不語。"); break;
    case 1: command("say 金剛怒目﹐所以降伏四魔﹔菩薩低眉﹐所以慈悲六道。"); break;
    case 2: command("say 心裡沒有慈悲﹐武功是兇器﹔手上沒有雷霆﹐慈悲是空話。你兩樣都做到了。"); break;
    default:
        tell_object(me, HIY "你對佛法的體悟更深了一層。\n" NOR);
        if( me->query("skill_cap/absorption") < 180 ) me->set("skill_cap/absorption", 180);
        me->set(Q "done", 1);
        me->delete(Q "stage");
        me->delete(Q "read");
        me->delete(Q "deer");
        me->delete(Q "robber");
        done_talking();
        return;
    }
    call_out("finish_line", TICK, me, i + 1);
}

// ------------------------------------------------------------------
// 白鹿與惡徒回報（npc/white_deer.c、npc/robber.c 呼叫）
// ------------------------------------------------------------------

/* 救了白鹿：兆隱官道出現攔路的惡徒。 */
void deer_saved(object me)
{
    object room, robber;

    me->set(Q "deer", 1);
    me->set(Q "stage", 3);
    room = load_object(ROAD_ROOM);
    if( !objectp(room) ) return;
    foreach( object ob in all_inventory(room) )
        if( ob->query("wele_quest_owner") == me->query("id") ) destruct(ob);
    robber = new("/d/wele/npc/robber");
    robber->set("wele_quest_owner", me->query("id"));
    robber->move(room);
}

void quest_failed(object me, string why)
{
    if( !objectp(me) ) return;
    me->set(Q "fail", time());
    me->set(Q "fail_why", why);
    me->delete_temp(Q "fail_said");
    me->set(Q "stage", why == "deer" ? 2 : 3);
    if( why == "deer" ) me->delete(Q "deer");
}
