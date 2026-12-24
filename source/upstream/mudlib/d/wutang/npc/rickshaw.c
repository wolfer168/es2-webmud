/*---
description: 人力車伕共用檔（小鼠兒、老火），青邪廣場 /d/chin/t44 － 五堂鎮口 /d/wutang/entrance。
rule: 使用者指示（2026-12-12）：
      - 青邪出發收五兩碎銀，五堂鎮出發收十兩碎銀；錢要剛好，不足或多給都不收，
        並說明從這裡到另一頭要多少錢；
      - 收了錢就拉著付錢的那一位上車，5 tick 後一起到另一頭，車伕留在那一頭；
      - 兩位車伕不待在同一個地方：看到對方就先準備，5 tick 後兩人都還在，
        先到的那一位拉空車到另一頭（同時到時由設了 rickshaw_yields 的小鼠兒讓位）。
      使用者指示（2026-12-24）：在車上斷線的乘客，到站時人不在車上，
      重新連線後回到上車的那一站（user.c 的 reconnect() 會搬到 last_location）。
note: 不可 #include <npc.h>：該檔會再繼承一次 /std/char/npc.c，與 NPC 本身重複。
      各車伕的台詞放在自己的檔案 set("rickshaw/...")，$DEST 換成目的地、$PRICE 換成車錢。
---*/

#include <dbase.h>
#include <name.h>

#define TICK          2         // 一個 tick 的秒數
#define TRAVEL_TICKS  5         // 路上要幾個 tick
#define SWAP_TICKS    5         // 兩人碰頭後幾個 tick 換地方

string *STOPS  = ({ "/d/chin/t44", "/d/wutang/entrance" });
string *PLACES = ({ "青邪", "五堂鎮" });
int    *FARES  = ({ 500, 1000 });           // 從該站出發的車錢（文）：五兩、十兩碎銀
string *PRICES = ({ "五兩碎銀", "十兩碎銀" });

int traveling;      // 正在路上（載客或換地方）
int arrived_at;     // 到這一站的時間，碰頭時先到的人讓位
int together;       // 與搭檔同在一站的 tick 數

int is_traveling() { return traveling; }
int query_arrived_at() { return arrived_at; }

// 目前所在的站；不在站上時傳回 -1。
int stop_index()
{
    object env = environment();
    if( !env ) return -1;
    return member_array(base_name(env), STOPS);
}

// 把台詞裡的 $DEST、$PRICE 換成這一站往另一頭的目的地與車錢。
string line(string key)
{
    string s = query("rickshaw/" + key);
    int i = stop_index();

    if( !stringp(s) ) return 0;
    if( i < 0 ) i = 1;
    s = replace_string(s, "$DEST", PLACES[1 - i]);
    s = replace_string(s, "$PRICE", PRICES[i]);
    return s;
}

void say_line(string key)
{
    string s = line(key);
    if( s ) command("say " + s);
}

void emote_line(string key)
{
    string s = line(key);
    if( s ) command("emote " + s);
}

void vision_line(string key, object who)
{
    string s = line(key);
    if( s ) message_vision(s + "\n", this_object(), who);
}

// 攬客的閒聊（照一般閒聊的頻率，五次裡說一次）。
void pitch()
{
    if( traveling || stop_index() < 0 || random(5) ) return;
    say_line("pitch");
}

int accept_object(object who, object ob)
{
    int i = stop_index();

    if( traveling || i < 0 ) return 0;
    if( !ob->query("money_id") ) return 0;
    if( ob->value() < FARES[i] ) {
        say_line("short");
        return 0;
    }
    if( ob->value() > FARES[i] ) {
        say_line("over");
        return 0;
    }
    traveling = 1;
    together = 0;
    // 等交錢的訊息先出來，再上車。
    call_out("depart", 0, who, i);
    return 1;
}

void depart(object who, int from)
{
    object cart;

    if( !objectp(who) || environment(who) != environment() ) {
        traveling = 0;
        return;
    }
    cart = load_object(query("cart_room"));
    say_line("accept");
    vision_line("depart", who);
    this_object()->move(cart);
    who->move(cart);
    call_out("arrive", TRAVEL_TICKS * TICK, who, 1 - from);
}

void arrive(object who, int to)
{
    object dest = load_object(STOPS[to]);

    // 先在車上說到了，再一起下車，乘客才不會先看到那一頭的景色。
    if( objectp(who) && environment(who) == load_object(query("cart_room")) ) {
        vision_line("stop", who);
        this_object()->move(dest);
        who->move(dest);
        vision_line("arrive", who);
        say_line("farewell");
    } else {
        // 乘客在車上斷線（人被移到 /obj/void）：重新連線時回到上車的那一站，
        // 不回到沒有出口的車上。
        if( objectp(who) && userp(who) && !interactive(who) )
            who->set_temp("last_location", STOPS[1 - to]);
        this_object()->move(dest);
        vision_line("arrive_alone", 0);
    }
    arrived_at = time();
    traveling = 0;
}

// 拉空車到另一頭（與搭檔碰頭時讓位用）。
void leave_alone()
{
    int i = stop_index();

    if( traveling || i < 0 ) return;
    traveling = 1;
    vision_line("leave_alone", 0);
    this_object()->move(load_object(query("cart_room")));
    call_out("arrive", TRAVEL_TICKS * TICK, 0, 1 - i);
}

// 搭檔是否在同一站、沒在路上。
object partner_here()
{
    object env = environment();
    if( !env ) return 0;
    foreach( object ob in all_inventory(env) )
        if( ob != this_object() && base_name(ob) == query("rickshaw_partner")
        &&  !ob->is_traveling() )
            return ob;
    return 0;
}

// 碰頭時由誰讓位：先到的人走；同時到的話由設了 rickshaw_yields 的人走。
int should_yield(object partner)
{
    int mine = arrived_at, theirs = partner->query_arrived_at();
    if( mine != theirs ) return mine < theirs;
    return query("rickshaw_yields") ? 1 : 0;
}

void check_partner()
{
    object partner;

    call_out("check_partner", TICK);
    if( traveling || stop_index() < 0 || this_object()->is_fighting() ) {
        together = 0;
        return;
    }
    partner = partner_here();
    if( !objectp(partner) || !should_yield(partner) ) {
        together = 0;
        return;
    }
    // 看到對方先準備，5 tick 後兩人都還在就到另一頭去。
    if( ++together == 1 ) {
        emote_line("ready");
        say_line("handover");
        return;
    }
    if( together < SWAP_TICKS ) return;
    together = 0;
    leave_alone();
}

// 由各車伕的 create() 在 setup() 之後呼叫。
void start_rickshaw()
{
    arrived_at = time();
    if( clonep() ) call_out("check_partner", TICK);
}
