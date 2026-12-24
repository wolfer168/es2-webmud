// /d/swaylan/npc/hong_xiu.c — 水嵐縣 NPC：如意賭坊莊家「聽風盅」紅袖（三顆骰子比大小）。
//
// 設計見 docs/GAMBLE_BIG_SMALL.md（使用者決定，2026-12-22）。
//   ● 莊家搖一盅三顆骰子，全桌共用同一把結果。第一個人下注後 30 秒開盅，一把最多 10 人。
//   ● 每門 1～100 兩黃金，一人一把最多三門；大、小只能擇一；總點 3 與豹子一、總點 18 與豹子六是同一門。
//   ● 開出豹子時押大、押小都輸；總點、單骰照賠。
//   ● 賭注從錢莊存款（bank_account）扣，贏的錢也存回存款，不動身上的錢（使用者指示，2026-12-22）。
//   ● 掀盅那一刻才同時收錢與付錢：斷線、下線或存款不夠付所有門的人跳過，不收錢。
//   ● 紅袖回客官的話只有本人看得到；下注提醒、下好離手、搖盅、掀盅與這一把贏錢的人全場看得到
//     （使用者指示，2026-12-23）；誰輸了、押中哪幾門、存款餘額只有本人看得到。
//   ● gamble 頻道只公告開業、停業，以及開出豹子與押中的人。

#include <ansi.h>
#include <command.h>
#include <npc.h>
inherit F_VILLAGER;

#define GOLD_VALUE      10000       // 一兩黃金 = 10000 文
#define MIN_BET         1           // 每門下限（兩黃金）
#define MAX_BET         100         // 每門上限（兩黃金）
#define MAX_GATES       3           // 一人一把最多幾門
#define MAX_PLAYERS     10          // 一把最多幾人
#define JOIN_SECONDS    30          // 第一人下注後，幾秒開盅
#define TICK            2           // 1 tick 約 2 秒
#define IDLE_SECONDS    600         // 閒置多久停業
#define BOARD_SIZE      10          // 水牌記最近幾把

#define ODDS_SAME       30          // 任何豹子
#define ODDS_TRIPLE     180         // 指定豹子（總點 3、18 相同）
// 總點 4～17 的賠率。
#define ODDS_TOTAL      ([ 4:60, 5:30, 6:18, 7:12, 8:8, 9:7, 10:6, 11:6, 12:7, 13:8, 14:12, 15:18, 16:30, 17:60 ])

// 下注的人 -> ({ ({ 門, 兩數, 顯示名稱 }), ... })
// 門：big、small、same、t1～t6（指定豹子）、s4～s17（總點）、d1～d6（單骰）
private mapping bets = ([]);
private object *order = ({});       // 下注先後
private int rolling = 0;            // 搖盅中，不再收注
private int in_business = 0;        // 營業中（已公告開業）
private string *board = ({});       // 水牌：最近幾把，新的在前

void create()
{
    seteuid(getuid());
    set_name("紅袖", ({ "hong xiu", "hong", "xiu" }));
    set("nickname", "聽風盅");
    set("title", "如意賭坊莊家");
    set_race("human");
    set_class("commoner");
    set_level(10);
    set("gender", "female");
    set("age", 26);
    set("long", @LONG
一個眉眼含笑的女子，兩截朱紅衣袖高高挽起，露出一雙雪白的手腕。骰盅到了她手裡便像活了一般，據說她閉著眼睛，單聽盅裡的風聲就知道骰子滾到了哪一面。
LONG
    );
    set("no_slave", 1);
    set_power("C");
    setup();
    carry_object("/obj/cloth")->wear();
}

void init()
{
    ::init();
    add_action("do_bet", "bet");
}

// ───────────── 說話與公告 ─────────────

// 紅袖回客官的話只有本人看得到（使用者指示，2026-12-22），所以不用 say 指令。
private void talk(object who, string msg)
{
    if( objectp(who) ) tell_object(who, name() + "說道﹕" + HIG + msg + "\n" NOR);
}

