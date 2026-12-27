// /d/qiaoyin/npc/wounded_lackey.c — 喬陰縣西門外官道：受了重傷的黑風寨嘍囉。
// 大悲咒學法任務（三選二）：無慾師太答應傳授後，玩家對他念大悲咒 (conjure mercy on lackey) 一路救他。
// - 第一次念咒時傷勢開始發作：元氣從 5 起算（0～100），每 tick 掉 3～6，每念一次 +8。
// - 每兩 tick 說一句話，說什麼看元氣：不到 30 只顧怕死、惦記妻小；30～69 吐出劫騾車的往事；
//   70 以上有了力氣，認錯、說往後要怎麼贖罪。同一段的話洗牌不重複，說完一輪再洗。
// - 撐過 24 tick 且元氣 70 以上就救活：磕頭、離開；元氣歸零就斷氣。兩種結果他都會離開，
//   等房間重置（reset）才再躺回官道上，所以失敗可以重來。
// 設計見 docs/martial_arts/寶蓮寺_門派設計.md「三選二學法任務」（使用者定案，2026-12-27）。

#include <ansi.h>
#include <npc.h>
inherit F_VILLAGER;

#define TICK        2
#define COST        30          // 每次念咒耗禪定修養（同大悲咒）
#define SAVE_TICKS  24
#define SAFE_LIFE   70

object healer;
int life, ticks, done;
mapping bags = ([]);

void pass_away();
void recover();

string *STAGE1 = ({
    "$N傷口又滲出一片殷紅﹐氣若游絲地道﹕" HIG "@……我……不想死……",
    "$N喉頭咯咯作響﹐一隻手胡亂抓住$n的衣角﹕" HIG "家裡……還有個娃兒……才剛會走路……",
    "$N臉色白得像紙﹐眼皮不住打顫﹕" HIG "我那婆娘……要是知道我死在這兒……",
    "$N咳出一口血沫﹐斷斷續續地道﹕" HIG "不是我……動的手……我只是……替他們看馬……",
    "$N渾身打起擺子﹐牙關格格直響﹕" HIG "冷……好冷……",
});
string *STAGE2 = ({
    "$N喘了幾口粗氣﹐總算睜開眼來﹕" HIG "@……你為什麼要救我這種人﹖",
    "$N盯著腿上的刀口苦笑一聲﹕" HIG "去年冬天劫一輛騾車﹐車上的老頭也是這麼求我的……",
    "$N咬著牙撐起半邊身子﹐又頹然躺倒﹕" HIG "看馬是假話……刀子我也拿過……",
    "$N眼眶一紅﹐聲音低了下去﹕" HIG "上山那年家裡揭不開鍋……可這算不得理由。",
    "$N怔怔望著天﹕" HIG "寨裡人都說﹐見過血的手就洗不乾淨了……",
});
string *STAGE3 = ({
    "$N掙扎著坐起身來﹐朝$n磕了個頭﹕" HIG "@﹐搶來的那些銀子……我一兩一兩還回去。",
    "$N握了握拳頭﹐像是不信自己還活著﹕" HIG "這條命是@撿回來的﹐往後再不碰刀了。",
    "$N低著頭﹐一個字一個字地道﹕" HIG "騾車上那老頭的模樣我記得﹐我去他家裡磕頭賠罪。",
    "$N抹了把臉上的血污﹐聲音也穩了﹕" HIG "回去就帶著婆娘娃兒下山﹐種地也好﹐挑擔也好。",
    "$N說著說著竟哽咽起來﹕" HIG "在黑風寨那幾年﹐夜裡就沒睡踏實過……",
});

