// /d/wele/maze/entry.c — 羅漢陣的入陣房（看不見的中繼房間）。
// 寺後院 down 到這裡，或在石室裡離線後再上線到這裡：替這個人複製一套十八間石室，
// 把石室之間的出口接到這套複製房間，再把人送進靜坐室（使用者定案，2026-12-24）。
// 主人離開這套石室後，整套由靜坐室那一間每 20 秒檢查一次、清掉。
#include <room.h>

inherit ROOM;

#define MAZE_DIR    "/d/wele/maze/"
#define CHECK_TIME  20

string *keys = ({ "jingzuo", "bajiao", "kaixin", "jubo", "fuhu", "xiaoshi", "zuolu", "qixiang", "tuota",
                  "tanshou", "huanxi", "budai", "xianglong", "kanmen", "waer", "guojiang", "changmei", "chensi" });

void create()
{
    set("short", "石階");
    set("long", @LONG
一道窄窄的石階從銅蓋底下往地底延伸，石壁濕冷，長明燈的火光照不到盡頭。
LONG
    );
    set("exits", ([
        "up" : "/d/wele/backyard",
    ]));
    set("no_magic", 1);
    set("map/area", "白象寺");
    set("map/layer", "石階");
    setup();
}

/* 在石室裡離線的人：把原本的上線地點還回去。 */
private void restore_startroom(object me)
{
    string old;

    if( !me->query("wele/maze_quit") ) return;
    old = me->query("wele/maze_startroom");
    if( stringp(old) && old != "" ) me->set("startroom", old);
    else me->delete("startroom");
    me->delete("wele/maze_startroom");
    me->delete("wele/maze_quit");
}

/* 複製一套石室，傳回靜坐室。 */
object build(object me)
{
    mapping rooms = ([]), inst, exits;
    object room;
    string dir, k;
    mixed dest;

    inst = ([ "owner": me, "rooms": rooms, "defeated": ([]) ]);
    foreach( k in keys ) rooms[k] = new(MAZE_DIR + k);
    foreach( k, room in rooms ) {
        exits = copy(room->query("exits"));
        foreach( dir, dest in exits )
            if( stringp(dest) && strsrch(dest, MAZE_DIR) == 0
            &&  objectp(rooms[dest[strlen(MAZE_DIR)..]]) )
                exits[dir] = rooms[dest[strlen(MAZE_DIR)..]];
        room->set("exits", exits);
        room->set("instance", inst);
        room->spawn_arhat();
    }
    call_out("check_instance", CHECK_TIME, inst);
    return rooms["jingzuo"];
}

/* 主人已不在這套石室裡：整套清掉。石室裡若還有別人（巫師），先送回寺後院。 */
void check_instance(mapping inst)
{
    object owner = inst["owner"], *all, env;

    all = filter(values(inst["rooms"]), (: objectp :));
    if( !sizeof(all) ) return;
    if( objectp(owner) && objectp(env = environment(owner)) && member_array(env, all) != -1 ) {
        call_out("check_instance", CHECK_TIME, inst);
        return;
    }
    if( objectp(owner) ) restore_startroom(owner);
    foreach( object room in all ) {
        foreach( object ob in all_inventory(room) )
            if( userp(ob) ) ob->move("/d/wele/backyard");
        foreach( object ob in all_inventory(room) ) destruct(ob);
        destruct(room);
    }
}

void init()
{
    object me = this_player();

    if( !objectp(me) || environment(me) != this_object() ) return;
    if( !userp(me) ) {
        me->move("/d/wele/backyard");
        return;
    }
    restore_startroom(me);
    // 等這一步移動做完（go 指令要確認人到了這裡，跟隨的人才會跟著下來，各自分到自己的一套）再送進石室。
    call_out("enter_maze", 0, me);
}

void enter_maze(object me)
{
    if( !objectp(me) || environment(me) != this_object() ) return;
    tell_object(me, "你順著石階一路往下﹐走進了一條幽深的地道。\n");
    me->move(build(me));
}
