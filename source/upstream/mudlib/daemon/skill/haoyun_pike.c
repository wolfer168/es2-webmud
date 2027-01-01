/*---
description: 浩雲槍訣（NEW 新版武功寫法）。雪山白蛇洞石壁上的槍訣，只用雙握槍；雲勢連綿、越打越強。
             特殊能力「雲湧」：每打中一槍攢一層雲氣，攻勢等級提高，最多三層，一陣子沒打中就一層層散掉；
             「雲海翻騰」（100 級起）：同時對付兩個以上的對手時，打中後有機會順勢多掃中另一個對手。
             取得：雪嶺村老太婆指點後，到白蛇洞（/d/xueshan/secret_cave）讀石壁領悟。
             設計見 docs/martial_arts/共通_浩雲槍訣.md（使用者定案，2027-01-02）。
---*/
#include <ansi.h>
#include "/std/martial_art.h"

inherit "/std/martial_art";

#define SKILL_ID     "haoyun pike"
#define CLOUD_MAX    3          // 雲湧最多幾層
#define CLOUD_SECS   6          // 多久沒打中，散掉一層
#define CLOUD_LAYERS "haoyun_pike/layers"
#define CLOUD_AMOUNT "haoyun_pike/amount"   // 目前加上的攻勢等級總數（拿掉時照這個扣）
#define CLOUD_HIT    "haoyun_pike/last_hit"
#define CLOUD_DECAY  "haoyun_pike/decaying"
#define SWEEP_LEVEL  100        // 雲海翻騰從幾級起
#define SWEEP_MAX    20         // 雲海翻騰機率上限（%）
#define SWEEP_PCT    60         // 掃中第二人的傷害 %
#define SWEEP_ROUND  "haoyun_pike/sweep_round"

mapping *pike_moves = ({
    ([ "name": "雲起", "attack": 6, "defense": 4, "force": 1, "bonus": 5, "damage_type": "刺傷",
       "action": "$N雙手一沉﹐$w自下路緩緩挑起﹐「雲起」直取$n的$l" ]),
    ([ "name": "蟒纏", "attack": 7, "defense": 4, "force": 1, "bonus": 5, "damage_type": "刺傷",
       "action": "$N槍桿貼著來勢一繞﹐這招「蟒纏」順勢扎向$n的$l" ]),
    ([ "name": "雲堆", "attack": 5, "defense": 5, "force": 2, "bonus": 10, "damage_type": "刺傷",
       "action": "$N槍影一層疊著一層推出﹐正是「雲堆」﹐每一層都刺向$n的$l" ]),
    ([ "name": "翻尾", "attack": 5, "defense": 3, "force": 2, "bonus": 15, "damage_type": "瘀傷",
       "action": "$N拖槍擰身使出「翻尾」﹐槍尾倒撥回來砸向$n的$l" ]),
    ([ "name": "吐信", "attack": 8, "defense": 2, "force": 1, "bonus": 5, "damage_type": "刺傷",
       "action": "$N槍尖微微一抖﹐「吐信」一伸一縮﹐快得看不清來路地刺向$n的$l" ]),
    ([ "name": "浩雲", "attack": 5, "defense": 4, "force": 3, "bonus": 20, "damage_type": "刺傷",
       "action": "$N長嘯一聲雙手推槍﹐「浩雲」滾滾而出﹐鋒芒直扎$n的$l" ]),
});

/* 雲海翻騰：順勢掃中另一個對手的那一記。 */
mapping sweep_move = ([ "name": "雲海翻騰", "attack": 5, "defense": 3, "force": 1, "bonus": 0,
    "damage_type": "瘀傷",
    "action": "$N一槍得手﹐雙手順勢一擰﹐槍身如雲海翻騰般橫捲而出﹐連$n的$l也掃了進去" ]);

private void create()
{
    seteuid(getuid());

    art_id    = SKILL_ID;
    art_name  = "浩雲槍訣";
    art_usage = "twohanded pike";
    art_desc  = "雪山白蛇洞石壁上的槍訣，照著白蟒盤身、甩尾的痕跡刻成；"
                + "槍勢一層疊一層，越打越盛。";
    art_bonus = 0;
    art_name_color = HIW;
    moves = pike_moves;

    art_entry        = 20;
    art_entry_reward = 1;
    art_entry_msg    = "你領悟了浩雲槍訣。\n";

    ma_coef  = 10;
    mm_start = 41;
    mm_minus = 40;
    mm_coef  = 10;

    DAEMON_D->register_skill_daemon(SKILL_ID);
    setup();
}

int valid_enable(string usage) { return usage == "twohanded pike"; }

