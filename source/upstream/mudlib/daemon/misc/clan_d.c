// /daemon/misc/clan_d.c — 幫派信物與幫派專屬房間的管理。
// 設計見 docs/CLAN_HALL.md（使用者指示，2026-12-06）。
//
// 負責四件事：
//   1. 幫派房間：大廳、藥舖、庫房只有三個範本（/d/snow/clan_hall、clan_herb、clan_store），
//      每個幫派第一次有人進去時才各複製一份，之後一直留著；不同幫派的複本互相看不到、走不過去。
//   2. checkin：在雪亭鎮廣場西邊，持有信物的幫眾進入自己幫派的大廳；巫師可指定幫派。
//   3. 還陽補發：被殺時信物毀掉，主人還陽後自動補一個。
//   4. 離線發放與回收：巫師用 clanset 處理不在線上的人時，先記在這裡，
//      等那人上線、信物自動載入時再套用（見 /cmds/arch/clanset.c）。

#include <ansi.h>

inherit F_SAVE;

#define SYMBOL       "/obj/clan_symbol"
#define CLANSET_CMD  "/cmds/arch/clanset"
#define ENTRANCE     "/d/snow/square_w"
#define ROOM_FILES   ([ "hall"  : "/d/snow/clan_hall", \
                        "herb"  : "/d/snow/clan_herb", \
                        "store" : "/d/snow/clan_store" ])
#define REVIVE_CHECK 5          // 幾秒看一次死者還陽了沒
#define REVIVE_LIMIT 10800      // 等還陽最多等多久（秒）

// 巫師發放過的幫派名稱，依建立先後排列。
string *clans = ({});
// 離線發放與回收：玩家 id -> 幫派名稱，或 "none" 表示回收。
mapping pending = ([]);

// 以下不存檔。
static mapping rooms = ([]);    // 幫派名稱 -> ([ "hall" : 房間, "herb" : 房間, "store" : 房間 ])
static mapping revive = ([]);   // 等還陽的人 -> 開始等的時間

void create()
{
    seteuid(getuid());
    restore();
    if( !pointerp(clans) ) clans = ({});
    if( !mapp(pending) ) pending = ([]);
}

string query_save_file() { return DATA_DIR + "daemon/clan"; }

// 房間複本與等還陽的人都在記憶體裡，有就不清除。
int clean_up(int inherited) { return 1; }

string *query_clans() { return clans + ({}); }

int is_clan(string name) { return member_array(name, clans) >= 0; }

// ---------- 巫師發放（只接受 clanset 指令呼叫） ----------

private int from_clanset()
{
    return previous_object() && base_name(previous_object()) == CLANSET_CMD;
}

int register_clan(string name)
{
    if( !from_clanset() || !stringp(name) ) return 0;
    if( member_array(name, clans) < 0 ) {
        clans += ({ name });
        save();
    }
    return 1;
}

int set_pending(string id, string name)
{
    if( !from_clanset() || !stringp(id) ) return 0;
    if( stringp(name) ) pending[id] = name;
    else map_delete(pending, id);
    save();
    return 1;
}

string query_pending(string id) { return pending[id]; }

// 把玩家設成某幫派的幫眾，或清掉幫派資料。clanset 與上線套用共用。
private void apply_clan(object who, string name)
{
    if( name == "none" ) {
        who->delete("clan/clan_name");
        who->delete("clan/clan_level");
        who->delete("clan/rank");
        who->delete("clan/nick");
        who->delete("clan/elder");
        return;
    }
    who->set("clan/clan_name", name);
    who->set("clan/clan_level", 1);
    who->set("clan/rank", "幫眾");
    who->set("clan/nick", "無");
    who->delete("clan/elder");
}

int grant(object who, string name)
{
    if( !from_clanset() || !objectp(who) || !stringp(name) ) return 0;
    apply_clan(who, name);
    map_delete(pending, who->query("id"));
    save();
    return 1;
}

// ---------- 信物載入時的處理（/obj/clan_symbol.c 的 autoload 呼叫） ----------