// 搖盅、掀盅：賭坊裡的人都看得到；押了注先離開的人也另外看到。
private void show(string msg)
{
    object room = environment();

    msg = name() + msg + "\n";
    if( room ) tell_room(room, msg);
    foreach(object who in order)
        if( objectp(who) && environment(who) != room ) tell_object(who, msg);
}

// 下注提醒與下好離手是對全場說的（使用者指示，2026-12-23）。
private void announce(string msg)
{
    show("說道﹕" + HIG + msg + NOR);
}

private void broadcast(string msg)
{
    message("channel:gamble", HIR "【賭坊】" + msg + "\n" NOR,
        filter_array(users(), (: environment($1) :)));
}

void close_business()
{
    if( !in_business || rolling || sizeof(bets) ) return;
    in_business = 0;
    broadcast("如意賭坊由於目前沒有顧客，暫時停業。");
}

private void restart_idle_timer()
{
    remove_call_out("close_business");
    call_out("close_business", IDLE_SECONDS);
}

// ───────────── 押哪一門 ─────────────

// 傳回 ({ 門, 顯示名稱 })；看不懂傳回 0。
//   05＝單骰五、5＝總點五、555＝豹子五、same＝任何豹子（使用者決定，2026-12-22）。
private string *parse_gate(string s)
{
    int n;

    s = lower_case(replace_string(s, " ", ""));
    switch(s) {
    case "big":   case "大":   return ({ "big", "大" });
    case "small": case "小":   return ({ "small", "小" });
    case "same":  case "豹子": return ({ "same", "豹子" });
    }
    for(n = 1; n <= 6; n++) {
        if( s == "0" + n ) return ({ "d" + n, "單骰" + chinese_number(n) });
        if( s == "" + n + n + n ) return ({ "t" + n, "豹子" + chinese_number(n) });
    }
    // 三點、十八點只有豹子開得出來，跟豹子一、豹子六是同一門。
    if( s == "3" ) return ({ "t1", "總點三" });
    if( s == "18" ) return ({ "t6", "總點十八" });
    for(n = 4; n <= 17; n++)
        if( s == "" + n ) return ({ "s" + n, "總點" + chinese_number(n) });
    return 0;
}

// 這一門開出 d 時一賠幾；0 = 沒押中。
private int odds(string gate, int *d)
{
    int sum = d[0] + d[1] + d[2], triple = (d[0] == d[1] && d[1] == d[2]), n;

    switch(gate) {
    case "big":   return !triple && sum >= 11;
    case "small": return !triple && sum <= 10;
    case "same":  return triple ? ODDS_SAME : 0;
    }
    n = to_int(gate[1..]);
    switch(gate[0..0]) {
    case "t": return triple && d[0] == n ? ODDS_TRIPLE : 0;
    case "s": return sum == n ? ODDS_TOTAL[n] : 0;
    case "d": return sizeof(filter_array(d, (: $1 == $2 :), n));
    }
    return 0;
}

private int total_bet(object who)
{
    int total = 0;

    foreach(mixed *b in bets[who]) total += b[1];
    return total;
}

private int can_pay(object who, int amount)
{
    return (int)who->query("bank_account") >= amount * GOLD_VALUE;
}

// ───────────── 賭桌與水牌 ─────────────

private string show_name(object who)
{
    return who->name(1) + "(" + capitalize(who->query("id")) + ")";
}

string bets_string()
{
    string str = "";

    foreach(object who in order) {
        string label;

        if( !objectp(who) || !bets[who] ) continue;
        label = show_name(who);
        foreach(mixed *b in bets[who]) {
            str += "  " + cjk_pad(label, 28) + cjk_pad(b[2], 12) + chinese_number(b[1]) + "兩黃金\n";
            label = "";     // 同一個人的第二門起不重複名字
        }
    }
    return str == "" ? "桌上還沒有人下注。\n" : "這一把桌上的注：\n" + str;
}

