// /d/wele/npc/reception_monk.c — 白象寺 NPC：知客僧（新做，使用者確認人物名單，2026-12-24）。
// 天王殿的知客僧，迎客、指路；ask monk about 白象寺 會簡單介紹各殿。
// 區域文件見 docs/AREA_WELE.md。

#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("知客僧", ({ "reception monk", "reception", "monk" }));
    set_race("human");
    set_class("monk");
    set_level(20);
    set("gender", "male");
    set("age", 40);
    set("attitude", "peaceful");
    set("long", "一個面目和善的中年僧人，見了香客便合十迎上前去，說話不疾不徐，對寺裡大小殿宇如數家珍。\n");
    set("custom_faction", "bonze.wele");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "say 施主請自便﹐大雄寶殿在練武坪南面﹐方丈平日不見外客。" :),
        (: command, "emote 合十向往來的香客點頭致意。" :),
    }));
    set_power("B");
    setup();
    carry_object("/d/wele/npc/obj/monk_robe")->wear();
}

void accept_inquiry(object me, string key)
{
    if( strsrch(key, "白象寺") != -1 || strsrch(key, "寺") != -1 )
        command("say 本寺前有天王殿、練武坪﹐中有大雄寶殿、羅漢堂﹐後頭是寺後院與藏經閣。施主隨喜便是。");
    else if( strsrch(key, "方丈") != -1 || strsrch(key, "無念") != -1 )
        command("say 方丈清修﹐平日不見外客﹐本寺弟子自然知道方丈在哪裡。");
    else command("say 阿彌陀佛﹐這個貧僧就不清楚了。");
}
