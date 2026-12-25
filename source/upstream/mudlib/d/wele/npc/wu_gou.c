// /d/wele/npc/wu_gou.c — 白象寺 NPC：藏經閣首座 無垢（新做，使用者確認人物名單，2026-12-24）。
// 無念大師的師弟，看守藏經閣；被問起空書格只說「火後能救回來的都在這裡了」（伏筆，日後放祕笈）。
// 區域文件見 docs/AREA_WELE.md。

#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("無垢", ({ "wu-gou", "wu", "gou", "wu gou" }));
    set("title", "藏經閣首座");
    set_race("human");
    set_class("monk");
    set_level(55);
    set("gender", "male");
    set("age", 66);
    set("attitude", "peaceful");
    set("long", "一個清瘦的老僧，眼角皺紋極深，手指上沾著墨漬，正就著窗光一字一字地抄補經卷。\n");
    set("custom_faction", "bonze.wele");
    set("chat_chance", 2);
    set("chat_msg", ({
        (: command, "emote 提筆蘸了蘸墨﹐低頭繼續抄經。" :),
        (: command, "emote 望著架上那幾格空空的木籤﹐出神了好一會兒。" :),
    }));
    set_power("A");
    setup();
    carry_object("/d/wele/npc/obj/monk_robe")->wear();
}

void accept_inquiry(object me, string key)
{
    if( strsrch(key, "書") != -1 || strsrch(key, "經") != -1 || strsrch(key, "天火") != -1 || strsrch(key, "火") != -1 )
        command("say 火後能救回來的﹐都在這裡了。");
    else if( strsrch(key, "護法") != -1 )
        command("say 《護法論》就擱在架上﹐殘了大半﹐方丈要你讀﹐你便好好讀。");
    else command("emote 抬頭看了你一眼﹐又低頭抄經去了。");
}
