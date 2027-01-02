/*---
description: 鬼將武學（ghost general arts，NEW 新版武功寫法）。青邪封鬼戰事的十二鬼將與鬼王顝蛪專用的招式，
             玩家學不到。每位鬼將一組四招（依人物身上的記號 ghost_art 挑選），兵器各不相同。
             設計見 docs/AREA_CHIN_WAR.md（招式敘述使用者確認，2027-01-03）。
---*/
#include <ansi.h>
#include "/std/martial_art.h"

inherit "/std/martial_art";

// 各鬼將的招式（人物的 ghost_art 記號 → 四招）。燼骨梟帶火、兀朵娑黎帶雷（元素追加傷害看兵器的火焰／雷電傷害力）。
private mapping sets = ([
    // 霸牙獅鬼將
    "tiger": ({
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "割傷",
           "action": "$N雙手擎起鬼頭劈象刀﹐一招「獅王裂岸」當頭朝$n的$l劈落" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "割傷",
           "action": "$N踏步搶進﹐刀背一沉又猛然上撩﹐刀口直奔$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "割傷",
           "action": "$N喉頭滾出一聲低吼﹐雙臂掄刀橫斬﹐勁風先撲到$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "割傷",
           "action": "$N使出「碎象」﹐鬼頭刀連人帶勢斫向$n的$l" ]),
    }),
    // 狡黑鬼將肆法
    "four": ({
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "刺傷",
           "action": "$N槍桿一抖﹐黑纓亂顫像一團鬼火﹐槍尖已扎到$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "刺傷",
           "action": "$N左手一鬆一握﹐槍身忽然長了半尺﹐直刺$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "刺傷",
           "action": "$N一招「肆意縱橫」﹐鬼纓槍撥開來勢又挑向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "刺傷",
           "action": "$N槍頭在地上一點借勢躍起﹐居高臨下扎向$n的$l" ]),
    }),
    // 蔭百邪鬼將
    "corpse": ({
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "割傷",
           "action": "$N雙手握著易羅大劍﹐慢吞吞一劍平推﹐壓向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "割傷",
           "action": "$N腳下不動﹐大劍由下往上斜撩﹐劍風捲著塵土撲向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "割傷",
           "action": "$N使出「百邪歸土」﹐大劍高高舉起﹐劍鋒筆直削向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "割傷",
           "action": "$N身子一歪像要倒下﹐大劍卻從腋下刺出﹐直取$n的$l" ]),
    }),
    // 侮藥王鬼將
    "heal": ({
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "刺傷",
           "action": "$N拱了拱手﹐藥王神劍順勢遞出﹐劍尖點向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "刺傷",
           "action": "$N一招「對症下藥」﹐劍鋒輕輕一抹﹐劃向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "刺傷",
           "action": "$N袖子一拂遮住劍路﹐劍尖卻從袖底穿出﹐刺向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "刺傷",
           "action": "$N踏著方步繞到側面﹐長劍一圈一挑﹐挑向$n的$l" ]),
    }),
    // 那羅辛哈鬼將
    "naro": ({
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "瘀傷",
           "action": "$N四肢著地一竄﹐右拳自下而上搗向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "瘀傷",
           "action": "$N雙拳一前一後連環錘出﹐拳套上的尖牙刮向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "瘀傷",
           "action": "$N撲到半空﹐雙拳合在一起往下砸向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "瘀傷",
           "action": "$N左拳虛晃一記﹐右肘猛然撞向$n的$l" ]),
    }),
    // 太蠻馱鬼將
    "white": ({
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "斲傷",
           "action": "$N掄起萬夫巨斧﹐斧刃挾著風聲劈向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "斲傷",
           "action": "$N怒吼一聲﹐巨斧由下往上一掀﹐掀向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "斲傷",
           "action": "$N一招「蠻牛開山」﹐雙手舉斧過頂﹐重重砍向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "斲傷",
           "action": "$N斧頭一翻﹐用斧背橫掃$n的$l" ]),
    }),
    // 蠻馱惡鬼首
    "leader": ({
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "斲傷",
           "action": "$N八鬼牙斧一振﹐斧上的鬼牙一齊尖嘯﹐斧刃剁向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "斲傷",
           "action": "$N一招「八鬼分屍」﹐斧影連翻幾轉﹐纏向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "斲傷",
           "action": "$N斜身跨步﹐巨斧拖地而來﹐驟然撩向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "斲傷",
           "action": "$N斧柄往前一送﹐柄尾搗向$n的$l" ]),
    }),
    // 燼骨梟鬼將
    "owl": ({
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "割傷", "element": "fire",
           "action": "$N燼羽刀一揮﹐刀光拖出一道暗紅火尾﹐斬向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "割傷", "element": "fire",
           "action": "$N縱起半空像夜梟撲食﹐雙手握刀劈向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "割傷", "element": "fire",
           "action": "$N一招「焚羽」﹐刀身騰起一層火光﹐橫削$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "割傷", "element": "fire",
           "action": "$N刀勢一收又放﹐火星四濺中截向$n的$l" ]),
    }),
    // 啼魘婆鬼將
    "hag": ({
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "瘀傷",
           "action": "$N一面低聲啼哭﹐一面用魘啼杖點向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "瘀傷",
           "action": "$N枯杖往地上一撐﹐身子盪起﹐杖頭戳向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "瘀傷",
           "action": "$N一招「夜啼」﹐杖頭繞了個圈﹐斜掃$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "瘀傷",
           "action": "$N哭聲忽然停了﹐枯杖由下往上挑向$n的$l" ]),
    }),
    // 兀朵娑黎鬼將
    "uduo": ({
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "割傷", "element": "lightning",
           "action": "$N嘰哩咕嚕念了一句﹐曜雷劍上電光一閃﹐刺向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "割傷", "element": "lightning",
           "action": "$N劍尖在空中劃出一道怪紋﹐順勢斜削$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "割傷", "element": "lightning",
           "action": "$N一招「娑黎引雷」﹐電光順著劍鋒撩向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "割傷", "element": "lightning",
           "action": "$N劍身一圈﹐劍光絞向$n的$l" ]),
    }),
    // 囓枯脊鬼將
    "spine": ({
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "瘀傷",
           "action": "$N骨鞭一抖﹐一節節脊骨喀喀作響﹐甩向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "瘀傷",
           "action": "$N反手一捲﹐骨鞭像蛇一樣纏向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "瘀傷",
           "action": "$N一招「囓骨」﹐鞭梢的倒鉤一翻﹐啃向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "瘀傷",
           "action": "$N掄鞭過頂﹐骨鞭重重砸向$n的$l" ]),
    }),
    // 佞白鬼將僭影
    "shadow": ({
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "刺傷",
           "action": "$N身影一晃到了$n身側﹐左手匕首抹向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "刺傷",
           "action": "$N雙匕交錯﹐一上一下扎向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "刺傷",
           "action": "$N一招「影噬」﹐整個人貼地滑過﹐匕首刺向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "刺傷",
           "action": "$N右手匕首虛晃﹐左手匕首已割向$n的$l" ]),
    }),
    // 鬼王顝蛪
    "king": ({
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "瘀傷",
           "action": "$N身上的鎖鏈嘩啦一響﹐八穴斷鏈挾著一股腥風橫掃$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "瘀傷",
           "action": "$N一聲長嘯﹐斷鏈繃得筆直﹐鏈頭的鐵環直砸$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 0, "damage_type": "瘀傷",
           "action": "$N五指一收﹐斷鏈在半空打了個旋﹐纏向$n的$l" ]),
        ([ "attack": 8, "defense": 5, "force": 3, "bonus": 5, "damage_type": "瘀傷",
           "action": "$N使出「八穴鎖魂」﹐鐵鏈一節節抖開﹐罩向$n的$l" ]),
    }),
]);

