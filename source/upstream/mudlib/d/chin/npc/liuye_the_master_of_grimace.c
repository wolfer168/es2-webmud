// /d/chin/npc/liuye_the_master_of_grimace.c — 舊站 NPC：劉乙忘玄（Liuye the Master of Grimace）。2026-12-09 起搬到青邪宮哭笑門鎮心（N22），原在 d/graveyard/npc/，坐鎮不再巡邏（使用者指示）。
/*
LEGACY NPC. 名稱、英文 ID、敘述、年紀、性別、種族、裝備取自舊站畫面紀錄（DOCUMENTED，
docs/LEGACY_ROOM_NPC_COMPENDIUM.md）；職業、等級、強度、門派、行為依使用者提供的
「舊有 NPC 待製作清單」（2026-10-15）。2026-11-17 起在亂葬崗老和尚處（d/graveyard/grave7）出生，會在亂葬崗內走動。
舊站區域：哭笑門、青邪宮；房間：青邪宮哭笑門鎮心。
*/
#include <ansi.h>
#include <command.h>
inherit "/custom/legacy_npc/legacy_npc";

#define FACTION "fighter.huge"

#define PERFORM_CHANCE  30      // 打鬥中每個心跳施展絕招的機率（%）

void create()
{
    seteuid(getuid());
    set_name("劉乙忘玄", ({ "liuye the master of grimace", "master", "liuye" }));
    set("title", "哭笑門門主");
    set("nickname", "哭笑野人");
    set_race("yenhold");
    set_class("fighter");
    set_level(70);
    set("gender", "male");
    set("age", 65);
    set("long",
        "這位兩眼如鷹, 滿臉鬚髦的八尺大漢, 正是青邪宮四門中位於首座的哭笑門\n"
        "門主劉乙忘玄。劉乙忘玄是青邪宮殘蟻師太的大弟子, 武藝超群, 為人極為\n"
        "深沉內斂, 年輕時膂力驚人, 身形魁梧, 一手青邪杖法打遍難逢敵手, 在當\n"
        "時在江湖上便得了個「降天山」的外號。\n"
        "劉乙忘玄中年時青邪宮發生重大變故, 青邪宮四門中的擾心門門主梵雲飛,\n"
        "和吹雪門門主王雙兒雙雙失蹤, 當時參與青邪宮「封鬼」盛會的武林豪傑死\n"
        "傷更是慘重。劉乙忘玄在此事過後, 突然性情大變, 整天又哭又笑, 意態狂\n"
        "亂, 狀如瘋癲。五十三歲那年, 殘蟻逝世, 劉乙忘玄瘋病竟然好轉, 自號「\n"
        "哭笑野人」, 成為青邪宮繼殘蟻師太之後的霸主, 之後潛心閉關五年, 創出\n"
        "「大邪心法」和「大邪七損刀」, 儼然成為武林中人皆敬佩的武學大宗師。\n");
    set("no_slave", 1);               // 門派師父、開石門的任務人物：通靈之術附不上
    set("custom_faction", FACTION);   // 哭笑門（docs/martial_arts/門派武功對照表.md）
    // 武功見 docs/martial_arts/哭笑門_青邪杖法.md、哭笑門_大邪心法與其他武功.md。
    // 技能等級與杖法對應由門派表（daemon/misc/npc_skill.c）自動套用，這裡只補招架。
    map_skill("parry", "chin_staff");
    set_attr("con", 60);   // 根骨 60（使用者指示，2026-11-19）
    // 精、氣、神固定為 2000／3000／1200（使用者指示，2026-11-19），不隨強度自動計算（作法同梅影風）。
    set_stat_maximum("gin", 2000);
    set_stat_maximum("kee", 3000);
    set_stat_maximum("sen", 1200);
    set_power("S");
    setup();
    set_recovery(6);   // 恢復丹藥（共用機制，見 std/char/npc.c）
    set("recovery_msg",
        HIR "$N怪叫一聲﹐「哇」地噴出一大灘鮮血﹐雙眼卻突然精光大盛！！\n" NOR);
    foreach( string st, int v in ([ "gin": 2000, "kee": 3000, "sen": 1200 ]) ) {
        set_stat_effective(st, v);
        set_stat_current(st, v);
    }
    carry_object("/d/npc/obj/flying_boots")->wear();   // 飛天靴
    carry_object("/d/npc/obj/ghosts_girdle")->wear();   // 百鬼腰束
    carry_object("/d/chin/npc/obj/god_cane")->wield();   // 九曲十彎
    carry_object("/d/chin/npc/obj/soft_cloth")->wear();   // 軟麻青絲衣
    carry_object("/d/chin/npc/obj/copper_rosary")->wear();   // 黃銅佛珠
    // 烏木神龍令是唯一的一面；還在世上被別人拿著時，重生就不帶（沒有替代品）。
    carry_object("/d/chin/npc/obj/dragon_wood");   // 烏木神龍令
}

// ------------------------------------------------------------------
// 戰鬥行為：精氣神或 HP 任一項低於一成時噴血補滿，每次重生最多六次（設計與梅影風、柳東蘆相同；
// 另外在受傷的當下就檢查，避免兩次心跳之間連吃重擊直接倒下，2026-11-19）；
// 打鬥中每個心跳有 30% 機會施展青邪杖法絕招：50% crazy、30% stun、20% hide（使用者指示，2026-11-19）。
// ------------------------------------------------------------------

