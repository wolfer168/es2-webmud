/* 收魂傘（黃）— 空空和尚點迷羅香祈福過的收魂傘，能把孤魂野鬼收進傘裡（capture）。
 * 任務流程見 d/luocheng/npc/soul_umbrella.h、docs/AREA_LUOCHENG.md。
 *
 * 收得走的：繼承 /d/npc/ghost/std_ghost.c、life_form 是 ghost、不是玩家、沒有 no_capture 標記的 NPC
 *（和「擴充全地圖各區域鬼魂」那邊講好的規則；城隍爺、羅城荒宅的小女孩設了 no_capture）。
 * 收鬼的人當下要看得見鬼（陰陽眼 apply/vision_of_ghost，天生或法術開的都算）。
 * 不受 no_fight 影響（收鬼不是打鬥），所以安全區裡的鬼也收得到。
 * 最多收 81 隻，滿了就收不進去（使用者指示，2026-12-30）。
 * look 傘只多一行「收魂傘內共有 n 隻孤魂野鬼。」；下線後傘與鬼數都留在身上（autoload）。 */
#include <ansi.h>

inherit ITEM;

#define GHOST_BASE "/d/npc/ghost/std_ghost"
#define MAX_GHOSTS 81

int ghosts;

void create()
{
    set_name(HIY "收魂傘" NOR, ({ "soul umbrella", "umbrella" }));
    set_weight(1200);
    if( clonep() )
        set_default_object(__FILE__);
    else {
        set("unit", "把");
        set("value", 0);
        set("long", "一把用符紙糊成的油紙傘﹐經過高僧點香祈福﹐傘面隱隱透著一層金光。遇上遊蕩的孤魂野鬼﹐撐開傘就能把它收 (capture) 進來。\n");
        set("no_sell", 1);
        set("luocheng_umbrella", "blessed");
    }
}

int query_ghosts() { return ghosts; }
void set_ghosts(int n) { ghosts = n < 0 ? 0 : (n > MAX_GHOSTS ? MAX_GHOSTS : n); }

varargs string long(int raw)
{
    return ::long(raw) + "收魂傘內共有 " + ghosts + " 隻孤魂野鬼。\n";
}

string query_autoload() { return "" + ghosts; }
void autoload(string param)
{
    int n;

    if( stringp(param) && sscanf(param, "%d", n) == 1 ) set_ghosts(n);
}

void init()
{
    if( environment() == this_player() )
        add_action("do_capture", "capture");
}

int capturable(object ob)
{
    // inherits() 要鬼魂共用檔正在記憶體裡才準；它閒置會被 clean_up 清掉，
    // 那時所有的鬼都會被當成不是鬼，所以比對前先載入。
    load_object(GHOST_BASE);
    return objectp(ob) && !userp(ob) && ob->query("life_form") == "ghost"
        && inherits(GHOST_BASE, ob) && !ob->query("no_capture");
}

int do_capture(string arg)
{
    object me = this_player(), ob;

    if( environment() != me ) return 0;
    if( !arg ) return notify_fail("你要把誰收進收魂傘裡？\n");
    if( me->is_busy() ) return notify_fail("你正忙著﹐騰不出手來撐傘。\n");
    if( !me->query_temp("apply/vision_of_ghost") )
        return notify_fail("你看不見任何孤魂野鬼﹐撐開傘也是白搭。\n");
    if( !objectp(ob = present(arg, environment(me))) || ob == me )
        return notify_fail("這裡沒有這個孤魂野鬼。\n");
    if( !capturable(ob) )
        return notify_fail("收魂傘只收得了孤魂野鬼。\n");
    if( ghosts >= MAX_GHOSTS )
        return notify_fail("收魂傘微微顫動著﹐似乎已經無法再容納更多的鬼魂了。\n");
    message_vision(HIY "$N撐開收魂傘﹐傘面上的符字一亮﹐$n" HIY "化成一縷青煙﹐打著旋兒被吸進了傘裡。\n" NOR, me, ob);
    destruct(ob);
    ghosts++;
    me->start_busy(1);
    return 1;
}
