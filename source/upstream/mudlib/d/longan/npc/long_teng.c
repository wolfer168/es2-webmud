// /d/longan/npc/long_teng.c — 龍安 NPC：「擎天一杖」龍騰（舊站人物）。龍家家主；傳龍頭杖法（拿斷魂槍來換，舊站）。設計見 docs/martial_arts/龍安_三套武功.md。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;

#define TICK    2
#define ART   "dragon-head staff"
#define SPEAR   "/d/longan/npc/obj/spear_of_slaying"
#include "/d/longan/npc/arts_quest.h"

void create()
{
    seteuid(getuid());
    set_name("龍騰", ({ "long teng", "long", "teng" }));
    set("nickname", "擎天一杖");
    set_race("human");
    set_class("fighter");
    set_level(60);
    set("gender", "male");
    set("age", 58);
    set("attitude", "peaceful");
    set("long", "龍家的當家，鬚髮花白，腰桿卻挺得筆直。他站在大廳正中，往那兒一站便像釘在地上一般，兩條手臂粗得像老樹根，是使了一輩子長杖的手。\n");
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 撫著武器架正中那一格空位，臉色沉了下來。" :),
        (: command, "say 張家那幾桿槍，老夫還沒放在眼裡。" :),
        (: command, "say 年輕人都愛使刀使劍，誰還肯下苦功練杖？" :),
    }));
    set_skill(ART, 150);   // 自家的龍頭杖法；手寫的技能不會被強度蓋掉
    map_skill("staff", ART);
    map_skill("twohanded staff", ART);
    set_power("S");
    setup();
    carry_object("/d/longan/npc/obj/copper_staff")->wield("twohanded staff");
    carry_object("/d/longan/npc/obj/buskins")->wear();
}

// ------------------------------------------------------------------
// 龍頭杖法（舊站）：say 龍頭杖法 → 要斷魂槍；拿斷魂槍來就傳。
// ------------------------------------------------------------------
int knows_art(object who)
{
    return who->query_skill(ART, 1) > 0 || who->query_learn(ART) > 0;
}

void relay_say(object who, string msg)
{
    if( !userp(who) || aq_busy(who) || !aq_has(msg, "龍頭杖法") ) return;
    if( knows_art(who) ) {
        aq_start_lines(who, ({ ({ "say", "老夫的杖法你已經會了﹐好好練就是﹐還來問什麼﹖", 0 }) }));
        return;
    }
    if( !SKILL_D(ART)->valid_learn(who) ) {
        aq_start_lines(who, ({
            ({ "cyn", "$N上下打量了$n一眼﹐搖了搖頭。", 1 }),
            ({ "say", "你的杖法根基太淺﹐老夫教了你也接不住。", 0 }),
        }));
        return;
    }
    aq_start_lines(who, ({ ({ "say", "想學嗎﹖拿斷魂槍來﹐老夫就跟你切磋切磋。", 0 }) }));
}

int accept_object(object who, object ob)
{
    if( !userp(who) || base_name(ob) != SPEAR ) return 0;
    if( aq_busy(who) ) return notify_fail(name() + "正忙著﹐沒空理你。\n");
    if( knows_art(who) ) return notify_fail(name() + "擺擺手﹐說杖法你已經會了。\n");
    if( !SKILL_D(ART)->valid_learn(who) )
        return notify_fail(name() + "看了看斷魂槍﹐又看了看你﹐搖頭說你的杖法根基太淺。\n");
    call_out("take_spear", 1, ob);
    aq_start_lines(who, ({
        ({ "emote", "接過斷魂槍掂了掂﹐哈哈大笑。", 1 }),
        ({ "act", "笑道﹕來來來﹐咱們來切磋一下老夫的這套杖法。", 1 }),
        ({ "cyn", "$N抄起銅杖﹐一招一式地比劃給$n看﹐杖首點、掃、挑、砸﹐把龍頭杖法的訣竅都教給了$n。", 1 }),
        ({ "call", "teach_art", 1 }),
        ({ "emote", "把斷魂槍掛上武器架正中那一格空位﹐退後兩步端詳了半天﹐越看越是得意。", 0 }),
    }));
    return 1;
}

void take_spear(object ob)
{
    if( objectp(ob) ) destruct(ob);
}

void teach_art(object who)
{
    aq_teach(who, ART);
}
