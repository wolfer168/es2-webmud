// /d/rongfu/npc/rong_shi_guo.c — 榮府 NPC：榮世國（Rong shi guo），坐在大廳。
/*
LEGACY NPC. 名稱、英文 ID、敘述、年紀、性別、種族、裝備取自舊站畫面紀錄（DOCUMENTED，
docs/LEGACY_ROOM_NPC_COMPENDIUM.md；es2tips〈黑道聲望(2)〉）。
放進榮府大廳（使用者定案，2027-01-02）：武者 60 級、強度 A；冥魔杖（唯一）被別人拿走時改拿龍頭柺。
冥王勾玉（乾坤三轉線）與黑道仇恨的任務之後另做。
*/
// 區域文件見 docs/AREA_RONGFU.md；設計頁 rongfu/design/index.html（使用者確認，2027-01-02）。
inherit "/custom/legacy_npc/legacy_npc";

#define SERPENT_CANE "/d/rongfu/npc/obj/serpent_cane"
#define DRAGON_CANE  "/d/rongfu/npc/obj/dragon_head_cane"

void create()
{
    object cane;

    seteuid(getuid());
    set_name("榮世國", ({ "rong shi guo", "rong", "shi guo", "shi", "guo" }));
    set_race("human");
    set_class("fighter");
    set_level(60);
    set("gender", "male");
    set("age", 65);
    set("long",
        "你面前的這位老者身材魁梧﹐雙目有神﹐三縷白鬚整齊的落在胸前。\n"
        "榮家世代在朝為官且身居要職﹐尤其是最近幾年﹐榮家的勢利迅速\n"
        "成長﹐對天朝的軍界政界都有不小的影響。\n");
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("chat_chance", 2);
    set("chat_msg", ({
        (: command, "emote 端起茶碗吹了吹，目光卻始終落在廳門外。" :),
        (: command, "emote 捻著白鬚，若有所思地點了點頭。" :),
    }));
    set_power("A");
    setup();
    carry_object("/d/npc/obj/han_jade_ring")->wear();   // 漢玉戒指
    carry_object("/d/rongfu/npc/obj/dragon_cloth")->wear();   // 蟠龍朝服
    carry_object("/d/rongfu/npc/obj/jade_hat")->wear();   // 綠玉頂戴
    // 冥魔杖是唯一的一把；還在世上被別人拿著時，重生就改拿龍頭柺（照蔚楓的寫法）。
    cane = carry_object(SERPENT_CANE);   // 冥魔杖
    if( !objectp(cane) || environment(cane) != this_object() )
        cane = carry_object(DRAGON_CANE);   // 龍頭柺
    if( objectp(cane) ) cane->wield("twohanded staff");
}
