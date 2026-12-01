// han_muzhi.c — 韓慕之：武威軍營的軍師，軍師帳裡掌管軍功簿；任務三（糧倉失火）的發起人。
// 設計見 docs/AREA_WUWEI.md 任務三：ask 軍師 about 糧倉 起頭，查完線索把密信交給他，
// 奸細現形、打倒後回來向他報告，傳授鐵壁身法並加戰場功勳。
#include <npc.h>
#include <ansi.h>
#include "/d/wuwei/wuwei.h"

inherit F_VILLAGER;

#define SPY_FILE "/d/wuwei/npc/spy"
#define MERIT_REWARD 2500
#define SKILL_ID "iron_wall_steps"

void finish_quest(object who);
void reveal_spy(object who);

void create()
{
    seteuid(getuid());
    set_name("韓慕之", ({ "han muzhi", "han", "muzhi" }));
    set("title", "軍師");
    set_race("human");
    set_class("scholar");
    set_level(35);
    set("gender", "male");
    set("age", 48);
    set("long", "韓慕之是武威軍營的軍師，一身白色長衫，案頭堆著軍功簿與名冊，眉心有兩道深深的豎紋，看來最近睡得不好。\n");
    set_power("B");
    setup();
    carry_object("/d/npc/obj/white_scholar_dress")->wear();
    carry_object("/obj/area/obj/pen")->wield();
}

int accept_fight() { return 0; }

// 這位玩家的奸細是否還在。
private object find_spy(object who)
{
    object ob;

    foreach(ob in children(SPY_FILE))
        if( objectp(ob) && clonep(ob) && environment(ob) && ob->query_owner_id() == who->query("id") )
            return ob;
    return 0;
}

private void spawn_spy(object who)
{
    string *rooms = ({ "/d/wuwei/road_c", "/d/wuwei/road_e", "/d/wuwei/road_w" });
    object spy;

    spy = new(SPY_FILE);
    spy->set_owner_id(who->query("id"));
    spy->move(rooms[random(sizeof(rooms))]);
}

private void run_cmds(string *cmds)
{
    string c;

    foreach(c in cmds) command(c);
}

void accept_inquiry(object who, string key)
{
    int stage;

    if( member_array(key, ({ "糧倉", "縱火", "內奸", "奸細", "案子", "任務", "軍務" })) == -1 ) {
        command("say 有事直說，軍中事務繁雜。");
        return;
    }
    if( who->query("custom_faction") != FACTION ) {
        command("say 營中的事，不便讓外人過問。");
        return;
    }
    if( who->query("soldier/from_fighter") ) {
        command("say 你原是練家子出身，營裡這點事不勞你費心。");
        return;
    }
    if( who->query(GS_DONE) ) {
        command("say 多謝壯士，軍糧雖然燒了，軍心總算保住了。");
        return;
    }

    stage = who->query(GS_STAGE);
    switch( stage ) {
    case 0:
        who->set(GS_STAGE, 1);
        do_chat(({
            (: run_cmds, ({ "emote 揉著眉心，案上的名冊翻得起了毛邊。" }) :),
            (: run_cmds, ({ "say 糧倉叫人燒了半倉，這營裡頭，怕是出了內奸。",
                            "say 壯士若肯幫忙查一查，武威軍營感激不盡。" }) :),
            (: run_cmds, ({ "say 糧倉、伙房、馬廄，都去仔細瞧瞧，別放過一處角落。" }) :),
        }));
        break;
    case 1:
        command("say 糧倉、伙房、馬廄，都去仔細瞧瞧，別放過一處角落。");
        break;
    case 2:
        command("say 糧倉查過了，馬廄那邊也留意一下。");
        break;
    case 3:
        command("say 拿到了什麼憑據？有的話交給我對照名冊。");
        break;
    case 4:
    case 5:
        // 奸細是每位玩家各自一份，下線、伺服器重開、時間到都會消失（進度還記在玩家身上）。
        // 進度 4、5 時奸細不在了，就退回 4 並重新放一個，玩家才能繼續查（使用者回報，2026-12-01）。
        if( !find_spy(who) ) {
            who->set(GS_STAGE, 4);
            spawn_spy(who);
            command("say 那人又在營道上走動了，你再留心看看。");
        } else if( stage == 4 )
            command("say 他是巡營隊裡的人，壯士一個個看仔細，留意他們腳上的靴子。");
        else
            command("say 他往轅門逃了，快追！");
        break;
    case 6:
        do_chat(({
            (: run_cmds, ({ "say 多謝壯士。軍糧雖然燒了，軍心總算保住了。" }) :),
            (: run_cmds, ({ "emote 從案下取出一卷舊圖譜遞給你。",
                            "say 這是軍陣中進退的步法，就當謝禮。" }) :),
            (: finish_quest($(who)) :),
        }));
        break;
    }
}

// 任務完成：傳授鐵壁身法（先得初學乍練，之後自己練成）、加戰場功勳。
void finish_quest(object who)
{
    if( !objectp(who) || environment(who) != environment(this_object()) ) return;
    if( who->query(GS_STAGE) != 6 ) return;
    who->delete(GS_STAGE);
    who->delete(GS_FIRE);
    who->delete(GS_SHOE);
    who->set(GS_DONE, 1);
    who->gain_score("military service", MERIT_REWARD);
    if( !who->query_learn(SKILL_ID) ) who->set_learn(SKILL_ID, 1);
    tell_object(who, HIY "你從韓慕之手中接過舊圖譜，照著圖上的步法比劃了幾遍，漸漸摸到了門道。\n" NOR);
}

// 把密信（任務三）或火摺子交給軍師。
int accept_object(object who, object ob)
{
    string clue;

    if( !userp(who) ) return 0;
    clue = ob->query("wuwei_clue");
    if( !clue ) return 0;
    if( who->query("custom_faction") != FACTION || who->query(GS_DONE) ) return 0;

    if( clue == "fire" ) {
        command("say 這火摺子不是軍中的樣式，查查是誰帶進營裡的。");
        return 0;
    }
    // 密信
    if( who->query(GS_STAGE) != 3 ) {
        command("say 這信的來歷我還不清楚，你先去查個明白。");
        return 0;
    }
    who->set(GS_STAGE, 4);
    call_out("destroy_item", 1, ob);
    do_chat(({
        (: run_cmds, ({ "emote 對著名冊與密信比了又比，神色一沉。" }) :),
        (: run_cmds, ({ "say 這種收筆，營中只有一個人這樣寫。",
                        "say 他是巡營隊裡的人，壯士自己留心看看。",
                        "say 一個個看仔細，留意他們腳上的靴子。" }) :),
        (: reveal_spy($(who)) :),
    }));
    return 1;
}

void destroy_item(object ob)
{
    if( objectp(ob) ) destruct(ob);
}

void reveal_spy(object who)
{
    if( objectp(who) && !find_spy(who) ) spawn_spy(who);
}
