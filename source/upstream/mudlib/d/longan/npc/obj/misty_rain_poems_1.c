// /d/longan/npc/obj/misty_rain_poems_1.c — 【煙雨詩錄（上卷）】（老漢傳雨花劍法時送的書，舊站）。
// 條件與上限照舊站：讀書 90、古文 90；讀到讀書 120、雨花劍法 90。設計見 docs/martial_arts/龍安_三套武功.md。
#include <ansi.h>

inherit ITEM;
inherit F_STUDY;

void create()
{
    set_name("【煙雨詩錄（上卷）】", ({ "misty rain poems", "poems", "book" }));
    set_weight(300);
    set("unit", "本");
    set("value", 100);
    set("long", "一本手抄的詩稿，紙頁被酒漬染得斑斑駁駁，寫的都是江南的雨、落花和酒；\n"
        "字跡忽大忽小，有些句子旁邊畫著左手持劍的小人，一筆一劃像是比劃出來的。\n");
    set("required/skill", (["literate": 90, "archaic attainment": 90]));
    set("content", (["literate": 120, "rain-flower sword": 90]));
    setup();
}
