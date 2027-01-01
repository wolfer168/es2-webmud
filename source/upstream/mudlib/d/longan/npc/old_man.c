// /d/longan/npc/old_man.c — 龍安 NPC：老漢（舊站人物，愛喝酒的無腸老人）。傳雨花劍法（拿梨花汾酒來換，舊站）。設計見 docs/martial_arts/龍安_三套武功.md。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;

#define TICK    2
#define ART   "rain-flower sword"
#define BOOK1   "/d/longan/npc/obj/misty_rain_poems_1"
#include "/d/longan/npc/arts_quest.h"

int has_book(object who, string file);

void create()
{
    seteuid(getuid());
    set_name("老漢", ({ "old man", "man" }));
    set_race("human");
    set_class("fighter");
    set_level(50);
    set("gender", "male");
    set("age", 68);
    set("attitude", "peaceful");
    set("long", "一個乾瘦的老頭，蹲在土屋門口曬太陽，一身酒氣隔老遠就聞得到。看他走路搖搖晃晃，一雙眼睛卻清亮得很，手指又長又穩。\n");
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 搖了搖手裡的空酒葫蘆，咂了咂嘴。" :),
        (: command, "say 好酒難求啊 ... 這鎮上的酒，淡得跟水一樣。" :),
        (: command, "emote 拿一根竹枝在地上比劃了幾下，又隨手扔了。" :),
    }));
    set_skill(ART, 150);   // 老漢自己的左手劍
    map_skill("secondhand sword", ART);
    set_power("A");
    setup();
}

// ------------------------------------------------------------------
// 雨花劍法（舊站）：拿王秀才的梨花汾酒來，教入門、送【煙雨詩錄（上卷）】。
// 書弄丟了再拿一瓶酒來，老漢會再給一本上卷。下卷放哪裡之後再定（使用者指示，2027-01-01）。
// ------------------------------------------------------------------
int knows_art(object who)
{
    return who->query_skill(ART, 1) > 0 || who->query_learn(ART) > 0;
}

int accept_object(object who, object ob)
{
    if( !userp(who) || !ob->query("longan_pear_wine") ) return 0;
    if( aq_busy(who) ) return notify_fail(name() + "正忙著﹐沒空理你。\n");

    if( !knows_art(who) ) {
        call_out("take_wine", 1, ob);
        aq_start_lines(who, ({
            ({ "act", "接過汾酒﹐一愣﹐說﹕這要怎麼喝﹖", 1 }),
            ({ "act", "想了想說﹕來﹐武功先教你﹐教完了我再慢慢想。", 1 }),
            ({ "emote", "打了一個哈欠。", 1 }),
            ({ "cyn", "$N隨手抽出把短劍換到左手﹐醉步踉蹌地演示了幾招。", 1 }),
            ({ "call", "teach_art", 0 }),
            ({ "act", "忽然一停手﹐笑道﹕剩下的都在這本書裏﹐拿回去自己讀。", 0 }),
            ({ "call", "give_book1", 0 }),
        }));
        return 1;
    }
    if( !has_book(who, BOOK1) ) {
        call_out("take_wine", 1, ob);
        aq_start_lines(who, ({
            ({ "act", "接過汾酒﹐瞪了$n一眼﹕書呢﹖弄丟了﹖", 1 }),
            ({ "emote", "嘆了口氣﹐在懷裡掏了半天。", 0 }),
            ({ "call", "give_book1", 0 }),
        }));
        return 1;
    }
    return notify_fail(name() + "擺擺手﹕書都給你了﹐酒你自己留著喝吧。\n");
}

int has_book(object who, string file)
{
    foreach(object ob in all_inventory(who))
        if( base_name(ob) == file ) return 1;
    return 0;
}

void take_wine(object ob)
{
    if( objectp(ob) ) destruct(ob);
}

void teach_art(object who)
{
    aq_teach(who, ART);
}

void give_book1(object who)
{
    object book = new(BOOK1);

    message_vision(CYN "$N從懷裡摸出一本沾著酒漬的詩稿交給$n。\n" NOR, this_object(), who);
    if( !book->move(who) ) book->move(environment());
}

