// /d/longan/npc/chang_li.c — 龍安 NPC：「五鬼槍」張歷（舊站人物）。張家家主；傳斷魂槍法（拿龍骨槍來當拜師禮，舊站）。設計見 docs/martial_arts/龍安_三套武功.md。屠龍居是他的書房。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;

#define TICK    2
#define ART   "soul-severing pike"
#define BONE    "/d/npc/obj/dragon_bone_pike"
#define ASKED   "longan_arts/pike_asked"   // 玩家 temp：問過張歷，張天雲才肯說
#include "/d/longan/npc/arts_quest.h"

void create()
{
    seteuid(getuid());
    set_name("張歷", ({ "chang li", "chang", "li" }));
    set("nickname", "五鬼槍");
    set_race("human");
    set_class("fighter");
    set_level(60);
    set("gender", "male");
    set("age", 56);
    set("attitude", "peaceful");
    set("long", "張家的當家，一身黑醬色的馬褂，臉孔瘦削，兩頰深陷，一雙眼睛卻精光四射。說話不急不徐，手指卻總在桌沿上敲著，像在數什麼。\n");
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 端起茶碗吹了吹，眼角餘光掃過廳門外。" :),
        (: command, "say 龍家的杖再硬，也硬不過老夫的槍。" :),
        (: command, "say 屠龍居沒有老夫的話，誰也不許進去。" :),
    }));
    set_skill(ART, 150);   // 自家的斷魂槍法；手寫的技能不會被強度蓋掉
    map_skill("pike", ART);
    map_skill("twohanded pike", ART);
    set_power("S");
    setup();
    carry_object("/d/longan/npc/obj/steel_short_spear")->wield("pike");
    carry_object("/d/npc/obj/black_mandarin_jacket")->wear();
}

// ------------------------------------------------------------------
// 斷魂槍法（舊站）：say 斷魂槍法 → 要「拜師之禮」；張天雲透露是龍骨槍；拿龍骨槍來就傳。
// ------------------------------------------------------------------
int knows_art(object who)
{
    return who->query_skill(ART, 1) > 0 || who->query_learn(ART) > 0;
}

void relay_say(object who, string msg)
{
    if( !userp(who) || aq_busy(who) || !aq_has(msg, "斷魂槍法") ) return;
    if( knows_art(who) ) {
        aq_start_lines(who, ({ ({ "say", "老夫的槍法都教給你了﹐還要什麼﹖", 0 }) }));
        return;
    }
    if( !SKILL_D(ART)->valid_learn(who) ) {
        aq_start_lines(who, ({
            ({ "cyn", "$N瞇起眼睛打量了$n半晌﹐手指在桌沿上敲了兩下。", 1 }),
            ({ "say", "你連槍都還拿不穩﹐學什麼斷魂槍法﹖", 0 }),
        }));
        return;
    }
    who->set_temp(ASKED, 1);
    aq_start_lines(who, ({
        ({ "say", "想跟老夫學槍嗎﹖沒問題啊。", 1 }),
        ({ "say", "不過﹐這拜師之禮你自己想看看吧。", 0 }),
    }));
}

int accept_object(object who, object ob)
{
    if( !userp(who) || base_name(ob) != BONE ) return 0;
    if( aq_busy(who) ) return notify_fail(name() + "正忙著﹐沒空理你。\n");
    if( knows_art(who) ) return notify_fail(name() + "擺擺手﹐說槍法已經教給你了。\n");
    if( !SKILL_D(ART)->valid_learn(who) )
        return notify_fail(name() + "看了看龍骨槍﹐又看了看你﹐冷笑說你連槍都還拿不穩。\n");
    call_out("take_pike", 1, ob);
    aq_start_lines(who, ({
        ({ "emote", "接過龍骨槍﹐手指從槍桿一路摸到槍頭﹐半晌說不出話來。", 1 }),
        ({ "say", "好槍 ... 好槍﹗", 1 }),
        ({ "say", "你既有這份心意﹐老夫這套斷魂槍法就傳給你。", 1 }),
        ({ "cyn", "$N提起短槍﹐抖、扎、撥、挑﹐把斷魂槍法一招一式地演給$n看。", 1 }),
        ({ "call", "teach_art", 0 }),
    }));
    return 1;
}

void take_pike(object ob)
{
    if( objectp(ob) ) destruct(ob);
}

void teach_art(object who)
{
    who->delete_temp(ASKED);
    aq_teach(who, ART);
}
