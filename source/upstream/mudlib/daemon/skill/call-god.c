/*---
description: 引神篇（call-god）—— 上清觀的神術咒術，可 enable 在咒術（spells）。
             設計見 docs/martial_arts/上清觀_引神篇.md（使用者定案，2026-12-11）。
             目前不開放收徒，僅提供 NPC 使用（正閒道長、上清觀道士）。
---*/
#include <ansi.h>

inherit SKILL;

private void create()
{
    seteuid(getuid());
    DAEMON_D->register_skill_daemon("call-god");
    setup();
}

string type() { return "spell"; }
int valid_enable(string usage) { return usage == "spells"; }

// ------------------------------------------------------------------
// 六篇資料（由低到高：餓鬼、畜生、地獄、修羅、菩薩、佛言）
// ------------------------------------------------------------------

#define SPELL_IDS   ({ "hungry", "beast", "hell", "ashura", "bodhisattva", "buddha" })
#define SPELL_NUM   ({ "一", "二", "三", "四", "五", "六" })
#define SPELL_NAME  ({ "「餓 鬼 噬」", "「畜 生 癡」", "「地 獄 現」", \
                       "「修 羅 鬥」", "「菩 薩 滅」", "「佛 言 血 釋」" })
#define SPELL_COLOR ({ BLU, MAG, HIR, RED, HIW, HIM })
#define SPELL_LEVEL ({ 0, 20, 40, 60, 80, 100 })
#define SPELL_PCT   ({ 10, 15, 30, 35, 60, 75 })
#define SPELL_STAT  ({ "sen", "kee", "gin", "kee", "kee", "kee" })
#define SPELL_DELAY ({ 1, 1, 2, 2, 2, 3 })
// 施法損耗：精／氣／神
#define COST_GIN    ({ 0, 0, 10, 0, 0, 0 })
#define COST_KEE    ({ 0, 5, 0, 20, 30, 30 })
#define COST_SEN    ({ 10, 10, 20, 30, 50, 75 })

string *hit_lines = ({
    "一陣悽厲的嗚咽自地底傳來﹐數隻咽喉細如針孔的餓鬼鑽出地面﹐張著黑洞洞的大口啃向$n的神魂﹐$n只覺腦中空了一塊﹗",
    "一陣腥臊之氣撲面而來﹐只見無數獸影自四面撲上﹐張口撕咬$n不放﹐$n只覺元氣被一口一口扯去﹐渾渾噩噩﹗",
    "地面轟然裂開一道黑縫﹐赤紅的業火夾著鐵鍊自縫中噴湧而出﹐層層纏上$n的身子﹐燒得$n心神俱焚﹐精神一寸寸成灰﹗",
    "半空中浮起一尊三頭六臂的阿修羅虛影﹐六隻手臂刀槍齊舞﹐如暴雨般劈向$n﹐震得$n氣血翻騰﹐元氣大損﹗",
    "一縷金光中浮現出菩薩的法相﹐手中楊柳輕輕一點﹐$n只覺體內的氣血被一點一點消磨殆盡﹐空虛得像被抽乾了根基﹗",
    "一陣陰氣森森的梵音響起﹐只見一尊如來大佛浮在半空之中﹐手掌一翻五指如山般壓向$n﹐結果造成非常可怕的嚴重神術傷﹗",
});

#define MISS_LINE "$n凝神守住心脈﹐那股引來的神威擦身而過﹐終究沒能近身。"

/* 可用英文代號（hungry、beast…）或 1～6 指定。 */
int spell_rank(string spell)
{
    int i;

    if( !stringp(spell) ) return 0;
    spell = replace_string(spell, " ", "_");
    for( i = 0; i < 6; i++ )
        if( spell == SPELL_IDS[i] || spell == sprintf("%d", i + 1) )
            return i + 1;
    return 0;
}

/* 六篇全部都是攻擊咒文（cast 指令在禁止戰鬥的房間會擋下）。 */
int is_attack_spell(string spell) { return spell_rank(spell) > 0; }

// ------------------------------------------------------------------
// 數值
// ------------------------------------------------------------------

/* 咒術傷害：沿用天師道法的咒文強度 = 慧根（wis）的平方 ÷ 10 ＋ 施咒當時的神 ÷ 32。 */
int spell_strength(object me, int sen)
{
    int wis = me->query_attr("wis");
    return wis * wis / 10 + sen / 32;
}

/* 命中率 = 50 ＋ 咒文技巧 × 2（%，限 5～95）；咒文技巧 = 咒術有效等級 ＋ 咒文能力。
 * 神術不吃抗性，所以不扣抗性。練武假人必定命中。 */
