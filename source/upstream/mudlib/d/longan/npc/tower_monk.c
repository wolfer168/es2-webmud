// /d/longan/npc/tower_monk.c — 龍安 NPC：鎮塔僧。在妖塔門前練功、看守的和尚（舊站：塔前有兩組和尚，四個一組）。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("鎮塔僧", ({ "tower monk", "monk" }));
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
