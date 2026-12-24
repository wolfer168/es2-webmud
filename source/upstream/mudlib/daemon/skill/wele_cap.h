// /daemon/skill/wele_cap.h — 白象寺武功共用：佛武雙修的上限。
// 設計見 docs/martial_arts/白象寺_門派設計.md 第二節「佛武雙修」（使用者定案，2026-12-23）。
//
// 本門五項武功（羅漢降魔功、千葉掌法、杞庸火焰刀、區冥杖法、杞庸步法）最多練到
// 「善想禪要目前等級 + 10」，技能系統會再和這項武功自己的個人上限取較低的。
// NPC 不受限制（銅羅漢、方丈等）。
//
// 用法：#define WELE_ART_KEY "buddha hands"、#define WELE_ART_NAME "千葉掌法"，再 #include 這個檔。

#ifndef WELE_ART_NAME
#define WELE_ART_NAME "這門武功"
#endif

int query_skill_cap(object me)
{
    if( !objectp(me) || !userp(me) ) return 0;
    return me->query_skill("absorption", 1) + 10;
}

/* 卡在佛武雙修的上限時提醒一句（不提等級）；同一項武功十分鐘內只提醒一次。
 * 傳回 0：照常不累積點數。 */
int query_learn_at_cap(object me)
{
    int own;

    if( !objectp(me) || !userp(me) ) return 0;
    own = me->query("skill_cap/" + WELE_ART_KEY);
    // 卡住的是武功自己的天賦上限、不是佛法時不提醒。
    if( own > 0 && own <= query_skill_cap(me) ) return 0;
    if( me->query_temp("wele_cap_msg/" + WELE_ART_KEY) > time() ) return 0;
    me->set_temp("wele_cap_msg/" + WELE_ART_KEY, time() + 600);
    tell_object(me, "你的佛法修為不足﹐" + WELE_ART_NAME + "再難精進。\n");
    return 0;
}
