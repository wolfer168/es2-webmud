// /d/snowkeep/npc/yu_lan_jian_yi.c — 舊站 NPC：於蘭兼毅（Yu lan jian yi）。
/*
LEGACY NPC. 名稱、英文 ID、敘述、年紀、性別、種族、裝備取自舊站畫面紀錄（DOCUMENTED，
docs/LEGACY_ROOM_NPC_COMPENDIUM.md）；職業、等級、強度、門派、行為依使用者提供的
「舊有 NPC 待製作清單」（2026-10-15）。尚未放入地圖。
舊站區域：天邪國；房間：—。
門派「天邪派」尚未列入門派武功對照表，先不設門派記號。
放在雪吟莊地牢深處 d/snowkeep/dungeon_e.c（2026-11-06）。
武功與戰鬥行為（使用者定案，2026-11-07）：會天邪神功、天邪神掌；進入戰鬥就擺出天邪掌
（perform unarmed:cele zarn，效果結束再擺）；戰鬥中會發出天邪虎嘯；精氣神或 HP 任一項低於上限的一成時，不論是否戰鬥，每次再加 50 傷害力；
強行催谷天邪神功，精氣神與 HP 全部補滿、傷害力 +50，每次重生最多兩次。
*/
#include <ansi.h>
inherit "/custom/legacy_npc/legacy_npc";

#define SURGE_MAX       2       // 強行催谷的次數（每次重生重新計算）
#define SURGE_RATIO     10      // 精、氣、神、HP 任一項低於上限的百分之幾時恢復（使用者指示，2026-12-05：統一 10%，不論是否戰鬥）
#define RECOVER_DAMAGE  50      // 每次恢復提高的傷害力（使用者指示，2026-12-05：六位 NPC 一致）
#define ROAR_CHANCE     20      // 戰鬥中每次心跳發出天邪虎嘯的機率（%）

void create()
{
    seteuid(getuid());
    set_name("於蘭兼毅", ({ "yu lan jian yi", "yu", "yi" }));
    set("title", "天邪派掌門");
    set("nickname", "武林盟主");
    set_race("human");
    set_class("fighter");
    set_level(70);
    set("gender", "male");
    set("age", 55);
    set("long",
        "於蘭兼毅是當今的武林盟主﹐也是天邪國公獨生子﹐如果你以為他是\n"
        "靠著貴族的身分而獲得武林盟主的地位﹐你可是會大吃一驚的﹐天邪\n"
        "國一向是於蘭宗室掌管武術之秘的一支﹐宗室中的人物在武林之中向\n"
        "來依照武林規矩﹐於蘭兼毅在武林中成名已超過三十年﹐除了執掌天\n"
        "邪派門戶之外﹐也和武林中另外五位奇人合稱「六賢」。\n");
    set_skill("force", 200);
    set_skill("celestial force", 200);
    set_skill("unarmed", 200);
    set_skill("celestial palm", 200);
    map_skill("force", "celestial force");
    map_skill("unarmed", "celestial palm");
    // 精、氣、神固定為 3000／4000／1500（使用者指示，2026-11-21），不隨強度自動計算。
    set_stat_maximum("gin", 3000);
    set_stat_maximum("kee", 4000);
    set_stat_maximum("sen", 1500);
    set_power("S");
    setup();
    foreach( string st, int v in ([ "gin": 3000, "kee": 4000, "sen": 1500 ]) ) {
        set_stat_effective(st, v);
        set_stat_current(st, v);
    }
    carry_object("/d/snowkeep/npc/obj/brass_hat")->wear();   // 黃呢鐵帽
    carry_object("/d/npc/obj/spider_boots")->wear();   // 玄蛛皂白靴
    carry_object("/d/snowkeep/npc/obj/dragon_armor")->wear();   // 怒龍錦冑
    carry_object("/d/snowkeep/npc/obj/skin_gloves")->wear();   // 鹿皮手套
    carry_object("/d/snowkeep/npc/obj/yulan_military_treatise");   // 【於蘭兵書】（使用者指定，2026-12-04）
}

// ------------------------------------------------------------------
// 戰鬥行為：天邪掌、天邪虎嘯；精氣神或 HP 任一項低於一成時強行催谷天邪神功，最多兩次。
// ------------------------------------------------------------------

private int low_stat(string what)
{
    int max = query_stat_maximum(what);
    return max > 0 && query_stat(what) * 100 < max * SURGE_RATIO;
}

private void surge()
{
    foreach( string what in ({ "gin", "kee", "sen", "HP" }) ) {
        if( query_stat_maximum(what) <= 0 ) continue;
        set_stat_effective(what, query_stat_maximum(what));
        set_stat_current(what, query_stat_maximum(what));
    }
    add_temp("apply/damage", RECOVER_DAMAGE);
    add_temp("yu_lan/surge", 1);
    message_vision(HIR "\n$N雙目一睜﹐強行催谷天邪神功﹐週身骨節格格作響﹐一股霸道的真氣直衝百脈﹐"
        "傷勢竟在轉眼間盡數平復﹐出手更見凌厲！\n\n" NOR, this_object(), 0, 1);
}

static void heart_beat()
{
    ::heart_beat();
    if( !this_object() || !living(this_object()) ) return;

    if( query_temp("yu_lan/surge") < SURGE_MAX && (low_stat("gin") || low_stat("kee") || low_stat("sen") || low_stat("HP")) )
        surge();

    if( !is_fighting() ) return;

    if( is_busy() ) return;
    if( !query_temp("celestial_palm/zarn") )
        perform_action("celestial palm", "cele zarn");
    else if( random(100) < ROAR_CHANCE )
        exert_function("roar");
}
