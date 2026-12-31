// /d/longan/npc/tower_bonze.c — 龍安 NPC：鎮塔僧。在妖塔門前練功、看守的和尚（舊站：塔前有兩組和尚，四個一組）。
// ID 用 bonze（使用者指示，2026-12-31：遊戲中的和尚一律叫 bonze）。
// 切磋（使用者指示，2026-12-31）：fight 一律接，可以同時找四個人一起打，打完再找也接。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("鎮塔僧", ({ "tower bonze", "bonze" }));
    set_race("human");
    set_class("monk");
    set_level(30);
    set("gender", "male");
    set("age", 40);
    set("attitude", "peaceful");
    set("long", "一個身材精壯的中年和尚，灰布僧袍的袖子紮得緊緊的，在塔門前一遍又一遍地打著拳，偶爾抬頭望一眼那座黑塔，嘴裡便念一聲佛號。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "say 阿彌陀佛，施主，塔裡不是好玩的地方。" :),
        (: command, "emote 收拳立定，對著塔門合十念了一聲佛號。" :),
        (: command, "say 貧僧幾個在這裡守了好些年了，進去的人多，出來的人少。" :),
    }));
    set_power("B");
    setup();
}

// 塔前的和尚拿切磋當練功：誰來討教都接，幾個人一起上、一個人連找幾位也接。
// 沒在打的時候先把精氣神補滿，免得以「喘口氣」推掉（F_FIGHTER 的預設會推掉）。
int accept_fight(object ob)
{
    if( !is_fighting() ) {
        foreach( string st in ({ "gin", "kee", "sen" }) ) {
            set_stat_effective(st, query_stat_maximum(st));
            set_stat_current(st, query_stat_maximum(st));
        }
        command("emote 收拳合十。");
        command("say 阿彌陀佛﹐施主請。");
    } else
        command("emote 架開對手的來勢﹐側身讓出一個空檔。");
    return 1;
}
