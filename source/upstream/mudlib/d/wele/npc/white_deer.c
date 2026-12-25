// /d/wele/npc/white_deer.c — 「怒目低眉」任務第二關（低眉）：青石小徑竹林裡被捕獸夾夾住的白鹿。
// 由無念大師替接任務的弟子放到青石小徑（wele_quest_owner 記著是誰的）。
// 要做的是救：free deer 拆開捕獸夾，再 bandage deer 用金創藥替牠裹傷，牠才會離開。
// 動手殺牠就失敗，要隔一段時間才能再試（使用者同意，2026-12-24）。
// 只有接任務的人看得到這些指令提示；30 分鐘沒人救就自己掙脫跑掉（不算失敗，再見方丈會重新出現）。
#include <npc.h>

#define ABBOT   "/d/wele/npc/abbot_wu_nian"
#define LIFE    1800

int freed;

void create()
{
    seteuid(getuid());
    set_name("白鹿", ({ "white deer", "white", "deer" }));
    set_race("beast");
    set_class("commoner");
    set_level(5);
    set("unit", "頭");
    set("long", "一頭通體雪白的鹿，後腿被一只生了鏽的捕獸夾死死夾住，傷口血肉模糊，見人走近便低下頭來亂頂，眼裡全是驚恐。\n"
        "看來得先拆開捕獸夾 (free deer)，再替牠裹傷 (bandage deer)。\n");
    set("beast_actions", ({
        ([ "action": "$N低頭用角往$n的$l頂去", "damage_type": "瘀傷" ]),
    }));
    set_beast(2);
    setup();
    if( clonep() ) call_out("run_away", LIFE);
}

void init()
{
    add_action("do_free", "free");
    add_action("do_bandage", "bandage");
}

private int owner(object me)
{
    return userp(me) && me->query("id") == query("wele_quest_owner");
}

int do_free(string arg)
{
    object me = this_player();

    if( !arg || !id(arg) ) return 0;
    if( !owner(me) ) return notify_fail("白鹿一見你走近﹐便驚恐地低頭亂頂﹐你根本靠不過去。\n");
    if( freed ) return notify_fail("捕獸夾已經拆開了。\n");
    if( me->is_fighting() || me->is_busy() ) return notify_fail("你現在騰不出手來。\n");
    message_vision("$N按住掙扎的白鹿﹐雙手扳住捕獸夾的鐵齒﹐一用力將夾子掰了開來。\n", me);
    message_vision("$N痛得一陣顫抖﹐傷口又湧出不少血來。\n", this_object());
    freed = 1;
    me->start_busy(1);
    return 1;
}

int do_bandage(string arg)
{
    object me = this_player(), salve;

    if( !arg || !id(arg) ) return 0;
    if( !owner(me) ) return notify_fail("白鹿驚恐地往後退﹐不讓你碰。\n");
    if( !freed ) return notify_fail("捕獸夾還死死夾著牠的腿﹐得先把夾子拆開。\n");
    if( !objectp(salve = present("salve", me)) ) return notify_fail("你身上沒有可以替牠裹傷的金創藥。\n");
    if( me->is_fighting() || me->is_busy() ) return notify_fail("你現在騰不出手來。\n");
    message_vision("$N拆開一包金創藥﹐細細敷在白鹿的傷口上﹐又撕下一截衣角替牠包紮妥當。\n", me);
    salve->add_amount(-1);
    message_vision("$N試著站了起來﹐回頭望了$n一眼﹐轉身躍進竹林深處﹐不見了。\n", this_object(), me);
    ABBOT->deer_saved(me);
    destruct(this_object());
    return 1;
}

void run_away()
{
    if( !environment() || is_fighting() ) return;
    message_vision("$N拚命一掙﹐竟拖著捕獸夾一瘸一拐地逃進了竹林深處。\n", this_object());
    destruct(this_object());
}

/* 被接任務的人殺了：任務失敗。別人殺的不算，再見方丈會重新出現。 */
void die()
{
    object who = last_damage_giver();

    if( objectp(who) && owner(who) ) ABBOT->quest_failed(who, "deer");
    ::die();
}
