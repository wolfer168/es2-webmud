// /d/wele/tower.c — 白象寺：藏經塔底。敘述：舊站原文（「藏于」改「藏於」，刪「原來」兩字免得標點凸出）。
// 羅漢陣（十八銅人巷）的盡頭；大家共用、會遇到彼此的空間，不能打鬥、可以吃喝；leave 回大雄寶殿
// （使用者定案，2026-12-24）。
// 石壁上的瘋虎功口訣：虎刀門弟子條件夠時 practice 口訣，成為虎刀門鬼才
// （docs/martial_arts/白象寺_門派設計.md「塔底石壁：虎刀門鬼才」）。
// 區域文件見 docs/AREA_WELE.md。
#include <ansi.h>
#include <room.h>

inherit ROOM;

#define GHOST_MARK  "tiger_blade/ghost"

void create()
{
    set("short", "藏經塔底");
    set("long", @LONG
這裡就是白象寺藏經塔的底部，很難想象十八銅人巷的盡頭竟別有洞天，在寶塔深處藏有規模如此龐大的石窟。石窟四面的石壁上依稀刻著「普心斷慾咒」的經文和「瘋虎功」的口訣，想來是白象寺的先人們恐其失傳而藏於此地的。
LONG
    );
    set("exits", ([
        "leave" : __DIR__"hall",
    ]));
    set("objects", ([
        __DIR__"npc/wisdom" : 1,
        __DIR__"obj/train_stone" : 1,
    ]));
    set("detail/石壁", "四面石壁上刻滿了字。一面是「普心斷慾咒」的經文，字跡端正，一筆不苟；另一面是「瘋虎功」的口訣，刀砍斧鑿一般，殺氣逼人。");
    set("detail/瘋虎功", "石壁上的口訣刻得極深﹐筆畫間殺氣隱隱﹐越往後越是凌亂﹐像是刻字的人自己也幾乎把持不住。\n"
        "口訣分作三層﹐前兩層與虎刀門所傳大同小異﹐第三層卻是你從未見過的心法﹐或許可以照著修練 (practice 口訣) 看看。");
    set("no_fight", 1);
    set("map/area", "白象寺");
    set("map/layer", "羅漢陣");
    set("map/mode", "single");   // 網頁地圖只顯示這一格（使用者指示，2026-12-25）
    setup();
}

void init()
{
    add_action("do_practice", ({ "practice", "practise" }));
}

/* 條件（照舊站，使用者確認，2026-12-24）：瘋虎功、瘋虎刀法都練到自己的上限，殺業 5000、膽識 30、定力 10。 */
private int qualified(object me)
{
    foreach( string sk in ({ "tiger force", "tiger-blade" }) )
        if( me->query_skill(sk, 1) < 1 || me->query_skill(sk, 1) < me->restored_skill_cap(sk) ) return 0;
    return me->query_score("kills") >= 5000
        && me->query_attr("cor", 1) >= 30
        && me->query_attr("cps", 1) >= 10;
}

int do_practice(string arg)
{
    object me = this_player();
    int loss;

    if( arg != "口訣" && arg != "瘋虎功" ) return 0;
    if( me->is_busy() || me->is_fighting() ) return notify_fail("你現在靜不下心來。\n");

    if( me->query("custom_faction") != "fighter.tiger" ) {
        message_vision("$N對著石壁上的口訣運了一會兒氣﹐臉色忽然一白。\n", me);
        tell_object(me, "你照著口訣運氣﹐卻始終不得要領﹐忽覺胸口一悶﹐「哇」地吐出一口鮮血。\n");
        loss = me->query_stat_maximum("kee") / 5;
        if( loss > 0 ) me->consume_stat("kee", loss);
        me->start_busy(1);
        return 1;
    }
    if( me->query(GHOST_MARK) ) {
        write("你已經參透了這篇口訣。\n");
        return 1;
    }
    if( !qualified(me) ) {
        write("你試著順著第三層的口訣運氣﹐胸口卻一陣翻騰﹐只得作罷。看來你的火候未到。\n");
        me->start_busy(1);
        return 1;
    }

    // 虎刀門鬼才（一人一生一次）：稱號、左手刀、膽識 +5 定力 -5；追擊的兩項寫在 daemon/skill/tiger-blade.c。
    me->set(GHOST_MARK, 1);
    me->set("title", "虎刀門鬼才");
    me->set_attr("cor", me->query_attr("cor", 1) + 5);
    me->set_attr("cps", me->query_attr("cps", 1) - 5);
    tell_object(me, "你順著第三層的口訣默運真氣﹐一股霸道的刀意自丹田直衝指尖。\n"
        HIY "你融會貫通了瘋虎功與瘋虎刀法的精妙之處。\n"
        "你對瘋虎刀法的掌握更上一層。\n" NOR);
    me->start_busy(1);
    return 1;
}
