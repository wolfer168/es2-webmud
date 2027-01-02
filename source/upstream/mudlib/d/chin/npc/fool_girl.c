// /d/chin/npc/fool_girl.c — 青邪宮 NPC：「傻姑」阿畋（Fool girl），J12 枯井底。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
/*
清風刀任務的起點（使用者定案，2027-01-02；docs/AREA_CHIN.md「清風刀任務：阿畋與血衣」）：
  男性武者對她 say 知恩圖報 → 她清醒過來，數出為難的三件事（媽媽交代掃地、幫直恩偷軍營的大鐵炮、
  穿紅衣服的漂亮姊姊託她送血衣卻忘了送給誰），決定先掃地卻找不到掃把
  → give broom to girl → 她託玩家送血衣 → say 能 → 交出血衣（/d/chin/npc/obj/bloodcloth.c），
  爬出枯井去追直恩，區域重置才回到井底。
舊站原句（大邪心經紀錄、japentery 2008〈清風刀解法〉）照用，只統一標點；其餘為新補。
*/
#include <npc.h>
#include <ansi.h>
inherit F_VILLAGER;

#define TICK        2
#define BLOODCLOTH  "/d/chin/npc/obj/bloodcloth"

// 進度（跟著這個阿畋，不記在玩家身上）
#define ST_IDLE     0   // 平常在井底念念有詞
#define ST_TALK1    1   // 說完「知恩圖報」，正在數三件事
#define ST_BROOM    2   // 等掃把
#define ST_TALK2    3   // 收下掃把，正在想
#define ST_ASK      4   // 問玩家能不能幫忙送血衣，等回答
#define ST_LEAVE    5   // 交出血衣，要走了

int stage;
object helper;      // 正在幫她的玩家
int talking;        // 一段話還沒說完

void idle_chat();
void forget_all();

void create()
{
    seteuid(getuid());
    set_name("阿畋", ({ "fool girl", "girl" }));
    set("nickname", "傻姑");
    set_race("human");
    set_class("commoner");
    set_level(5);
    set("gender", "female");
    set("age", 5);
    set("long", "一個生得眉清目秀的小姑娘，一雙眼睛看上去頗為精明，神情卻帶著幾分癡呆，嘴裡不時念念有詞，也不知是真傻還是裝傻。看她動不動就縮起肩膀發抖的模樣，想來曾經受過莫大的驚嚇。\n");
    set("chat_chance", 4);
    set("chat_msg", ({ (: idle_chat :) }));
    // 任務 NPC：不可被通靈之術附身（使用者指示，2026-12-21）。
    set("no_slave", 1);
    set_power("B");
    setup();
}

/* ---------- 說話 ---------- */

/* 一句話：({ 種類, 文字, 之後停幾 tick })
 * act：「$N動作﹕話」同一行，冒號後 HIG；cyn：青色敘述；call：呼叫自己的函式。$N 是阿畋，$n 是玩家。 */
void show_line(mixed *ln, object me)
{
    string *part;

    if( !objectp(me) ) me = this_object();   // 平常自言自語、或玩家已經離線
    switch( ln[0] ) {
    case "act":
        part = explode(ln[1], "﹕");
        message_vision("$N" + part[0] + "﹕" HIG + implode(part[1..], "﹕") + "\n" NOR, this_object(), me);
        break;
    case "cyn":
        message_vision(CYN + ln[1] + "\n" NOR, this_object(), me);
        break;
    case "call":
        call_other(this_object(), ln[1], me);
        break;
    }
}

void say_lines(object me, mixed *lines, int i)
{
    // 答應送血衣之後就一路說完、爬出井去，玩家走開也一樣（血衣留在井底）。
    if( stage != ST_LEAVE
    &&  (!objectp(me) || environment(me) != environment() || !living(this_object())) ) {
        talking = 0;
        forget_all();
        return;
    }
    show_line(lines[i], me);
    if( i + 1 >= sizeof(lines) ) { talking = 0; return; }
    call_out("say_lines", lines[i][2] * TICK, me, lines, i + 1);
}

void start_lines(object me, mixed *lines)
{
    talking = 1;
    call_out("say_lines", 1, me, lines, 0);
}

/* 一兩句立刻回的話（不算在一段話裡） */
void quick(object me, mixed *lines)
{
    foreach(mixed ln in lines) show_line(ln, me);
}

/* ---------- 條件 ---------- */

int qualified(object me)
{
    return userp(me) && me->query("gender") == "male" && me->query_class() == "fighter";
}

int has_bloodcloth(object me)
{
    foreach(object ob in all_inventory(me))
        if( ob->query("qingfeng_bloodcloth") ) return 1;
    return 0;
}

string trim_msg(string msg)
{
    msg = replace_string(msg, " ", "");
    msg = replace_string(msg, "　", "");
    foreach(string p in ({ "。", "！", "!", "，", "," })) msg = replace_string(msg, p, "");
    return msg;
}