string board_string()
{
    if( !sizeof(board) ) return "水牌擦得乾乾淨淨，一個字也沒有。";
    return "水牌上寫著最近開出的點數，最上頭的是剛開的一把：\n  " + implode(board, "\n  ");
}

// ───────────── 下注 ─────────────

int do_bet(string arg)
{
    object me = this_player();
    string which, *gate;
    int amount;

    if( !arg || sscanf(arg, "%d for %s", amount, which) != 2 )
        return notify_fail("你要在哪一門押幾兩黃金？看看賭桌 (look table) 就知道怎麼押。\n");
    if( rolling ) {
        talk(me, "盅已經搖了，客官等下一把吧。");
        return 1;
    }
    if( !(gate = parse_gate(which)) ) {
        which = replace_string(which, " ", "");
        if( which == "1" || which == "2" )
            talk(me, "三顆骰子可開不出這個總點，客官若要押單骰，得寫成 0" + which + "。");
        else
            talk(me, "客官要押哪一門？桌邊的規矩寫得清清楚楚，先看看再押不遲。");
        return 1;
    }
    if( amount < MIN_BET || amount > MAX_BET ) {
        talk(me, "本坊的規矩，每門最少押一兩黃金，最多一百兩。");
        return 1;
    }
    if( bets[me] ) {
        foreach(mixed *b in bets[me]) {
            if( b[0] == gate[0] ) {
                talk(me, b[2] == gate[1] ? "這一門客官已經押過了，下好離手。"
                    : gate[1] + "跟" + b[2] + "是同一門，客官已經押過了。");
                return 1;
            }
            if( (b[0] == "big" && gate[0] == "small") || (b[0] == "small" && gate[0] == "big") ) {
                talk(me, "大小只能挑一邊，客官可別兩頭都想占。");
                return 1;
            }
        }
        if( sizeof(bets[me]) >= MAX_GATES ) {
            talk(me, "一把最多押三門，客官已經押滿了。");
            return 1;
        }
    } else if( sizeof(bets) >= MAX_PLAYERS ) {
        talk(me, "這把桌邊已經坐滿了，客官等下一把吧。");
        return 1;
    }
    // 這裡只看錢莊存款夠不夠付所有押的門，掀盅時才扣款。
    if( !can_pay(me, (bets[me] ? total_bet(me) : 0) + amount) ) {
        talk(me, "客官在錢莊的存款不夠這個數，本坊只從存款收注，不收現銀。");
        return 1;
    }

    if( !bets[me] ) {
        bets[me] = ({});
        order += ({ me });
    }
    bets[me] += ({ ({ gate[0], amount, gate[1] }) });
    tell_object(me, "你在『" + gate[1] + "』上押了" + chinese_number(amount) + "兩黃金。\n");

    if( sizeof(order) == 1 && sizeof(bets[me]) == 1 ) {
        remove_call_out("close_business");
        if( !in_business ) {
            in_business = 1;
            broadcast("如意賭坊開業囉！歡迎舊雨新知蒞臨如意賭坊。");
        }
        announce("有客官下注了，還有哪位要押的趕緊，片刻之後就開盅！");
        call_out("last_call", JOIN_SECONDS - 10);
        call_out("shake", JOIN_SECONDS);
    } else
        talk(me, "好，收下了！");
    return 1;
}

void last_call()
{
    if( !rolling ) announce("就要開盅了，還沒下注的趕緊！");
}

// ───────────── 開盅 ─────────────

// 下線的人從名單上拿掉。
private void drop_gone()
{
    order = filter_array(order, (: objectp($1) && interactive($1) :));
}

private void reset_round()
{
    bets = ([]);
    order = ({});
    rolling = 0;
    restart_idle_timer();
}

void shake()
{
    drop_gone();
    if( !sizeof(order) ) {
        reset_round();
        return;
    }
    rolling = 1;
    announce("下好離手！");
    show("扣緊骰盅搖了一陣，往桌上重重一放。");
    call_out("open_cup", TICK);
}