void create()
{
    seteuid(getuid());
    set_name("嘍囉", ({ "lackey" }));
    set_race("human");
    set_class("commoner");
    set_level(5);
    set("gender", "male");
    set("age", 32);
    set("long", @LONG
一個渾身血污的漢子蜷在路旁的草叢裡，胸前、腿上幾道刀口還在滲血，看衣著是黑風寨的嘍囉。他的嘴唇乾裂發白，眼睛半睜半閉，也不知還能撐多久。
LONG
    );
    // 任務 NPC：不可被通靈之術附身（使用者指示，2026-12-21）。
    set("no_slave", 1);
    set("chat_chance", 3);
    set("chat_msg", ({
        (: message_vision, CYN "$N捂著胸前的傷處﹐低低呻吟了幾聲。\n" NOR, this_object() :),
    }));
    set_power("C");
    setup();
    carry_object("/obj/area/obj/cloth")->wear();
}

// 對方是比丘尼就喊師太，其餘喊大師。
private string title_of(object me)
{
    return me->query("gender") == "female" ? "師太" : "大師";
}

private string pick(string *lines, int stage)
{
    string *bag = bags[stage];
    string s;

    if( !arrayp(bag) || !sizeof(bag) ) bag = lines + ({});
    s = bag[random(sizeof(bag))];
    bags[stage] = bag - ({ s });
    return s;
}

private void speak(object me)
{
    string s;

    if( life < 30 ) s = pick(STAGE1, 1);
    else if( life < SAFE_LIFE ) s = pick(STAGE2, 2);
    else s = pick(STAGE3, 3);
    // 帶話的句子：前段不上色、說的話綠色、不加引號（使用者指示，2026-12-27）。
    message_vision(replace_string(s, "@", title_of(me)) + "\n" NOR, this_object(), me);
}

/* 玩家念大悲咒（/daemon/skill/mercy_magic.c 轉過來）。 */
int quest_mercy(object me)
{
    if( done ) return notify_fail("他已經不需要了。\n");
    if( objectp(healer) && healer != me )
        return notify_fail("已經有人在替他念咒了。\n");
    if( me->query_score("cultivation") < COST )
        return notify_fail("你的禪定修為不足﹐念不動大悲咒。\n");
    me->gain_score("cultivation", -COST);
    message_vision(HIY "$N單掌當胸低誦大悲咒﹐一圈金光自掌心化開﹐落在$n身上。\n" NOR, me, this_object());
    if( !objectp(healer) ) {
        healer = me;
        life = 5;
        ticks = 0;
        remove_call_out("bleed");
        call_out("bleed", TICK);
    }
    life += 8;
    if( life > 100 ) life = 100;
    if( ticks == 0 && !find_call_out("first_words") ) call_out("first_words", 1, me);
    return 1;
}

void first_words(object me)
{
    if( objectp(me) && !done ) speak(me);
}

void bleed()
{
    if( done ) return;
    if( !objectp(healer) ) { healer = 0; return; }   // 救的人下線了：傷勢停在原處，等下一個人
    ticks++;
    life -= 3 + random(4);
    if( life <= 0 ) { pass_away(); return; }
    if( ticks >= SAVE_TICKS && life >= SAFE_LIFE ) { recover(); return; }
    if( ticks % 2 == 0 ) speak(healer);
    call_out("bleed", TICK);
}

void pass_away()
{
    done = 1;
    message_vision(CYN "$N胸口起伏了幾下﹐終於不動了。\n" NOR, this_object());
    if( objectp(healer) ) healer->set("bonze_adv/mercy_failed", 1);
    call_out("leave_world", 1);
}

void recover()
{
    done = 1;
    healer->set("bonze_adv/mercy_magic", 2);
    message_vision(CYN "$N撐著路旁的樹站了起來﹐朝$n重重磕了三個頭。\n" NOR, this_object(), healer);
    call_out("thank", TICK, healer);
}

void thank(object me)
{
    command("say " + title_of(me) + "的恩情﹐我記一輩子。");
    call_out("go_away", TICK);
}

void go_away()
{
    message_vision(CYN "$N一瘸一拐地沿著碎石路往西北去了。\n" NOR, this_object());
    call_out("leave_world", 0);
}

void leave_world()
{
    destruct(this_object());
}
