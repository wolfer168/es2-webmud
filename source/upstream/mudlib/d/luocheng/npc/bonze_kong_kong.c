// /d/luocheng/npc/bonze_kong_kong.c — 羅城 NPC：「四大皆空」空空和尚，在法壇小院（d/luocheng/altar_yard.c）。
// 心腸軟、相信唸經就能超度一切；功夫不深，要靠隨緣老道的符。收迷羅香與灰色收魂傘，祈福成黃色收魂傘。
// 任務流程與台詞見 soul_umbrella.h、docs/AREA_LUOCHENG.md（使用者定案，2026-12-28）。
// ID 用 bonze，不用 monk（使用者指示，2026-12-28）；職業程式代碼照規定是 monk。

#include <npc.h>
#define UMB_ROLE "bonze"
#include "/d/luocheng/npc/soul_umbrella.h"

void create()
{
    seteuid(getuid());
    set_name("空空和尚", ({ "bonze kong-kong", "bonze", "kong-kong", "kong kong" }));
    set("nickname", "四大皆空");
    set_race("human");
    set_class("monk");
    set_level(20);
    set("gender", "male");
    set("age", 46);
    set("attitude", "peaceful");
    set("long", "一個圓臉的胖和尚﹐僧袍上打了好幾個補丁﹐手裡一串念珠撥得飛快。一雙眼睛笑瞇瞇的﹐說起城裡枉死的人卻又忍不住紅了眼眶。\n");
    set("no_slave", 1);   // 任務 NPC：茅山通靈之術附不上去（CLAUDE.md）
    set("chat_chance", 2);
    set("chat_msg", ({
        (: command, "emote 閉上眼睛﹐低聲唸起往生咒來。" :),
        (: command, "say 阿彌陀佛﹐這許多冤魂無人收殮﹐貧僧看了心裡難過。" :),
        (: command, "emote 偷偷把老道揉掉的符紙撿起來攤平﹐又塞回桌上。" :),
    }));
    set_power("B");
    setup();
}