// 這套武學能裝在哪些兵器技能上（各鬼將的兵器）。
#define USAGES ({ "twohanded blade", "twohanded pike", "twohanded sword", "sword", "unarmed", \
    "twohanded axe", "twohanded staff", "whip", "dagger", "secondhand dagger" })

private void create()
{
    seteuid(getuid());

    art_id    = "ghost general arts";
    art_name  = "鬼將武學";
    art_usage = "twohanded blade";
    art_desc  = "青邪封鬼之役十二鬼將與鬼王顝蛪各自的路數，只有鬼物使得出來。";
    art_bonus = 0;
    moves = sets["tiger"];
    art_entry = 1;

    DAEMON_D->register_skill_daemon("ghost general arts");
    setup();
}

int valid_enable(string usage) { return member_array(usage, USAGES) != -1; }

// 玩家學不到。
int valid_learn(object me)
{
    if( userp(me) ) return notify_fail("這是鬼物的路數﹐活人學不來。\n");
    return 1;
}

mapping *usable_moves(object me)
{
    mixed s = objectp(me) ? sets[me->query("ghost_art")] : 0;
    return arrayp(s) ? s : moves;
}

mapping pick_move(object me)
{
    mapping *s = usable_moves(me);
    return s[random(sizeof(s))];
}

// 每位鬼將自己的特效（定人、扣血…）寫在人物檔的 war_after_strike()。
void after_strike(object me, object opponent, object weapon, mapping m, int damage)
{
    if( objectp(me) && function_exists("war_after_strike", me) )
        me->war_after_strike(opponent, weapon, m, damage);
}
