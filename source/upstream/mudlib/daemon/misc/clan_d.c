// /daemon/misc/clan_d.c — 幫派信物與幫派專屬房間的管理。
// 設計見 docs/CLAN_HALL.md（使用者指示，2026-12-06）。
//
// 負責四件事：
//   1. 幫派房間：大廳、藥舖、庫房、演武場四個範本（/d/snow/clan_hall、clan_herb、clan_store、clan_arena），
//      每個幫派第一次有人進去時才各複製一份，之後一直留著；不同幫派的複本互相看不到、走不過去。
//   2. checkin：在雪亭鎮廣場西邊，持有信物的幫眾進入自己幫派的大廳；巫師可指定幫派。
//   3. 還陽補發：被殺時信物毀掉，主人還陽後自動補一個。
//   4. 幫派佈告欄：每個幫派的大廳各掛一面，留言依幫派序號分開存（使用者指示，2026-12-07）。
//   5. 離線發放與回收：巫師用 clanset 處理不在線上的人時，先記在這裡，
//      等那人上線、信物自動載入時再套用（見 /cmds/arch/clanset.c）。

#include <ansi.h>

inherit F_SAVE;

#define SYMBOL       "/obj/clan_symbol"
#define CLAN_BOARD   "/daemon/board/clan_board"
#define CLANSET_CMD  "/cmds/arch/clanset"
#define ENTRANCE     "/d/snow/square_w"
// 每個幫派的房間：代號 -> 範本。藥舖、演武場各四間，用同一個範本（使用者指示，2026-12-06）。
#define ROOM_FILES   ([ "hall"    : "/d/snow/clan_hall", \
                        "store"   : "/d/snow/clan_store", \
                        "herb"    : "/d/snow/clan_herb", \
                        "herb_n"  : "/d/snow/clan_herb", \
                        "herb_s"  : "/d/snow/clan_herb", \
                        "herb_w"  : "/d/snow/clan_herb", \
                        "arena"   : "/d/snow/clan_arena", \
                        "arena_n" : "/d/snow/clan_arena", \
                        "arena_e" : "/d/snow/clan_arena", \
                        "arena_s" : "/d/snow/clan_arena" ])
// 出口：({ 從哪間, 方向, 到哪間 })。
//           藥舖    庫房    演武場
//            |       |       |
//    藥舖 - 藥舖 - 大廳 - 演武場 - 演武場
//            |               |
//           藥舖           演武場
#define ROOM_LINKS   ({ \
    ({ "hall",  "west",  "herb"  }), ({ "herb",    "east",  "hall"  }), \
    ({ "hall",  "north", "store" }), ({ "store",   "south", "hall"  }), \
    ({ "hall",  "east",  "arena" }), ({ "arena",   "west",  "hall"  }), \
    ({ "herb",  "north", "herb_n" }), ({ "herb_n", "south", "herb"  }), \
    ({ "herb",  "south", "herb_s" }), ({ "herb_s", "north", "herb"  }), \
    ({ "herb",  "west",  "herb_w" }), ({ "herb_w", "east",  "herb"  }), \
    ({ "arena", "north", "arena_n" }), ({ "arena_n", "south", "arena" }), \
    ({ "arena", "east",  "arena_e" }), ({ "arena_e", "west",  "arena" }), \
    ({ "arena", "south", "arena_s" }), ({ "arena_s", "north", "arena" }), \
})
#define REVIVE_CHECK 5          // 幾秒看一次死者還陽了沒
#define REVIVE_LIMIT 10800      // 等還陽最多等多久（秒）

// 巫師發放過的幫派名稱，依建立先後排列。
string *clans = ({});
// 離線發放與回收：玩家 id -> 幫派名稱，或 "none" 表示回收。
mapping pending = ([]);

// 以下不存檔。
static mapping rooms = ([]);    // 幫派名稱 -> ([ "hall" : 房間, "herb" : 房間, "store" : 房間 ])
static mapping revive = ([]);   // 等還陽的人 -> 開始等的時間

void adopt_rooms();
void hang_board(string name, object hall);

void create()
{
    seteuid(getuid());
    restore();
    if( !pointerp(clans) ) clans = ({});
    if( !mapp(pending) ) pending = ([]);
    adopt_rooms();
}

// 這個程式重新載入（update）時，把遊戲裡已經有的幫派房間複本認回來，
// 房間與地上的東西都保留，直到伺服器重開（使用者指示，2026-12-06）。
// 複本記著自己的代號（clan_room_key）；更早做的複本沒有代號，照範本對回 hall／herb／store。
void adopt_rooms()
{
    string file, key;
    object ob;

    foreach(file in ({ "/d/snow/clan_hall", "/d/snow/clan_herb",
                       "/d/snow/clan_store", "/d/snow/clan_arena" })) {
        if( !find_object(file) ) continue;
        foreach(ob in children(file)) {
            if( !clonep(ob) || !stringp(ob->query("clan_name")) ) continue;
            key = ob->query("clan_room_key");
            if( !stringp(key) ) key = ([ "/d/snow/clan_hall" : "hall",
                "/d/snow/clan_herb" : "herb", "/d/snow/clan_store" : "store" ])[file];
            if( !stringp(key) ) continue;
            if( !mapp(rooms[ob->query("clan_name")]) ) rooms[ob->query("clan_name")] = ([]);
            if( !objectp(rooms[ob->query("clan_name")][key]) )
                rooms[ob->query("clan_name")][key] = ob;
            if( key == "hall" ) hang_board(ob->query("clan_name"), ob);
        }
    }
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

// 大廳沒有佈告欄就掛一面。留言存檔以幫派建立的先後序號區分（clan_1、clan_2…），
// 幫派名稱是中文，不拿來當檔名。
void hang_board(string name, object hall)
{
    object board;
    int idx;

    if( !objectp(hall) || present("clan board", hall) ) return;
    // 早年用舊辦法建立、不在名單上的幫派，補登進名單，才有固定的序號。
    if( (idx = member_array(name, clans)) < 0 ) {
        clans += ({ name });
        save();
        idx = sizeof(clans) - 1;
    }
    board = new(CLAN_BOARD);
    if( !objectp(board) ) return;
    board->set("board_id", "clan_" + (idx + 1));
    board->setup();
    if( !board->move(hall) ) destruct(board);
}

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
        rs[key]->set("clan_room_key", key);
        rebuilt = 1;
    }
    if( rebuilt ) {
        foreach(key in keys(rs)) rs[key]->set("exits", ([]));
        foreach(mixed *link in ROOM_LINKS)
            rs[link[0]]->set("exits/" + link[1], file_name(rs[link[2]]));
        rs["hall"]->set("exits/out", "/d/snow/square");
    }
    hang_board(name, rs["hall"]);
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
