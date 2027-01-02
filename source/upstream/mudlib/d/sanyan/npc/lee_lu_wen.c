// /d/sanyan/npc/lee_lu_wen.c — 三煙谷廢棄驛館：李璐雯（舊站 Li lu wen，畫面上也叫「黑衣女子」）。
// 黑衣老人的女兒，為了救青梅竹馬的康偉（水月村余天山之子，身中巨鳥飛涎的毒）逃婚出門找岩心。
// 不常駐：帶著岩心的人（任務走到 13，或拿著老和尚給的岩心）走進驛館才牽馬進來（見 ../post_house.c）；
// 收到岩心就上馬離開，沒人給就過一陣子自己走。台詞照舊站原句（「夜色」改「山徑盡頭」，使用者同意，2027-01-02）。
// 獎勵：任務線一半機率掉星光指環、一半掉舊銀髮簪（使用者定案，2027-01-02）；老和尚的岩心給蝶舞。

#include <npc.h>
inherit F_VILLAGER;
#include "/d/sanyan/npc/star_quest.h"

#define RING     "/d/sanyan/npc/obj/star_ring"
#define HAIRPIN  "/d/sanyan/npc/obj/old_silver_hairpin"
#define KRIS     "/d/sanyan/npc/obj/butterfly_kris"
#define WAIT     120

void create()
{
    seteuid(getuid());
    set_name("李璐雯", ({ "lee lu wen", "lee", "lu wen", "lu", "wen" }));
    set_race("human");
    set_class("commoner");
    set_level(10);
    set("gender", "female");
    set("age", 18);
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("long", "李璐雯一身黑色勁裝，腰間束著一條窄窄的皮帶，眉目生得極是秀麗，臉上卻風塵僕僕，嘴唇乾得起了皮。她牽著的那匹黑馬汗水淋漓，顯然是一路沒命地趕來。\n");
    set_power("C");
    setup();
    call_out("leave", WAIT);
}

void relay_say(object who, string msg) { }

/* 走進驛館時說的話（舊站原句）。 */
void arrive(object me)
{
    sq_start(me, ({
        ({ "act", "苦笑道﹕他如果死了﹐我還回去做甚麼呢﹖", 1 }),
        ({ "act", "說﹕無論如何我也要找到岩心。", 0 }),
    }));
}

int accept_object(object who, object ob)
{
    int bonze;

    if( !userp(who) || !ob->query("sanyan_rock_core") ) return 0;
    bonze = ob->query("bonze_core");
    if( !bonze && sq_step(who) != 13 )
        return notify_fail(name() + "怔怔地看著你﹐一時不敢伸手來接。\n");
    if( sq_busy(who) ) return notify_fail(name() + "正忙著﹐沒空理你。\n");
    remove_call_out("leave");
    call_out("drop_item", 1, ob);
    if( bonze ) {
        sq_start(who, ({
            ({ "act", "接過岩心﹐激動的說﹕真 ... 真是 ... 太 ... 太謝 ... 謝謝你了。", 1 }),
            ({ "act", "又說﹕康偉哥一定會很開心。", 1 }),
            ({ "act", "眼睛紅紅的說﹕這樣吧﹐這是康偉哥送給我的短刀﹐就送給你了吧 ...", 1 }),
            ({ "call", "give_kris", 1 }),
            ({ "call", "ride_off", 0 }),
        }));
        return 1;
    }
    sq_set(who, 0);
    if( random(2) )
        sq_start(who, ({
            ({ "act", "接過岩心﹐激動的說﹕真 ... 真是 ... 太 ... 太謝 ... 謝謝你了。", 1 }),
            ({ "act", "說﹕不過﹐我也沒有甚麼值錢的東西 ...", 1 }),
            ({ "act", "又說﹕我還是快點回去好了﹐康偉哥已經危在旦夕了。", 1 }),
            ({ "call", "ride_away", 0 }),
            ({ "call", "drop_ring", 0 }),
        }));
    else
        sq_start(who, ({
            ({ "act", "接過岩心﹐激動的說﹕真 ... 真是 ... 太 ... 太謝 ... 謝謝你了。", 1 }),
            ({ "act", "又說﹕康偉哥一定會很開心。", 1 }),
            ({ "act", "又說﹕不過﹐我也沒有甚麼值錢的東西﹐我們以後一定會報答你的 ...", 1 }),
            ({ "call", "ride_away", 0 }),
            ({ "call", "drop_hairpin", 0 }),
        }));
    return 1;
}

void drop_item(object ob)
{
    if( objectp(ob) && environment(ob) == this_object() ) destruct(ob);
}

void give_kris(object me)
{
    object ob = new(KRIS);

    if( objectp(me) && environment(me) == environment() ) {
        message_vision(CYN "$N交給$n一把蝶舞。\n" NOR, this_object(), me);
        if( ob->move(me) ) return;
    }
    ob->move(environment());
}

void ride_away(object me)
{
    message_vision(CYN "$N說完翻身上馬﹐消失在山徑盡頭 ...\n" NOR, this_object());
}

void ride_off(object me)
{
    ride_away(me);
    destruct(this_object());
}

void drop_thing(string file, string msg)
{
    object env = environment();

    if( env ) {
        new(file)->move(env);
        tell_room(env, CYN + msg + "\n" NOR);
    }
    destruct(this_object());
}

void drop_ring(object me)
{
    drop_thing(RING, "不過﹐你注意到一枚戒指一樣的東西在李璐雯上馬之時﹐從她口袋裡掉了出來。");
}

void drop_hairpin(object me)
{
    drop_thing(HAIRPIN, "不過﹐你注意到一樣東西在李璐雯上馬之時﹐從她口袋裡掉了出來。");
}

void leave()
{
    if( objectp(sq_talking) && sq_here(sq_talking) ) { call_out("leave", WAIT); return; }
    if( environment() )
        message_vision(CYN "$N嘆了口氣﹐牽著黑馬走出了驛館。\n" NOR, this_object());
    destruct(this_object());
}
