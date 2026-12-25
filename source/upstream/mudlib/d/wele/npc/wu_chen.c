// /d/wele/npc/wu_chen.c — 白象寺 NPC：羅漢堂首座 無嗔（新做，使用者確認人物名單，2026-12-24）。
// 無念大師的師弟，性子剛直；武僧的教頭，對本門弟子說些練功的道理。法號沒有姓氏，ID 用法號拼音。
// 區域文件見 docs/AREA_WELE.md。

#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("無嗔", ({ "wu-chen", "wu", "chen", "wu chen" }));
    set("title", "羅漢堂首座");
    set_race("human");
    set_class("monk");
    set_level(60);
    set("gender", "male");
    set("age", 62);
    set("attitude", "peaceful");
    set("long", "一個方面大耳的老僧，兩道濃眉幾乎連成一線，雙手粗得像兩把蒲扇，站在羅漢堂裡，倒像是十八羅漢之外的第十九尊。\n");
    set("custom_faction", "bonze.wele");
    set("chat_chance", 2);
    set("chat_msg", ({
        (: command, "say 拳要練到不想就能出手﹐心要靜到出手前還能收得住﹐這才叫功夫。" :),
        (: command, "say 寺後院底下的銅羅漢﹐每一尊都是一套架子﹐打得過它們﹐才算摸到羅漢降魔功的門道。" :),
        (: command, "emote 負手打量著堂中的羅漢像﹐濃眉微微一皺。" :),
    }));
    set_skill("luohan force", 180);
    set_skill("buddha hands", 180);
    set_skill("chi-yung steps", 180);
    map_skill("force", "luohan force");
    map_skill("unarmed", "buddha hands");
    map_skill("parry", "buddha hands");
    map_skill("dodge", "chi-yung steps");
    set_power("A");
    setup();
    carry_object("/d/wele/npc/obj/monk_robe")->wear();
}
