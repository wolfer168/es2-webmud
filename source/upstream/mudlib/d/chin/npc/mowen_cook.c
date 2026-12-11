// /d/chin/npc/mowen_cook.c — 青邪宮 NPC：老莫（Mowen cook），T22 大廚房。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
//
// 廚燒七訣任務（使用者定案，2026-12-11；設計見 docs/martial_arts/共通_廚燒七訣.md「任務」）：
// - 全職業、全種族都能學；已學過廚燒七訣（sevencook）的人不再觸發自言自語。
// - 玩家走進大廚房，老莫對著菜單自言自語，透露毒蛤、古牆內霧氣、綠沼的線索。
// - 對他說「毒蛤」，他提醒小心毒液。
// - 交給他毒蛤肉（鬼臉蟾身上取得），他燉起毒蛤、道謝並傳授廚燒七訣。
// - 每句間隔 1 tick（2 秒）；說話用 say，神情用 emote；玩家中途離開就不再往下說。

#include <ansi.h>

inherit "/custom/legacy_npc/legacy_npc";

#define TICK        2
#define QUEST_SKILL "sevencook"
#define MEAT        "/d/chin/npc/obj/poison_frog_meat"

string *GREET_MSG = ({
    "emote 唱了個諾，看著手上的菜單苦思了起來。",
    "say 毒蛤蒸清雪……這毒蛤可有點難辦！",
    "emote 又搖了搖頭。",
    "say 忘玄兄又出難題給我了。",
    "say 那古牆內的霧氣倒是可以把躲在綠沼中的毒蛤給……",
    "emote 突然全身大震，拼命地搖著雙手。",
    "say 不！不行……太危險了！",
    "emote 「唉」的一聲嘆了口氣，緩緩地翻著菜單低聲抱怨。",
});

string *THANK_MSG = ({
    "emote 興奮地兩手夾起毒蛤肉，放進滾燙的湯汁中慢慢燉了起來。",
    "emote 「嗯」的一聲，一副欲言又止的樣子。",
    "emote 對所有在場的人鞠躬道謝。",
    "emote 點了點頭。",
    "say 這是咱家傳的微末功夫，現在我就把心法完全傳授予你。",
});

int talking;        // 正在說話，其他人進來不插話
int thanking;       // 正在燉毒蛤、傳授，這段不被打斷

void create()
{
    seteuid(getuid());
    set_name("老莫", ({ "mowen cook", "mowen", "cook" }));
    set_race("human");
    set_class("fighter");
    set_level(40);
    set("gender", "male");
    set("age", 55);
    set("long", "青邪宮的大廚，一雙粗手剁起肉來又快又穩，經他手的菜餚無不色香味俱全，連挑嘴的江湖豪客都讚不絕口。他一生追求菜餚的極致，此刻卻皺著眉頭望著空空的砧板，似乎正為某樣難得的食材發愁。\n");
    set_skill("sevencook", 120);
    map_skill("unarmed", "sevencook");
    set_power("A");
    setup();
}

// 任務對象：還沒學過廚燒七訣的玩家。
private int quest_player(object who)
{
    return objectp(who) && userp(who) && undefinedp(who->query_skills()[QUEST_SKILL]);
}

private int still_here(object who)
{
    return objectp(who) && environment(who) == environment()
        && living(this_object()) && !is_fighting();
}

// 依序說話；全部說完後呼叫 after（可為 0）。
void play(object who, string *lines, int i, string after)
{
    if( !still_here(who) ) { talking = thanking = 0; return; }
    if( i >= sizeof(lines) ) {
        talking = thanking = 0;
        if( stringp(after) ) call_other(this_object(), after, who);
        return;
    }
    command(lines[i]);
    call_out("play", TICK, who, lines, i + 1, after);
}

private void talk(object who, string *lines, string after)
{
    talking = 1;
    call_out("play", TICK, who, lines, 0, after);
}

void init()
{
    object who = this_player();

    ::init();
    if( talking || !quest_player(who) || !living(this_object()) || is_fighting() ) return;
    talk(who, GREET_MSG, 0);
}

// 對老莫說「毒蛤」。
void relay_say(object who, string msg)
{
    if( talking || !stringp(msg) || strsrch(msg, "毒蛤") < 0 ) return;
    if( !living(this_object()) || is_fighting() ) return;
    talk(who, ({ "emote 搖搖頭。", "say 毒蛤……可得小心牠的毒液呀！" }), 0);
}

int accept_object(object who, object ob)
{
    if( base_name(ob) != MEAT ) return 0;
    if( thanking || !living(this_object()) || is_fighting() )
        return notify_fail("老莫正忙著，沒空理你。\n");
    remove_call_out("play");   // 自言自語說到一半就打住
    thanking = 1;
    call_out("drop_item", 1, ob);
    if( !quest_player(who) ) {
        talk(who, ({ "emote 接過毒蛤肉，歡天喜地地丟進鍋裡。",
                     "say 又替我弄來這味好料，多謝多謝！" }), 0);
        return 1;
    }
    talk(who, THANK_MSG, "teach");
    return 1;
}

void teach(object who)
{
    if( !still_here(who) || !quest_player(who) ) return;
    who->improve_skill_exact(QUEST_SKILL, 1);
    tell_object(who, CYN "(老莫將廚燒七訣的心法背誦給了你)\n" NOR);
    message("vision", CYN + "老莫低聲向" + who->name() + "背誦了一套拳掌心法。\n" NOR,
        environment(), who);
}

/* 收下的東西刪掉，不留在身上（give 指令只會銷毀錢；使用者定案，2026-11-22）。 */
void drop_item(object ob)
{
    if( objectp(ob) && environment(ob) == this_object() ) destruct(ob);
}
