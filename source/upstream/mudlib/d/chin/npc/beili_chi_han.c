// /d/chin/npc/beili_chi_han.c — 青邪宮 NPC：百里七寒（Beili-chi han），八穴鬼徑第五關中注房。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
// 收到劉愾之寫給他的信，就把行雲舞天腳傳給盜賊（巫首除外）。設計：docs/martial_arts/共通_行雲舞天腳.md（使用者，2026-12-11）。
#include <ansi.h>

inherit "/custom/legacy_npc/legacy_npc";

#define LETTER "/d/chin/npc/obj/letter"
#define DRUNKLEG "drunkleg"
#define PAUSE  2   // 停頓 1 tick

int accept_object(object who, object ob)
{
    if( base_name(ob) != LETTER ) {
        command("say 這東西老叫化用不上，你拿回去吧。");
        return 0;
    }
    if( query_temp("reading_letter") ) {
        command("say 慢著慢著，一個一個來。");
        return 0;
    }
    set_temp("reading_letter", 1);
    call_out("drop_letter", 0, ob);
    call_out("read_letter", 0, who);
    return 1;
}

void drop_letter(object ob)
{
    if( objectp(ob) ) destruct(ob);
}

private int learned(object who)
{
    return who->query_skill(DRUNKLEG, 1) > 0
        || who->query_learn(DRUNKLEG) >= who->skill_threshold(DRUNKLEG, who->skill_entry_level(DRUNKLEG));
}

private int still_here(object who)
{
    if( objectp(who) && environment(who) == environment() && living(this_object()) ) return 1;
    delete_temp("reading_letter");
    return 0;
}

void read_letter(object who)
{
    if( !still_here(who) ) return;
    command("emote 接過信，緩緩將信看完。");
    if( learned(who) ) {
        command("say 老夫的腳法你不是早學去了嗎？愾之的心意，老夫收下了。");
        delete_temp("reading_letter");
        return;
    }
    call_out("think_of_friend", PAUSE, who);
}

void think_of_friend(object who)
{
    if( !still_here(who) ) return;
    command("emote 搖搖頭，嘆了一口氣。");
    command("say 沒想到連愾之兄也……");
    command("say 愾之啊，丐老哥在這裡時時掛念著你呢。");
    command("emote 低下頭，不知在思索些什麼。");
    call_out("check_ankle", PAUSE, who);
}

void check_ankle(object who)
{
    if( !still_here(who) ) return;
    delete_temp("reading_letter");
    message_vision(CYN "$N又看了看$n，蹲下去捻了捻$n的腳踝。\n" NOR, this_object(), who);
    if( !SKILL_D(DRUNKLEG)->valid_learn(who) ) {
        command("emote 搖了搖頭。");
        command("say 可惜，可惜，你這副筋骨走不了老夫這條路。");
        return;
    }
    command("emote 突然興奮地跳了起來。");
    command("say 呵呵！好個愾之，竟幫我找到如此良才！");
    command("say 小朋友，看在愾之的份上，今天老夫就傳你「行雲舞天腳」！");
    message_vision(CYN "$N把行雲舞天腳的步眼與腳法一一比劃給$n看。\n" NOR, this_object(), who);
    who->improve_skill_exact(DRUNKLEG, who->skill_threshold(DRUNKLEG, who->skill_entry_level(DRUNKLEG))
        - who->query_learn(DRUNKLEG));
}

void create()
{
    seteuid(getuid());
    set_name("百里七寒", ({ "beili-chi han", "beili-chi", "beili", "chi", "han" }));
    set("title", "才丐");
    set_race("human");
    set_class("fighter");
    set_level(60);
    set("gender", "male");
    set("age", 67);
    set("long", "一個衣衫襤褸的老叫化，頭髮亂得像一蓬枯草，指間卻還沾著墨漬，桌上那本字帖正是他閒來臨摹的。別看他一副落魄模樣，兩條腿往地上一站，穩得像生了根一般。\n");
    set_skill("drunkleg", 150);
    map_skill("unarmed", "drunkleg");
    // 擊殺者獲得戰場功勳。
    set("bounty", ([ "military service": 600 ]));
    set_power("S");
    setup();
    carry_object("/custom/armor/feet/iron_boots")->wear();   // 鐵丐靴
    carry_object("/obj/area/obj/cloth")->wear();   // 布衣
}