int spell_hits(object me, object target)
{
    int chance;

    if( target->query("training_dummy") ) return 1;
    chance = 50 + (me->query_skill("spells") + me->query_ability("spell")) * 2;
    if( chance < 5 ) chance = 5;
    if( chance > 95 ) chance = 95;
    return random(100) < chance;
}

/* 第幾篇的傷害：咒術傷害 × 比例；第四、五、六篇上下浮動 10%。最低 1。 */
int spell_damage(int D, int rank)
{
    int dmg = D * SPELL_PCT[rank-1] / 100;

    if( rank >= 4 ) dmg = dmg * (90 + random(21)) / 100;
    return dmg < 1 ? 1 : dmg;
}

/* 打的屬性：打氣的四篇遇到沒有氣的目標，改打精。 */
string hit_stat(object target, int rank)
{
    string st = SPELL_STAT[rank-1];

    if( st == "kee" && target->query_stat_maximum("kee") <= 0 ) st = "gin";
    return st;
}

// ------------------------------------------------------------------
// 施咒
// ------------------------------------------------------------------

// 施咒前的條件檢查（使用者指示，2026-12-12）：cast 指令在視同下 kill、開打之前先問這裡，
// 精氣神不足、修為不足等施展不出來的情形，就不算對目標出手，不會進入戰鬥。
// 通過才回傳 1；cast_spell() 也用同一套檢查。
varargs int can_cast(object me, string spell, object target)
{
    object *enemies;
    int rank, skill;

    if( me->skill_mapped("spells") != "call-god" )
        return notify_fail("你沒有使用引神篇。\n");
    if( me->is_busy() ) return notify_fail("你現在沒有空施咒。\n");

    rank = spell_rank(spell);
    if( !rank )
        return notify_fail("指令格式﹕cast <咒文名稱> [on <施咒對象>]\n");
    skill = me->query_skill("call-god", 1);
    if( skill < 1 || skill < SPELL_LEVEL[rank-1] )
        return notify_fail("你的引神篇修為還不足以引來這一道神威。\n");

    if( !objectp(target) ) {
        enemies = me->query_enemy();
        if( sizeof(enemies) ) target = enemies[0];
    }
    if( !objectp(target) || target == me || !living(target)
    ||  environment(target) != environment(me) )
        return notify_fail("這裡沒有可施咒的對象。\n");

    if( me->query_stat("gin") < COST_GIN[rank-1]
    ||  me->query_stat("kee") < COST_KEE[rank-1]
    ||  me->query_stat("sen") < COST_SEN[rank-1] )
        return notify_fail("你的精神氣力不足以施展這一篇。\n");
    return 1;
}

varargs int cast_spell(object me, string spell, object target)
{
    object *enemies;
    int rank, sen, D, dmg;
    string st;

    if( !can_cast(me, spell, target) ) return 0;
    rank = spell_rank(spell);
    if( !objectp(target) ) {
        enemies = me->query_enemy();
        if( sizeof(enemies) ) target = enemies[0];
    }

    sen = me->query_stat("sen");
    if( COST_GIN[rank-1] ) me->consume_stat("gin", COST_GIN[rank-1]);
    if( COST_KEE[rank-1] ) me->consume_stat("kee", COST_KEE[rank-1]);
    me->consume_stat("sen", COST_SEN[rank-1]);
    me->fight_ob(target);
    target->fight_ob(me);

    message_vision(HIK "$N口中喃喃念著咒文﹐對著$n施展引神篇第" + SPELL_NUM[rank-1] + "篇"
        NOR + SPELL_COLOR[rank-1] + SPELL_NAME[rank-1] + NOR HIK " ...." NOR "\n",
        me, target, 1);

    if( !spell_hits(me, target) ) {
        message_vision(HIK MISS_LINE NOR "\n", me, target, 1);
    } else {
        D = spell_strength(me, sen);
        dmg = spell_damage(D, rank);
        st = hit_stat(target, rank);
        message_vision(HIK + hit_lines[rank-1] + NOR "\n", me, target, 1);
        // 只扣上限（可隨時間恢復的上限），目前值會被壓到新的上限，不另外再扣。
        target->damage_stat(st, dmg, me);
        if( objectp(target) ) COMBAT_D->report_status(target);
        if( userp(me) ) me->gain_score("combat", 1 + (dmg / 40 > 19 ? 19 : dmg / 40));
    }

    me->start_busy(SPELL_DELAY[rank-1]);
    return 1;
}
