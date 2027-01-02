// /d/xueshan/secret_cave.c — 雪山：神秘洞穴。敘述：舊資料（全文引用）。
// 石壁上的字就是浩雲槍訣（使用者指示，2027-01-02）：雪嶺村老太婆指點過（xueshan/haoyun_hint）、
// 讀書識字 21、雙手槍法 31（舊站 japentery〈浩雲槍訣〉的條件）的人，read 字 就能頓悟學會。
// 設計：專案設計頁 snowmt/haoyun/index.html、docs/martial_arts/共通_浩雲槍訣.md。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>
#include <ansi.h>


inherit ROOM;

#define HAOYUN    "haoyun pike"
#define HINT      "xueshan/haoyun_hint"
#define NEED_LIT  21
#define NEED_PIKE 31

void init()
{
    add_action("do_read", "read");
}

int do_read(string arg)
{
    object me = this_player();

    if( arg != "字" && arg != "石壁" && arg != "wall" ) return 0;
    if( me->is_busy() ) return notify_fail("你正忙著別的事。\n");
    if( me->is_fighting() )
        return notify_fail("你正打得不可開交﹐哪能靜下心來看壁上的字﹖\n");
    if( me->query_skill(HAOYUN, 1) > 0 || me->query_learn(HAOYUN) > 0 ) {
        write("壁上的槍路你早已了然於胸﹐再看也看不出新的東西了。\n");
        return 1;
    }
    if( !me->query(HINT) ) {
        write("石壁上那些痕跡彎彎曲曲﹐你看了半天﹐只覺得像是什麼東西爬過留下的印子。\n");
        return 1;
    }
    if( me->query_skill("literate", 1) < NEED_LIT ) {
        write("壁上刻的字缺筆少劃﹐你認不全﹐看不出個所以然。\n");
        return 1;
    }
    if( me->query_skill("twohanded pike", 1) < NEED_PIKE ) {
        write("你的槍法根基尚淺﹐看不出這些痕跡的門道。\n");
        return 1;
    }
    message_vision("$N湊近石壁﹐盯著壁上的字跡與刻痕看了許久。\n", me);
    tell_object(me, CYN "那一道道盤曲的刻痕﹐竟和你平日挺槍的路數隱隱相合。\n"
        "你心中一動﹐雙手不自覺地比劃起來﹐槍勢一層疊著一層﹐如雲出岫。\n" NOR);
    me->improve_skill_exact(HAOYUN, me->skill_threshold(HAOYUN, me->skill_entry_level(HAOYUN)) - me->query_learn(HAOYUN));
    // 頓悟當下就學成（「你領悟了浩雲槍訣。」），不必等下一次 gain。
    me->apply_gain_progression(([ HAOYUN : 1 ]));
    me->start_busy(2);
    return 1;
}

void create()
{
    set("short", "神秘洞穴");
    set("long", @LONG
幾道陽光從石壁的縫隙中透了進來, 所以你勉強可以看得清. 環顧四周, 石壁上似乎有幾個極其模糊的字。
LONG
    );
    set("exits", ([
        "out" : "/d/xueshan/summit",
    ]));
    set("objects", ([
        __DIR__"npc/python" : 1,
    ]));
    set("detail/字", "石壁上的字跡模糊得厲害﹐夾雜著許多彎彎曲曲的刻痕﹐靜下心來讀 (read) 一讀﹐或許能看出些門道。");
    set("map/area", "雪山");
    set("map/layer", "洞穴");
    setup();
}
