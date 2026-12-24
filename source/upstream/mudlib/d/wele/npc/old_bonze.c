// /d/wele/npc/old_bonze.c — 白象寺 NPC：山門的老和尚（舊站人物 Old bonze）。
// 收香火錢：不是白象寺弟子的人，給他 100 silver 才放進寺（舊站規矩，使用者同意，2026-12-24）；
// 擋人的寫法在山門（gate.c 的 valid_leave）。
// 區域文件見 docs/AREA_WELE.md。

#include <npc.h>
inherit F_VILLAGER;

#define FEE 10000   // 一百兩銀子（錢的 value() 以文計）

void create()
{
    seteuid(getuid());
    set_name("老和尚", ({ "old bonze", "bonze", "monk" }));
    set_race("human");
    set_class("monk");
    set_level(40);
    set("gender", "male");
    set("age", 80);
    set("attitude", "peaceful");
    set("long", "一個鬚眉皆白的老和尚，守在山門邊的功德箱旁，雙目半開半闔，像是睡著了，香客從他面前經過，他卻都看得清清楚楚。\n");
    set("custom_faction", "bonze.wele");
    set("chat_chance", 2);
    set("chat_msg", ({
        (: command, "emote 撥著手中的念珠﹐口中低聲唸佛。" :),
        (: command, "say 施主遠道而來﹐隨喜些香火﹐也是一份功德。" :),
    }));
    set_power("A");
    setup();
    carry_object("/d/wele/npc/obj/monk_robe")->wear();
}

int accept_object(object who, object ob)
{
    if( !ob->query("money_id") ) return 0;
    if( who->query("custom_faction") == "bonze.wele" ) {
        command("say 自家弟子﹐不必破費﹐收起來吧。");
        return 0;
    }
    if( who->query_temp("wele/donated") ) {
        command("say 施主的香火錢方才已經收過了﹐請進吧。");
        return 0;
    }
    if( ob->value() < FEE ) {
        command("emote 看了看錢﹐又看了看你﹐微微搖頭。");
        return 0;
    }
    who->set_temp("wele/donated", 1);
    call_out("thank", 0, who);
    return 1;
}

void thank(object who)
{
    if( !objectp(who) || environment(who) != environment() ) return;
    command("emote 合十還禮﹐將錢投進功德箱裡。");
    command("say 阿彌陀佛﹐施主請進。");
}