/* ---------- 平常與忘記 ---------- */

void idle_chat()
{
    if( talking ) return;
    switch( stage ) {
    case ST_IDLE:
        if( random(2) )
            show_line(({ "act", "像是遇到極大的難題，喃喃地說﹕直恩偷豹 ... 直恩 ... ？直恩這小子膽子可真不小噫 ...", 0 }), 0);
        else
            show_line(({ "act", "頹然坐倒，突然有點擔心地說著﹕這直恩偷豹，不知得罪官府沒有 ...？", 0 }), 0);
        break;
    case ST_ASK:
        if( objectp(helper) && environment(helper) == environment() )
            show_line(({ "cyn", "$N抱著掃把，眼巴巴地望著$n。", 0 }), helper);
        break;
    }
}

/* 幫忙的人走了：她把剛才的事忘了，掃把靠在井壁上留在原地。 */
void forget_all()
{
    object broom;

    remove_call_out("say_lines");
    remove_call_out("check_helper");
    talking = 0;
    helper = 0;
    if( stage == ST_LEAVE ) return;
    stage = ST_IDLE;
    foreach(object ob in all_inventory(this_object()))
        if( ob->query("atian_broom") ) broom = ob;
    if( broom && environment() ) {
        message_vision(CYN "$N把掃把往井壁上一靠，又蹲回爛泥裡念念有詞。\n" NOR, this_object());
        broom->move(environment());
    }
}

void check_helper()
{
    if( stage == ST_IDLE || stage == ST_LEAVE ) return;
    if( !objectp(helper) || environment(helper) != environment() ) {
        forget_all();
        return;
    }
    call_out("check_helper", 3 * TICK);
}

/* ---------- 三段對話 ---------- */

void set_stage(object me, int n) { stage = n; }

void talk_dilemma(object me)
{
    helper = me;
    stage = ST_TALK1;
    call_out("check_helper", 3 * TICK);
    start_lines(me, ({
        ({ "cyn", "$N像是突然清醒了過來！", 0 }),
        ({ "act", "大力點了點頭，說道﹕對對對！直恩偷炮，小兄弟大蝦真是聰明！", 1 }),
        ({ "act", "搔搔頭﹕直恩原來是去偷天朝軍營的大鐵炮啊！媽媽常叫我要行蝦漲咿 ...", 0 }),
        ({ "cyn", "$N「嗯」的一聲，努力思考起來 ...", 1 }),
        ({ "act", "喜道﹕對對！大鐵炮那麼重，傻姑幫他搬不就乖乖隆的東！大功告成！？", 0 }),
        ({ "cyn", "$N咧嘴一笑，突然又想起什麼似地沉默了下來。", 1 }),
        ({ "act", "吞吞吐吐地說道﹕這 ... 這位小兄弟大蝦，我 ... 我真是好生為難耶。", 0 }),
        ({ "cyn", "$N伸出一隻髒兮兮的小手，扳起手指頭一根一根數了起來。", 0 }),
        ({ "act", "扳下第一根手指﹕媽媽叫傻姑把院子掃乾淨，掃不完不准吃飯。", 0 }),
        ({ "act", "扳下第二根手指﹕大鐵炮那麼重，直恩一個人搬不動的。", 0 }),
        ({ "act", "扳到第三根手指，忽然愣住了﹕還有 ... 還有穿紅衣服的漂亮姊姊 ...", 1 }),
        ({ "cyn", "$N從懷裡掏出一件皺巴巴的衣裳，上頭的血漬早已乾成了黑紅色。", 0 }),
        ({ "act", "捧著衣裳喃喃地說﹕漂亮姊姊叫傻姑把這件衣服交給一個人 ...", 0 }),
        ({ "act", "用力敲了敲自己的腦袋﹕交給誰呢 ... 傻姑怎麼想不起來了 ...", 0 }),
        ({ "act", "抱著頭蹲進爛泥裡﹕掃地、搬炮、送衣服 ... 傻姑只有一個人嘛 ...", 1 }),
        ({ "cyn", "$N忽然站了起來，小臉繃得緊緊的，像是下了天大的決心。", 0 }),
        ({ "act", "握緊拳頭，一字一字地說﹕先掃地！媽媽交代的事最大！", 0 }),
        ({ "cyn", "$N在井底東摸摸、西翻翻，把爛泥撥得到處都是。", 0 }),
        ({ "act", "哭喪著臉說﹕糟糕，傻姑的掃把不見了 ... 沒有掃把怎麼掃地嘛 ...", 0 }),
        ({ "call", "to_broom", 0 }),
    }));
}

void to_broom(object me) { stage = ST_BROOM; }
void to_ask(object me) { stage = ST_ASK; }

