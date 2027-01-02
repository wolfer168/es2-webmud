// /d/tianshan/npc/liuh_qingqing.c — 天山 NPC：柳清清（X2 小木屋）。
//
// 玩家走進小木屋，她說最近要祭奠爺爺；玩家把供品（id gong，風城小販賣）交給她，她就把人送進內堂（靈堂）。
// 柳家拳法（使用者指示，2027-01-01：加回舊站蛇膽路線）：收下風城李儒寫的信，就把柳家拳法傳給玩家，
// 不限種族、職業、門派（舊站 es2_pal〈Quest--柳家拳法〉）；對話照舊站原文，每句隔 1 tick。已經會的不收信。

#include <npc.h>
#include <ansi.h>

inherit F_VILLAGER;

#define HALL  "/d/tianshan/hall"
#define TICK  2   // 1 tick 約 2 秒
#define BUSY  "liuh_ken/note"

void create()
{
    seteuid(getuid());
    set_name("柳清清", ({ "liuh qingqing", "liuh", "qingqing" }));
    set_race("human");
    set_class("commoner");
    set_level(5);
    set("gender", "female");
    set("age", 18);
    set("long", "柳家的後人，跟柳東蘆是遠親，一身素淨的布衣，眉眼間帶著幾分書卷氣。屋裡屋外打理得一塵不染，看得出對家裡的先人十分敬重。\n");
    set_skill("unarmed", 10);
    set_skill("dodge", 10);
    set_skill("parry", 10);
    // 任務 NPC：不可被通靈之術附身（使用者指示，2026-12-21）。
    set("no_slave", 1);
    set_power("C");
    setup();
}

// 玩家走進來，過 1 tick 說一句。
void init()
{
    object who = this_player();

    ::init();
    if( objectp(who) && userp(who) ) call_out("greet", TICK, who);
}

void greet(object who)
{
    if( !objectp(who) || environment(who) != environment() ) return;
    command("say 你好啊，我最近要祭奠我爺爺了。");
}

// 收下供品：收下後送進內堂。李儒的信另外處理（accept_note）。
int accept_note(object who, object ob);
int accept_object(object who, object ob)
{
    if( ob->query("liuh_ken_note") ) return accept_note(who, ob);
    if( !ob->id("gong") ) {
        command("say 這東西我用不上，多謝你的好意。");
        return 0;
    }
    call_out("send_in", 0, who, ob);
    return 1;
}

void send_in(object who, object ob)
{
    if( objectp(ob) ) destruct(ob);
    if( !objectp(who) || environment(who) != environment() ) return;
    message_vision("$N點了點頭，將$n送進內堂。\n", this_object(), who);
    if( who->move(HALL) )
        message("vision", replace_string("$N被柳清清領了進來。", "$N", who->name()) + "\n", environment(who), who);
}

// ------------------------------------------------------------------
// 李儒的信 → 柳家拳法。收下的信刪掉。
// ------------------------------------------------------------------
int accept_note(object who, object ob)
{
    if( who->query_skill("liuh-ken", 1) || who->query_learn("liuh-ken") ) {
        command("say 這東西我用不上，多謝你的好意。");
        return 0;
    }
    if( query_temp(BUSY) ) return 0;
    set_temp(BUSY, 1);
    call_out("drop_note", 1, ob);
    call_out("teach", 1, who, 0);
    return 1;
}

void drop_note(object ob)
{
    if( objectp(ob) && environment(ob) == this_object() ) destruct(ob);
}

void teach(object who, int step)
{
    if( !objectp(who) || environment(who) != environment() ) {
        delete_temp(BUSY);
        return;
    }
    switch( step ) {
    case 0: command("emote 讀了一下信。"); break;
    case 1: message_vision("$N道﹕" HIG "原來是爺爺的恩人讓你來的。" NOR "\n", this_object()); break;
    case 2: message_vision("$N嘆道﹕" HIG "爺爺年前就已經歸天了...." NOR "\n", this_object()); break;
    case 3: command("say 這樣吧﹐這套強身健體的拳法就傳給您吧...."); break;
    default:
        delete_temp(BUSY);
        command("emote 演示了一遍柳家拳。");
        if( !who->query_learn("liuh-ken") )
            who->improve_skill_exact("liuh-ken", 1);
        return;
    }
    call_out("teach", TICK, who, step + 1);
}