private string color_face(int n)
{
    return ((n == 1 || n == 4) ? HIR : HIM) + chinese_number(n) + NOR;
}

private string result_name(int *d)
{
    int sum = d[0] + d[1] + d[2];

    if( d[0] == d[1] && d[1] == d[2] ) return "豹子";
    return chinese_number(sum) + "點，" + (sum >= 11 ? "大" : "小");
}

// 全場看得到誰贏了多少，輸的人不公開；本人已經看到自己的明細，不再重複。押注後離開的人也看得到。
private void show_winner(object who, int net)
{
    object room = environment();
    string msg = show_name(who) + "贏了" + chinese_number(net) + "兩黃金。\n";

    if( room ) tell_room(room, msg, ({ who }));
    foreach(object ob in order)
        if( objectp(ob) && ob != who && environment(ob) != room ) tell_object(ob, msg);
}

// 結算一位客官：傳回 ({ 淨輸贏, 靠豹子贏得的兩數 })，都是兩數。
private int *settle(object who, int *d)
{
    int net = 0, back = 0, by_triple = 0, n;

    foreach(mixed *b in bets[who]) {
        n = odds(b[0], d);
        if( n ) {
            net += b[1] * n;
            back += b[1] * (n + 1);
            if( b[0] == "same" || b[0][0..0] == "t" ) by_triple += b[1] * n;
            tell_object(who, "『" + b[2] + "』押中了，贏得" + chinese_number(b[1] * n) + "兩黃金。\n");
        } else {
            net -= b[1];
            tell_object(who, "『" + b[2] + "』沒押中，輸了" + chinese_number(b[1]) + "兩黃金。\n");
        }
    }
    if( sizeof(bets[who]) > 1 )
        tell_object(who, net > 0 ? "這一把你一共贏了" + chinese_number(net) + "兩黃金。\n"
            : net < 0 ? "這一把你一共輸了" + chinese_number(-net) + "兩黃金。\n"
            : "這一把你不輸不贏。\n");
    if( back ) who->add("bank_account", back * GOLD_VALUE);
    who->save();
    tell_object(who, "你在錢莊的存款還有" + BALANCE_CMD->money_string(who->query("bank_account")) + "。\n");
    return ({ net, by_triple });
}

// 從錢莊存款收錢；存款不夠傳回 0。
private int collect(object who, int amount)
{
    if( !can_pay(who, amount) ) return 0;
    who->add("bank_account", -amount * GOLD_VALUE);
    return 1;
}

// 掀盅：收錢、開骰、付錢在同一刻完成，中途斷線的人不會白白損失。
void open_cup()
{
    object *players = ({});
    int *d;
    mapping result = ([]);
    string *winners = ({});

    drop_gone();
    foreach(object who in order) {
        if( !collect(who, total_bet(who)) ) {
            talk(who, "客官的存款付不出這些注，這把就算了。");
            continue;
        }
        players += ({ who });
    }
    if( !sizeof(players) ) {
        show("看了看桌面，把骰盅又收了回去。");
        reset_round();
        return;
    }

    d = sort_array(({ random(6) + 1, random(6) + 1, random(6) + 1 }), 1);
    show("掀開盅蓋，碗底是" + implode(map_array(d, (: color_face :)), "、") + "，"
        + HIG + result_name(d) + NOR + "。");
    board = ({ implode(map_array(d, (: chinese_number :)), "、") + "，" + result_name(d) }) + board;
    board = board[0..BOARD_SIZE - 1];

    foreach(object who in players) {
        result[who] = settle(who, d);
        if( result[who][1] )
            winners += ({ show_name(who) + "押中，贏得" + chinese_number(result[who][1]) + "兩黃金" });
    }
    foreach(object who in players)
        if( result[who][0] > 0 ) show_winner(who, result[who][0]);
    if( d[0] == d[2] )
        broadcast("如意賭坊開出豹子，三個" + chinese_number(d[0]) + "！"
            + (sizeof(winners) ? implode(winners, "；") + "。" : ""));
    reset_round();
}
