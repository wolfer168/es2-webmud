// /d/wele/maze/maze.h — 羅漢陣（十八銅人巷）石室共用的程式。
// 設計見 docs/martial_arts/白象寺_門派設計.md 第四節、docs/AREA_WELE.md（使用者定案，2026-12-24）：
// - 單人副本：寺後院往下先到入陣房（entry.c），由它替每個人複製一套十八間石室，石室之間的出口
//   直接接到這套複製房間（go 指令本來就支援出口接到房間物件），所以組隊、follow 都跟不進同一間。
// - 不能施法（no_magic）、不能吃喝；每間有一尊銅羅漢擋住往深處的出口，打敗後變回銅像。
// - 成對的兩尊銅羅漢都被白象寺弟子擊退，就領悟羅漢降魔功的一式。
// - 主人離開這套石室（走到塔底、回寺後院、死亡、離線）後，整套石室清掉；
//   在石室裡離線（quit）的人，下次上線回到靜坐室，重開一套新的石室。
#include <ansi.h>
#include <room.h>

inherit ROOM;

#define MAZE_DIR        "/d/wele/maze/"
#define ARHAT_NPC       "/d/wele/npc/arhat"
#define LUOHAN_FORCE    "/daemon/skill/luohan_force"

// 成對的兩間石室與領悟的式（使用者同意，2026-12-24）。
#define STYLE_PAIRS ([ "bowl": ({ "jubo", "fuhu" }), "pagoda": ({ "tuota", "guojiang" }), \
                       "elephant": ({ "qixiang", "xiaoshi" }), "gate": ({ "huanxi", "kanmen" }) ])

void maze_setup()
{
    set("no_magic", 1);
    set("map/area", "白象寺");
    set("map/layer", "羅漢陣");
    setup();
}

int is_wele_maze() { return 1; }

mapping query_instance() { return query("instance"); }

object query_owner()
{
    mapping inst = query("instance");
    return mapp(inst) ? inst["owner"] : 0;
}

// 複製出來的石室由整套一起清掉，不讓系統把其中一間單獨回收。
int clean_up(int inherit_flag)
{
    if( clonep() ) return 1;
    return ::clean_up(inherit_flag);
}

/* 入陣房複製好這間之後呼叫：放一尊銅羅漢。 */
void spawn_arhat()
{
    object ob;

    if( !stringp(query("arhat_key")) ) return;
    ob = new(ARHAT_NPC);
    ob->set_arhat(query("arhat_key"));
    ob->move(this_object());
    set("arhat", ob);
}

void init()
{
    add_action("do_no_food", ({ "eat", "drink" }));
    add_action("do_quit", "quit");
}

int do_no_food(string arg)
{
    write("石室裡陰氣森森﹐你喉頭發緊﹐甚麼也嚥不下去。\n");
    return 1;
}

// 在石室裡離線：下次上線改從入陣房進來（回到靜坐室、重開一套石室），原本的上線地點先記著。
// 傳回 0 讓 quit 指令照常處理。
int do_quit(string arg)
{
    object me = this_player();

    if( !userp(me) || me != query_owner() ) return 0;
    if( !me->query("wele/maze_quit") ) {
        me->set("wele/maze_startroom", me->query("startroom") ? me->query("startroom") : "");
        me->set("wele/maze_quit", 1);
    }
    me->set("startroom", MAZE_DIR "entry");
    return 0;
}

// 銅羅漢擋路：往深處走（不是回頭的方向）要先打敗這間的銅羅漢。
int valid_leave(object me, string dir)
{
    object arhat = query("arhat");

    if( dir != query("back_dir") && objectp(arhat)
    &&  environment(arhat) == this_object() && !wizardp(me) ) {
        message_vision("$N銅臂一橫﹐擋住了$n的去路。\n", arhat, me);
        return notify_fail("");
    }
    return ::valid_leave(me, dir);
}

/* 銅羅漢被打敗（npc/arhat.c 呼叫）：記下來；成對的兩尊都被主人擊退，白象寺弟子領悟該式。 */
void arhat_defeated(string key, object who)
{
    mapping inst = query("instance"), done;
    object owner;

    delete("arhat");
    if( !mapp(inst) ) return;
    if( !mapp(done = inst["defeated"]) ) inst["defeated"] = done = ([]);
    done[key] = 1;
    owner = inst["owner"];
    if( !objectp(owner) || who != owner ) return;
    foreach( string style, string *pair in STYLE_PAIRS )
        if( member_array(key, pair) != -1 && done[pair[0]] && done[pair[1]] )
            LUOHAN_FORCE->learn_style(owner, style);
}
