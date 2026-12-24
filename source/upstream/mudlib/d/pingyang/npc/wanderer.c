// /d/pingyang/npc/wanderer.c — 平陽山山腳小店的江湖客（新做，武者 30 B，不主動攻擊）。
// 店裡有客人時，偶爾和店小二一搭一唱地閒聊，帶出平陽寨與武威軍營的背景（docs/AREA_PINGYANG.md）。

#include <npc.h>
inherit F_FIGHTER;

#define GOSSIP ({ \
    ({ "wanderer", "小二，這陣子山上的人下來得勤啊，一扛就是幾十斤乾糧。" }), \
    ({ "waiter",   "可不是，平陽寨的爺們給錢爽快，從來不賒帳。" }), \
    ({ "wanderer", "聽說寨主公孫一笑當年是官軍裡的好漢，被自家主帥賣了才落的草。" }), \
    ({ "waiter",   "噓，小聲點，聽說那位主帥如今就坐鎮在武威軍營。" }), \
    ({ "wanderer", "難怪，往常這條路上三天兩頭有巡營的官兵，這個月倒一個也沒見著。" }), \
    ({ "waiter",   "客官，喝酒就喝酒，山上的事，咱們還是少打聽的好。" }), \
})

private int gossiping = 0;

int start_gossip();

void create()
{
    seteuid(getuid());
    set_name("江湖客", ({ "wanderer" }));
    set_race("human");
    set_class("fighter");
    set_level(30);
    set("gender", "male");
    set("age", 35);
    set("attitude", "peaceful");
    set("long", "一個風塵僕僕的江湖客，斗笠擱在桌邊，佩刀橫在膝上，一壺酒喝得極慢，耳朵卻一直留意著店裡的動靜。\n");
    set("chat_chance", 3);
    set("chat_msg", ({ (: start_gossip :) }));
    set_power("B");
    setup();
    carry_object("/obj/area/obj/cloth")->wear();
    carry_object("/obj/area/obj/blade")->wield();
}

// 店裡有玩家、店小二也在，才開始聊；一輪六句，每句隔 1 tick（2 秒）。
int start_gossip()
{
    object room = environment();

    if( gossiping || !room || is_fighting() || !present("waiter", room) ) return 0;
    if( !sizeof(filter_array(all_inventory(room), (: userp :))) ) return 0;
    gossiping = 1;
    call_out("gossip_line", 0, 0);
    return 1;
}

void gossip_line(int i)
{
    object room = environment(), who;
    mixed *lines = GOSSIP;

    if( !room || i >= sizeof(lines) || is_fighting() ) {
        gossiping = 0;
        return;
    }
    who = lines[i][0] == "waiter" ? present("waiter", room) : this_object();
    if( !objectp(who) || !living(who) ) {
        gossiping = 0;
        return;
    }
    if( who == this_object() ) command("say " + lines[i][1]);
    else who->gossip_say(lines[i][1]);
    call_out("gossip_line", 2, i + 1);
}