/* ---------------- 雲湧 ---------------- */

/* 每層加的攻勢等級：浩雲槍訣 / 20，至少 1。 */
int cloud_per_layer(object me)
{
    int n = me->query_skill(SKILL_ID, 1) / 20;
    return n < 1 ? 1 : n;
}

private void set_cloud(object me, int layers)
{
    int old, amount;

    old = me->query_temp(CLOUD_AMOUNT);
    amount = layers > 0 ? layers * cloud_per_layer(me) : 0;
    me->add_temp("apply/intimidate", amount - old);
    if( layers > 0 ) {
        me->set_temp(CLOUD_LAYERS, layers);
        me->set_temp(CLOUD_AMOUNT, amount);
    } else {
        me->delete_temp(CLOUD_LAYERS);
        me->delete_temp(CLOUD_AMOUNT);
    }
}

void cloud_decay(object me)
{
    int layers, wait;

    if( !objectp(me) ) return;
    layers = me->query_temp(CLOUD_LAYERS);
    if( layers <= 0 ) { me->delete_temp(CLOUD_DECAY); return; }
    wait = me->query_temp(CLOUD_HIT) + CLOUD_SECS - time();
    if( wait > 0 ) { call_out("cloud_decay", wait, me); return; }
    set_cloud(me, layers - 1);
    if( layers - 1 > 0 ) {
        me->set_temp(CLOUD_HIT, time());   // 下一層再等一陣子才散
        call_out("cloud_decay", CLOUD_SECS, me);
        return;
    }
    me->delete_temp(CLOUD_DECAY);
    if( environment(me) )
        message_vision(CYN "$N的槍勢漸漸緩了下來。\n" NOR, me);
}

private void cloud_gather(object me)
{
    int layers;

    layers = me->query_temp(CLOUD_LAYERS);
    me->set_temp(CLOUD_HIT, time());
    if( layers < CLOUD_MAX ) {
        set_cloud(me, layers + 1);
        if( layers + 1 == CLOUD_MAX )
            message_vision(CYN "$N槍勢綿綿不絕﹐一槍緊似一槍﹐攻勢如雲海般層層壓了上來。\n" NOR, me);
    }
    if( !me->query_temp(CLOUD_DECAY) ) {
        me->set_temp(CLOUD_DECAY, 1);
        call_out("cloud_decay", CLOUD_SECS, me);
    }
}

/* ---------------- 出招 ---------------- */

void attack_using(object me, object opponent, object weapon)
{
    mapping m;
    object *others;
    int damage, sk, chance;

    if( !opponent ) return;
    if( !objectp(weapon) ) weapon = 0;

    m = pick_move(me);
    damage = COMBAT_D->fight(me, opponent, SKILL_ID, make_action(m, 100), weapon);
    if( !objectp(me) || !living(me) ) return;
    if( damage <= 0 ) return;

    cloud_gather(me);

    /* 雲海翻騰：一回合最多一次。 */
    sk = me->query_skill(SKILL_ID, 1);
    if( sk < SWEEP_LEVEL || !objectp(weapon) || !environment(me) ) return;
    if( me->query_temp(SWEEP_ROUND) == time() ) return;
    others = filter(me->query_enemy(), (: objectp($1) && $1 != $2 && living($1)
        && environment($1) == environment($3) :), opponent, me);
    if( !sizeof(others) ) return;
    chance = sk / 10;
    if( chance > SWEEP_MAX ) chance = SWEEP_MAX;
    if( random(100) >= chance ) return;
    me->set_temp(SWEEP_ROUND, time());
    special_hit(me, others[random(sizeof(others))], weapon, sweep_move, SWEEP_PCT, 100, 0);
}

void skill_advanced(object me, string skill)
{
    int lv;

    ::skill_advanced(me, skill);
    if( !userp(me) ) return;
    lv = me->query_skill(SKILL_ID, 1);

    /* 領悟時悟性 +1，100 級根骨 +1；各只給一次。 */
    if( lv >= 20 && !me->query("martial_art/haoyun pike/bonus_20") ) {
        me->set("martial_art/haoyun pike/bonus_20", 1);
        me->set_attr("int", me->query_attr("int", 1) + 1);
        tell_object(me, HIY "你的悟性提高了。\n" NOR);
    }
    if( lv >= 100 && !me->query("martial_art/haoyun pike/bonus_100") ) {
        me->set("martial_art/haoyun pike/bonus_100", 1);
        me->set_attr("con", me->query_attr("con", 1) + 1);
        tell_object(me, HIY "你的根骨提高了。\n" NOR);
    }
}
