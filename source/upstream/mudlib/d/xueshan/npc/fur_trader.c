// /d/xueshan/npc/fur_trader.c — 雪嶺村 NPC：皮貨商（Fur trader），在皮貨攤。
// 解牲技巧的肉皮照全價收購（物品的 butcher_price；使用者定案，2027-01-01：只有雪山區收購，
// 別處不收，當鋪半價）。另賣鋤頭給要上山挖東西的人。
// 設計：專案設計頁 snowmt/design/index.html；區域文件 docs/AREA_XUESHAN.md（使用者定案，2027-01-01）。

#include <npc.h>

inherit F_VILLAGER;
inherit F_VENDOR;

void init()
{
    ::init();
    add_action("do_vendor_list", "list");
}

void create()
{
    seteuid(getuid());
    set_name("皮貨商", ({ "fur trader", "fur", "trader" }));
    set_race("human");
    set_class("commoner");
    set_level(10);
    set("gender", "male");
    set("age", 50);
    set("attitude", "peaceful");
    set("long", "一個裹著狐皮大氅的商人，攤子上掛滿了硝好的獸皮，一邊撥著算盤，一邊打量著每個從山上下來的獵戶，看誰肩上扛著好貨。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "say 新鮮的獸肉、獸皮，有多少收多少，價錢公道。" :),
        (: command, "emote 拎起一張獸皮對著光瞧了瞧，滿意地點了點頭。" :),
    }));
    set("merchandise", ([
        "/d/npc/obj/hoe" : 5,
    ]));
    // 任務 NPC（收購解牲所得）：不可被通靈之術附身（使用者指示，2026-12-21）。
    set("no_slave", 1);
    set_power("C");
    setup();
}

private void pay(object who, int amount)
{
    object ob;

    if( amount / 100 ) {
        ob = new(SILVER_OB);
        ob->set_amount(amount / 100);
        if( !ob->move(who) ) ob->move(environment(who));
    }
    if( amount % 100 ) {
        ob = new(COIN_OB);
        ob->set_amount(amount % 100);
        if( !ob->move(who) ) ob->move(environment(who));
    }
}

private string money_text(int amount)
{
    if( amount < 100 ) return chinese_number(amount) + "文錢";
    return chinese_number(amount / 100) + "兩銀子"
        + (amount % 100 ? "又" + chinese_number(amount % 100) + "文錢" : "");
}

int accept_object(object who, object ob)
{
    int price, amount;

    if( !ob->query("butcher_goods") || (price = ob->query("butcher_price")) < 1 ) {
        command("say 俺只收獸肉、獸皮，別的東西你拿去別處吧。");
        return 0;
    }
    amount = ob->query_amount();
    if( amount < 1 ) amount = 1;
    price *= amount;
    command("emote 接過" + ob->name() + "掂了掂，撥了幾下算盤。");
    pay(who, price);
    message_vision("$N數了" + money_text(price) + "交給$n。\n", this_object(), who);
    // 收下的東西不留在身上，一交到手就銷毀（使用者指示，2027-01-02）。
    call_out("drop_goods", 0, ob);
    return 1;
}

void drop_goods(object ob)
{
    object item;

    if( objectp(ob) && environment(ob) == this_object() ) destruct(ob);
    // 同一種東西交到手上會併成一堆，保險起見把身上收來的肉皮都清掉。
    foreach( item in all_inventory(this_object()) )
        if( item->query("butcher_goods") ) destruct(item);
}
