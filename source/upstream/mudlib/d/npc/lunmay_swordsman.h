// /d/npc/lunmay_swordsman.h — 冷梅莊劍士進階任務的共用進度（使用者定案，2027-01-02）。
// 冷梅莊古大叔、五堂鎮楊子陵、榮府歐陽鐘、冷梅莊梅夫人、梅影風共用；劍士特效在 daemon/skill/lunmay.c。
// 設計見 docs/martial_arts/冷梅莊_劍士進階.md；對話照舊站劍士任務紀錄。
//
// 進度記在玩家 lunmay_swordsman/stage（永久，下線保留）：
//   1 古大叔託付，要你去找楊師兄     2 楊子陵說出蛇膽與榮府
//   3 蛇膽交給歐陽鐘，還沒付錢       4 付了五十兩黃金，拿到九轉冰心丹
//   5 梅夫人服藥，給了寒梅玉珮       6 梅影風點撥劍法，成為冷梅莊劍士
//
// 物品路徑（蛇膽、九轉冰心丹、寒梅玉珮）由各 NPC 自己定義，物品擺放檢查才認得出是哪一區在用。
// 用法：先 #include "/d/npc/storm_chaser.h"（借用它的 sc_start_lines 等說話節奏），再 #include 這個檔。

#define LS_STAGE     "lunmay_swordsman/stage"
#define LS_FACTION   "fighter.lunmay"

int ls_stage(object me) { return me->query(LS_STAGE); }

void ls_set_stage(object me, int n) { me->set(LS_STAGE, n); }

int ls_disciple(object me) { return userp(me) && me->query("custom_faction") == LS_FACTION; }

/* 古大叔開口的條件：冷梅劍法、傲梅暗劍訣、梅影身法、七巧如意手、寒梅心法都練到自己的天賦上限。 */
int ls_qualified(object me)
{
    string sk;

    if( !ls_disciple(me) ) return 0;
    foreach(sk in ({ "lunmay", "advance_lunmay", "mayin", "seven", "hainmay force" })) {
        if( me->query_skill(sk, 1) <= 0 ) return 0;
        if( me->query_skill(sk, 1) < me->restored_skill_cap(sk) ) return 0;
    }
    return 1;
}

/* 把東西交到玩家手上；拿不動就放在地上。 */
void ls_hand_over(object me, string file)
{
    object ob = new(file);

    if( !ob->move(me) ) ob->move(environment(me));
}
