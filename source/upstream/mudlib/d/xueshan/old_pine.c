// /d/xueshan/old_pine.c — 雪山：山腰。敘述：舊資料（全文引用，時辰行不寫）。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>
#include <ansi.h>

inherit ROOM;

#define SWORD "/d/xueshan/obj/storm_chasers_sword"
#define TICK 2
#include "/d/npc/storm_chaser.h"

// 追風劍任務：肖麗穎收下霹靂雷火彈後（storm_chaser/stage 1，見 /d/npc/storm_chaser.h），
// 拿著鋤頭 dig 寶貝 就挖出追風劍（照舊站 es2tips〈青絲釣竿 + 追風劍 + 霹靂雷火彈〉）。
int do_dig(string arg)
{
    object me = this_player(), hoe;

    if( arg != "寶貝" ) return 0;
    if( me->is_busy() || me->is_fighting() ) return notify_fail("你現在沒有辦法這麼做。\n");
    hoe = present("hoe", me);
    if( !objectp(hoe) || !hoe->query("equipped") )
        return notify_fail("你要用手挖嗎？你是小狗嗎？還是去找把鋤頭來吧 ...\n");
    me->start_busy(1);
    if( sc_stage(me) != 1 ) {
        message_vision("$N掄起鋤頭在老松樹下挖了半天﹐只挖出一堆凍土。\n", me);
        return 1;
    }
    sc_set_stage(me, 2);
    message_vision(CYN "「喀」的一聲﹐$N挖到了一樣東西。\n" NOR, me);
    new(SWORD)->move(this_object());
    return 1;
}

void init()
{
    ::init();
    add_action("do_dig", "dig");
}

void create()
{
    set("short", "山腰");
    set("long", @LONG
這裡是雪山的半山腰﹐但是由于通往山頂的道路被積雪阻斷﹐所以是不可能到達山頂的。不過﹐雖然無法到達山頂﹐站在這裡一樣可以欣賞到聯綿不斷的雪山在雲霧中的神秘景色。在靠近峭壁的北面有一株老松樹﹐松樹的旁邊有一個不起眼的小山洞。
LONG
    );
    set("exits", ([
        "westdown" : "/d/xueshan/trail",
        "enter" : "/d/xueshan/pine_cave",
    ]));
    set("detail/老松樹", "一株老松樹﹐樹根盤在峭壁邊的雪地裡﹐枝椏壓著積雪﹐把旁邊的小山洞遮去了大半。");
    set("outdoors", "snow");
    set("map/area", "雪山");
    setup();
}