static void heart_beat()
{
    ::heart_beat();
    if( !this_object() || !living(this_object()) || !is_fighting() ) return;

    if( !is_busy() && random(100) < PERFORM_CHANCE ) {
        int r = random(100);

        SKILL_D("chin_staff")->perform_action(this_object(),
            r < 50 ? "crazy" : (r < 80 ? "stun" : "hide"), query_opponent());
    }
}

// ------------------------------------------------------------------
// 拜師與傳授（使用者指示，2026-11-17：哭笑門師傅，主要武功青邪杖法）
// ------------------------------------------------------------------

int accept_info(object ob, string type)
{
    return type == "skills";
}

/* 拜師條件：平民（尚未加入任何職業）。拜師後成為武者（稱號「哭笑門武士」）。 */
int accept_apprentice(object me)
{
    if( me->query_class() != "commoner" ) {
        command("say 你已另有所屬，不必來我這兒。");
        return 0;
    }
    return 1;
}

int init_apprentice(object me)
{
    if( ::init_apprentice(me) ) {
        me->set_class("fighter");
        me->set("title", "哭笑門武士");
        me->set("custom_faction", FACTION);
        command("emote 先是仰天大笑，繼而又眼眶泛紅，好一會兒才止住。");
        command("say 好，從今日起，你就是哭笑門的人了。");
    }
    return 1;
}

/* 傳授：哭笑門弟子才教；只補足到剛好可以升到 1 級的經驗，之後要自己修練。
 * 大邪心經是解謎取得，不在這裡傳授。 */
int acquire_skill(object me, string skill)
{
    if( me->query("custom_faction") != FACTION ) return 0;

    switch( skill ) {
    case "chin_staff":
    case "chitensword":
    case "hesanzhang":
    case "chin-steps":
    case "sword":
    case "staff":
    case "twohanded staff":
    case "parry":
    case "dodge":
    case "unarmed":
        break;
    case "huge force":
    case "force":
        if( me->query_level() < 11 )
            return notify_fail("劉乙忘玄搖頭道：你根基太淺，吃不下這路霸道真氣。\n");
        break;
    default:
        return 0;
    }

    if( me->query_learn(skill) >= me->skill_threshold(skill, 1) )
        return notify_fail("劉乙忘玄擺手道：入門的要訣已經給你了，剩下的自己去磨。\n");

    me->improve_skill_exact(skill, me->skill_threshold(skill, 1) - me->query_learn(skill));
    tell_object(me, CYN + "劉乙忘玄將「" + to_chinese(skill) + "」的入門要訣傳授給你。\n" NOR);
    return 1;
}

// ------------------------------------------------------------------
// 石門（使用者指示，2027-01-03；舊站原文）：把血衣交給劉乙忘玄，他看過之後揮袖打開廳後的石門，
// 往北就是後花園（/d/chin/garden/path，石門開關記在那裡）。血衣看完還給對方，後面的事還用得著。
// 血衣由清風刀任務做（/d/chin/npc/obj/bloodcloth.c，ID bloodcloth）。
// ------------------------------------------------------------------

#define GARDEN_PATH "/d/chin/garden/path"

int accept_object(object who, object ob)
{
    if( !objectp(ob) || !ob->id("bloodcloth") ) return 0;
    if( is_fighting() || is_busy() ) return 0;
    call_out("bloodcloth_react", 1, who, ob, 0);
    return 1;
}

void bloodcloth_react(object who, object ob, int step)
{
    if( !objectp(who) || environment(who) != environment() ) {
        if( objectp(ob) && environment(ob) == this_object() ) ob->move(environment());
        return;
    }
    switch( step ) {
    case 0:
        command("emote 接過血衣一看﹐登時眼中露出怪異的神情 ...");
        break;
    case 1:
        message_vision("$N臉上表情卻陰晴不定﹐讓人覺得不寒而慄。\n", this_object());
        break;
    case 2:
        message_vision("$N將袍袖一揮﹐廳後的石門發出沉悶的聲響﹐緩緩地打開了！\n", this_object());
        GARDEN_PATH->open_gate(600);
        break;
    default:
        command("emote 站了起來﹐做了個邀請的手勢。");
        command("say 閣下不妨入內看看吧。");
        if( objectp(ob) && environment(ob) == this_object() && !ob->move(who) ) ob->move(environment());
        else if( objectp(ob) ) message_vision("$N把血衣還給了$n。\n", this_object(), who);
        return;
    }
    call_out("bloodcloth_react", 2, who, ob, step + 1);
}

// 青邪封鬼戰事中鬼物走進鎮心：劉乙忘玄不出手，只是又哭又笑（大邪心經紀錄：封鬼盛會後他狀如瘋癲）。
void init()
{
    object ob = this_player();

    ::init();
    if( objectp(ob) && ob->query("chin_war_ghost") && random(3) == 0 && find_call_out("grimace") == -1 )
        call_out("grimace", 1, ob);
}

void grimace(object ghost)
{
    if( !objectp(ghost) || environment(ghost) != environment() || !living(this_object()) ) return;
    message_vision(({
        "$N看著$n﹐先是仰天狂笑﹐笑著笑著卻又嚎啕大哭起來。\n",
        "$N盯著$n看了半晌﹐忽然拍手大笑﹐眼淚卻止不住地往下掉。\n",
    })[random(2)], this_object(), ghost);
}
