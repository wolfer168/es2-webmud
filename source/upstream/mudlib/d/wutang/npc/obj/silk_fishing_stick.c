/* 青絲釣竿 — ES2 參考資料（es2tips）。煙波釣叟替楊子陵報答，追風劍任務取得。
 * 英文與生鐵釣竿（fishing_stick.c）相同，照原資料保留。
 * 捕魚技巧 +30、定力 +2（使用者定案，2027-01-01）；crash fish 把河魚碾成魚餌
 * （舊站 es2tips〈青絲釣竿 + 追風劍 + 霹靂雷火彈〉）。 */
#include <ansi.h>
#include <weapon.h>

inherit F_WHIP;

void create()
{
    set_name("青絲釣竿", ({ "fishing stick", "fishing", "stick" }));
    set_weight(6300);
    init_damage(3, 12, 100, 7, "whip");

    if( !clonep() ) {
        set("wield_as", "whip");
        set("unit", "支");
        set("value", 100000);
        set("long",
            "一支十分特別的釣魚竿，當然可以當鞭子用，不過魚竿後面還有一個小釘錘，好\n"
            "像可以用來把食物碾碎 ... (crash)\n");
        set("apply_weapon/whip", ([
            "halieutics": 30,
            "cps": 2,
        ]));
    }
    setup();
}

void init()
{
    add_action("do_crash", "crash");
}

// 用釣竿後面的小釘錘把河魚碾成一隻魚餌（一次一條，要先把釣竿拿在手上）。
int do_crash(string arg)
{
    object me = this_player(), fish, bait;

    if( environment() != me ) return 0;
    if( !arg || !objectp(fish = present(arg, me)) || !fish->id("fish") )
        return notify_fail("你要碾碎什麼？\n");
    if( !query("equipped") ) return notify_fail("你得先把青絲釣竿拿在手上。\n");
    if( base_name(fish) != "/obj/food/river_fish" ) return notify_fail("這東西碾不成魚餌。\n");
    if( me->is_busy() ) return notify_fail("你現在沒有空。\n");
    if( fish->query_amount() > 1 ) fish->add_amount(-1);
    else destruct(fish);
    message_vision("$N用青絲釣竿把河魚碾碎成一隻魚餌 ...\n", me);
    bait = new("/d/npc/obj/bait");
    bait->set_amount(1);
    bait->move(environment(me));
    return 1;
}