void talk_broom(object me)
{
    stage = ST_TALK2;
    start_lines(me, ({
        ({ "act", "眼睛一亮，一把將掃把搶過去抱在懷裡﹕掃把！是掃把！", 0 }),
        ({ "act", "咧著嘴笑道﹕小兄弟大蝦對傻姑好，傻姑要直恩偷豹！", 1 }),
        ({ "cyn", "$N低頭看看懷裡的掃把，又看看手上的血衣，眉頭又皺成了一團。", 0 }),
        ({ "act", "歪著頭想了半天﹕掃地要用兩隻手，搬炮也要用兩隻手 ...", 0 }),
        ({ "cyn", "$N拉了拉$n的衣角，仰起臉來瞧著$n。", 0 }),
        ({ "act", "小聲地問﹕小兄弟大蝦，漂亮姊姊的衣服 ... 你能幫傻姑送去嗎？", 0 }),
        ({ "call", "to_ask", 0 }),
    }));
}

void give_cloth(object me)
{
    object cloth = new(BLOODCLOTH);

    if( objectp(me) && environment(me) == environment() && cloth->move(me) ) {
        message_vision("$N交給$n一件血衣。\n", this_object(), me);
        return;
    }
    cloth->move(environment());
    message_vision("$N把血衣擱在井底的一塊乾石頭上。\n", this_object());
}

void talk_yes(object me)
{
    stage = ST_LEAVE;
    remove_call_out("check_helper");
    start_lines(me, ({
        ({ "act", "高興得跳了起來﹕好耶！小兄弟大蝦最好了！", 0 }),
        ({ "act", "把血衣塞進$n手裡，板起小臉叮嚀道﹕漂亮姊姊說這件衣服很要緊，不可以弄丟喔！", 0 }),
        ({ "call", "give_cloth", 0 }),
        ({ "act", "扳著手指頭又數了一遍﹕地會掃乾淨，炮有人搬，衣服也有人送了 ...", 0 }),
        ({ "act", "拍手笑道﹕乖乖隆的東，大功告成！", 1 }),
        ({ "cyn", "$N把掃把往背後一插，手腳並用，順著長滿青苔的井壁爬了上去。", 0 }),
        ({ "call", "climb_out", 0 }),
    }));
}

/* 爬出枯井：庭院盡頭的人看到她跑走，井底聽到她的喊聲；區域重置時才回到井底。 */
void climb_out(object me)
{
    object well = environment();
    object yard = load_object("/d/chin/h12");

    if( yard ) {
        tell_room(yard, CYN "阿畋從古井裡爬了出來，胡亂掃了兩下地，扛起掃把一溜煙跑遠了。\n" NOR);
        tell_room(yard, "阿畋邊跑邊大喊﹕" HIG "直恩等等我！傻姑要來幫你偷炮了！\n" NOR);
    }
    if( well ) tell_room(well, "井口上傳來阿畋的大喊﹕" HIG "直恩等等我！傻姑要來幫你偷炮了！\n" NOR);
    talking = 0;
    destruct(this_object());
}

/* ---------- 玩家說話、給東西 ---------- */

void relay_say(object who, string msg)
{
    string word;

    if( !userp(who) || !stringp(msg) || talking || is_fighting() ) return;
    if( stage == ST_LEAVE ) return;
    word = trim_msg(msg);

    if( strsrch(msg, "知恩圖報") >= 0 ) {
        if( !qualified(who) ) {
            quick(who, ({ ({ "cyn", "$N抬頭瞄了$n一眼，又低下頭去數井壁上的青苔。", 0 }) }));
            return;
        }
        if( stage != ST_IDLE ) return;
        if( has_bloodcloth(who) ) {
            quick(who, ({ ({ "act", "盯著$n腰間看了半天﹕咦？漂亮姊姊的衣服怎麼在你身上？", 0 }) }));
            return;
        }
        talk_dilemma(who);
        return;
    }

    if( !qualified(who) ) return;

    if( word == "能" ) {
        if( stage == ST_ASK && who == helper ) talk_yes(who);
        else if( stage == ST_IDLE || who == helper )
            quick(who, ({ ({ "act", "歪著頭看$n﹕能什麼能？傻姑又還沒問你。", 0 }) }));
        return;
    }
    if( stage == ST_ASK && who == helper
    &&  member_array(word, ({ "不能", "不行", "不要", "不可以" })) >= 0 ) {
        quick(who, ({
            ({ "cyn", "$N扁起嘴，眼眶紅了一圈。", 0 }),
            ({ "act", "抽抽噎噎地說﹕那 ... 那傻姑再等等別的大蝦 ...", 0 }),
        }));
    }
}

void reject_line(object who)
{
    if( objectp(who) && environment(who) == environment() )
        show_line(({ "act", "楞了一下說道﹕我才不要你這個醜不拉雞的東西咧！", 0 }), who);
}

int accept_object(object who, object ob)
{
    if( !talking && stage == ST_BROOM && who == helper && ob->query("atian_broom") ) {
        call_out("talk_broom", 1, who);
        talking = 1;
        return 1;
    }
    call_out("reject_line", 1, who);
    return 0;
}