// 回傳 0 表示這枚信物不該存在（已被回收），由信物自行消失。
int settle(object owner)
{
    string id, name;

    if( !objectp(owner) || !userp(owner) ) return 1;
    id = owner->query("id");
    if( stringp(name = pending[id]) ) {
        apply_clan(owner, name);
        map_delete(pending, id);
        save();
        if( name == "none" )
            tell_object(owner, HIY "你被除去了幫籍﹐那枚幫派信物也已收回。\n" NOR);
        else
            tell_object(owner, HIY "你收到一枚" + name + "的幫派信物﹐從此便是" + name + "的一員了。\n" NOR);
    }
    return stringp(owner->query("clan/clan_name"));
}

// ---------- 還陽補發 ----------

void watch_revive(object owner)
{
    if( !objectp(owner) || !userp(owner) ) return;
    revive[owner] = time();
    if( find_call_out("check_revive") < 0 )
        call_out("check_revive", REVIVE_CHECK);
}

void check_revive()
{
    object ob, sym;
    int since;

    foreach(ob in keys(revive)) {
        if( !objectp(ob) ) continue;
        since = revive[ob];
        if( time() - since > REVIVE_LIMIT ) {
            map_delete(revive, ob);
            continue;
        }
        if( ob->query("life_form") == "ghost" ) continue;
        map_delete(revive, ob);
        if( !stringp(ob->query("clan/clan_name")) || present("clan symbol", ob) ) continue;
        sym = new(SYMBOL);
        if( sym && sym->move(ob) )
            tell_object(ob, HIY "你摸了摸懷中﹐那枚" + ob->query("clan/clan_name")
                + "的信物不知何時又回到了身上。\n" NOR);
    }
    revive = filter(revive, (: objectp($1) :));
    if( sizeof(revive) ) call_out("check_revive", REVIVE_CHECK);
}

// ---------- 幫派房間 ----------

// 取得某幫派某一間房間的複本；缺了就補做，並重新接好三間的出口。
object query_room(string name, string which)
{
    mapping rs;
    string key, file;
    int rebuilt;

    if( !stringp(name) || undefinedp(ROOM_FILES[which]) ) return 0;
    rs = rooms[name];
    if( !mapp(rs) ) rs = rooms[name] = ([]);

    foreach(key, file in ROOM_FILES) {
        if( objectp(rs[key]) ) continue;
        rs[key] = new(file);
        if( !objectp(rs[key]) ) return 0;
        rs[key]->set("clan_name", name);
        rebuilt = 1;
    }
    if( rebuilt ) {
        rs["hall"]->set("exits", ([
            "west"  : file_name(rs["herb"]),
            "north" : file_name(rs["store"]),
            "out"   : "/d/snow/square",
        ]));
        rs["herb"]->set("exits", ([ "east" : file_name(rs["hall"]) ]));
        rs["store"]->set("exits", ([ "south" : file_name(rs["hall"]) ]));
    }
    return rs[which];
}

// checkin：信物與廣場西邊（巫師用）都呼叫這裡。
int do_checkin(object me, string arg)
{
    string name;
    object env, hall;

    if( !objectp(me) || !objectp(env = environment(me)) ) return 0;
    if( base_name(env) != ENTRANCE ) return 0;

    if( wizardp(me) && stringp(arg) && arg != "" ) {
        if( !is_clan(arg) )
            return notify_fail("沒有這個幫派。目前的幫派有﹕" + implode(clans, "、") + "\n");
        name = arg;
    } else {
        name = me->query("clan/clan_name");
        if( !stringp(name) || (!wizardp(me) && !present("clan symbol", me)) ) {
            if( wizardp(me) )
                return notify_fail(sizeof(clans)
                    ? "要去哪一個幫派﹖目前的幫派有﹕" + implode(clans, "、") + "\n"
                    : "目前還沒有任何幫派。\n");
            return 0;
        }
    }

    if( me->is_busy() ) return notify_fail("你現在正忙著呢。\n");
    if( me->is_fighting() ) return notify_fail("你正與人交手﹐脫不開身。\n");

    if( !objectp(hall = query_room(name, "hall")) )
        return notify_fail("一時之間﹐你竟找不著回幫的門路。\n");

    message("vision", me->name() + "朝四下望了一眼﹐身形一閃﹐便不知去向。\n", env, me);
    if( !me->move(hall) ) return 1;
    message("vision", me->name() + "走了進來。\n", hall, me);
    return 1;
}
