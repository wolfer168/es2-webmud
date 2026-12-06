// /d/snow/clan_store.c — 幫派庫房（範本）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-06）。
// 不經 NPC，直接在房裡 list 看貨、buy 買貨（使用者指示，2026-12-06）；價格照物品本身的價值，
// 庫存每次房間重置時補滿。出口由 /daemon/misc/clan_d.c 接上：south 大廳。

#include <room.h>
#include <command.h>

inherit ROOM;

#include "/d/snow/clan_room.h"

void create()
{
    set("short", "庫房");
    set("long", @LONG
庫房裏光線昏暗，一排排木架直頂到樑下，堆滿了封箱的貨物、成綑的布匹與繩索。地上的木箱貼著封條，角落擱著幾袋米糧，透著乾草與桐油的氣味。門邊一張舊帳桌，帳簿翻得起了毛邊，看得出進出頻繁。
LONG
    );
    set("no_recall", 1);    // 佈有禁制，陰風飛不進來也飛不出去（其他法術照常）
    set("no_fight", 1);
    setup();
}

// 貨品：檔案、庫存上限。順序就是清單的順序。
#define GOODS ({ \
    ({ "/custom/item/scroll/blank",        5000 }), \
    ({ "/obj/alchemist/heat_firewood",     5000 }), \
    ({ "/obj/alchemist/heat_furnace",        20 }), \
    ({ "/obj/food/manto",                   300 }), \
    ({ "/obj/alchemist/heat_reactor",       100 }), \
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
    msg = "庫房的帳桌上擺著一份貨單﹕\n"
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

// 錯誤也 return 1：不然會被系統的 buy 指令（向 NPC 購買）蓋掉訊息。
private int say_no(string msg) { write(msg); return 1; }

int do_buy(string arg)
{
    object me = this_player(), proto, ob;
    string what, *words, unit_name;
    int i, idx, count, price, weight;

    if( !arg ) return say_no("你要買什麼東西﹖先看看貨單 (list) 吧。用法﹕buy <名稱或編號> <數量>﹐例如 buy manto 20。\n");
    if( !pointerp(stock) ) restock();

    // buy <名稱或編號> [數量]，也接受系統 buy 的寫法 buy <數量> <名稱>
    words = explode(arg, " ") - ({ "" });
    count = 1;
    if( sizeof(words) > 1 && sscanf(words[<1], "%d", i) == 1 && ("" + i) == words[<1] ) {
        count = i;
        words = words[0..<2];
    } else if( sizeof(words) > 1 && sscanf(words[0], "%d", i) == 1 && ("" + i) == words[0] ) {
        count = i;
        words = words[1..];
    }
    what = implode(words, " ");
    if( count < 1 ) return say_no("你要買多少﹖\n");

    idx = -1;
    if( sscanf(what, "%d", i) == 1 && ("" + i) == what ) {
        if( i >= 1 && i <= sizeof(GOODS) ) idx = i - 1;
    } else
        for(i = 0; i < sizeof(GOODS); i++)
            if( load_object(GOODS[i][0])->id(what) ) { idx = i; break; }
    if( idx < 0 ) return say_no("貨單上沒有這樣東西。\n");

    proto = load_object(GOODS[idx][0]);
    unit_name = proto->query("base_unit") || proto->query("unit");
    if( stock[idx] < 1 ) return say_no(proto->name(1) + "已經賣完了﹐等庫房補貨吧。\n");
    if( count > stock[idx] )
        return say_no(proto->name(1) + "只剩" + chinese_number(stock[idx]) + unit_name + "了。\n");
    if( !is_stack(proto) && count > 10 )
        return say_no("這東西一次最多只能買十" + unit_name + "。\n");

    // 先確定拿得動、身上有空位，再收錢。
    weight = is_stack(proto) ? proto->query("base_weight") * count : proto->weight() * count;
    if( me->query_encumbrance() + weight > me->query_strength("carriage") )
        return say_no("這麼多" + proto->name(1) + "你拿不動﹐少買一些吧。\n");
    if( sizeof(all_inventory(me)) + (is_stack(proto) ? 1 : count) > 20 )
        return say_no("你身上已經沒有空位再攜帶這麼多東西了。\n");

    price = unit_price(proto) * count;
    if( me->can_afford(price) != 1 ) return say_no("你身上的錢不夠。\n");
    me->pay_money(price);
    stock[idx] -= count;

    message_vision("$N在帳桌上留下" + money(price) + "﹐自架上取了" + chinese_number(count)
        + unit_name + proto->name(1) + "。\n", me);
    if( is_stack(proto) ) {
        ob = new(GOODS[idx][0]);
        ob->set_amount(count);
        ob->move(me);
    } else
        for(i = 0; i < count; i++) new(GOODS[idx][0])->move(me);
    return 1;
}
