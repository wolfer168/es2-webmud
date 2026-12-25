// /d/clan/treasure.c — 珍寶閣（範本）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-07）。
// 不經 NPC，直接在房裡 list 看貨、buy 買貨；價格照物品本身的價值，庫存每次房間重置時補滿。
// 出口由 /daemon/misc/clan_d.c 接上：south 幫派大廳、enter 庫房內。

#include <room.h>
#include <command.h>

inherit ROOM;

#include "/d/clan/clan_room.h"

void create()
{
    set("short", "珍寶閣");
    set("long", @LONG
珍寶閣是大廳後頭的一座兩層木樓，四壁貨架直頂到樑下，符紙、丹爐、丹鼎與乾糧分門別類，碼得整整齊齊。櫃檯後掛著一塊小木牌，寫明各樣物資的價錢。最裡頭一道厚重的鐵門半掩著，門上的大鎖少說也有十來斤重。
LONG
    );
    set("no_recall", 1);    // 佈有禁制，陰風飛不進來也飛不出去（其他法術照常）
    set("objects", ([ "/d/clan/npc/treasure_guard" : 2 ]));
    setup();
}

// 貨品：檔案、庫存上限。順序就是清單的順序。
#define GOODS ({ \
    ({ "/custom/item/scroll/blank",        3000 }), \
    ({ "/custom/item/scroll/yin",          1000 }), \
    ({ "/custom/item/scroll/yang",         1000 }), \
    ({ "/custom/item/scroll/nature",       1000 }), \
    ({ "/obj/alchemist/heat_furnace",        20 }), \
    ({ "/obj/food/manto",                    50 }), \
    ({ "/obj/alchemist/heat_reactor",       100 }), \
    ({ "/custom/item/ancient_bag_plus",       5 }), \
    ({ "/d/npc/obj/waterskin",                5 }), \
    ({ "/d/npc/obj/bait",                  5000 }), \
})

int *stock;

// 房間重置時由 clan_room.h 的 reset() 呼叫：庫存補滿。
void restock()
{
    int i;

    stock = allocate(sizeof(GOODS));
    for(i = 0; i < sizeof(GOODS); i++) stock[i] = GOODS[i][1];
}

private int is_stack(object ob) { return function_exists("set_amount", ob) ? 1 : 0; }

// 單價：一個（一張、一根）的價錢。
private int unit_price(object ob)
{
    if( is_stack(ob) && ob->query("base_value") ) return ob->query("base_value");
    return ob->query("value");
}

private string money(int amount) { return BALANCE_CMD->money_string(amount); }

// 由 clan_room.h 的 init() 呼叫。
void room_actions()
{
    add_action("do_list", "list");
    add_action("do_buy", "buy");
}

int do_list(string arg)
{
    object ob;
    string msg;
    int i;

    if( !pointerp(stock) ) restock();
    msg = "櫃檯後的小木牌上寫著貨單﹕\n"
        + "──────────────────────────────────\n";
    for(i = 0; i < sizeof(GOODS); i++) {
        ob = load_object(GOODS[i][0]);
        msg += sprintf("%2d. %s %s 尚存 %s\n", i + 1,
            cjk_pad(ob->name(1) + "(" + ob->query("id") + ")", 32),
            cjk_pad("每" + (ob->query("base_unit") || ob->query("unit")) + money(unit_price(ob)), 22),
            stock[i] > 0 ? chinese_number(stock[i]) + (ob->query("base_unit") || ob->query("unit")) : "已售完");
    }
    msg += "──────────────────────────────────\n";
    write(msg);
    return 1;
}

private int is_number(string s)
{
    int n;
    return sscanf(s, "%d", n) == 1 && ("" + n) == s;
}

// 錯誤也 return 1：不然會被系統的 buy 指令（向 NPC 購買）蓋掉訊息。
private int say_no(string msg) { write(msg); return 1; }

int do_buy(string arg)
{
    object me = this_player(), proto, ob;
    string what, *words, unit_name;
    int i, idx, count, price, weight, pick, *matches;

    if( !arg ) return say_no("你要買什麼東西﹖先看看貨單 (list) 吧。用法﹕buy <數量> <名稱或編號>﹐例如 buy 20 manto﹔同名的貨在名稱後面加數字指定第幾種﹐例如 buy 10 scroll 2。\n");
    if( !pointerp(stock) ) restock();

    // 寫法（使用者指示，2026-12-07，同各地 MUD 的習慣）：
    //   數量一律放在前面，名稱後面的數字是「第幾種」：
    //   buy scroll 買一張第一種 scroll、buy scroll 2 買一張第二種、buy 10 scroll 2 買十張第二種；
    //   buy 20 manto 買二十個饅頭；也可以用貨單編號：buy 3、buy 10 3。
    words = explode(arg, " ") - ({ "" });
    count = 0;
    if( sizeof(words) > 1 && is_number(words[0]) ) {
        count = to_int(words[0]);
        words = words[1..];
    }
    pick = 1;
    if( sizeof(words) > 1 && is_number(words[<1]) ) {
        pick = to_int(words[<1]);
        words = words[0..<2];
    }
    what = implode(words, " ");

    idx = -1;
    if( is_number(what) ) {
        i = to_int(what);
        if( pick == 1 && i >= 1 && i <= sizeof(GOODS) ) idx = i - 1;
    } else {
        matches = ({});
        for(i = 0; i < sizeof(GOODS); i++)
            if( load_object(GOODS[i][0])->id(what) ) matches += ({ i });
        if( sizeof(matches) && (pick < 1 || pick > sizeof(matches)) )
            return say_no("貨單上叫 " + what + " 的只有" + chinese_number(sizeof(matches)) + "種。\n");
        if( sizeof(matches) ) idx = matches[pick - 1];
    }
    if( !count ) count = 1;
    if( count < 1 ) return say_no("你要買多少﹖\n");
    if( idx < 0 ) return say_no("貨單上沒有這樣東西。\n");

    proto = load_object(GOODS[idx][0]);
    unit_name = proto->query("base_unit") || proto->query("unit");
    if( stock[idx] < 1 ) return say_no(proto->name(1) + "已經賣完了﹐等珍寶閣補貨吧。\n");
    if( count > stock[idx] )
        return say_no(proto->name(1) + "只剩" + chinese_number(stock[idx]) + unit_name + "了。\n");
    if( !is_stack(proto) && count > 10 )
        return say_no("這東西一次最多只能買十" + unit_name + "。\n");

    // 先確定拿得動、身上有空位，再收錢。
    weight = is_stack(proto) ? proto->query("base_weight") * count : proto->weight() * count;
    if( me->query_encumbrance() + weight > me->query_strength("carriage") )
        return say_no("這麼多" + proto->name(1) + "你拿不動﹐少買一些吧。\n");
    if( sizeof(all_inventory(me)) + (is_stack(proto) ? 1 : count)
        > (me->query_max_items() || 20) )   // 20：重開前舊人物沒有這個函式
        return say_no("你身上已經沒有空位再攜帶這麼多東西了。\n");

    price = unit_price(proto) * count;
    if( me->can_afford(price) != 1 ) return say_no("你身上的錢不夠。\n");
    me->pay_money(price);
    stock[idx] -= count;

    message_vision("$N在櫃檯上留下" + money(price) + "﹐自架上取了" + chinese_number(count)
        + unit_name + proto->name(1) + "。\n", me);
    if( is_stack(proto) ) {
        ob = new(GOODS[idx][0]);
        ob->set_amount(count);
        ob->move(me);
    } else
        for(i = 0; i < count; i++) new(GOODS[idx][0])->move(me);
    return 1;
}
