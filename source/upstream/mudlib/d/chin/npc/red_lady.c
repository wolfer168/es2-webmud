// /d/chin/npc/red_lady.c — 舊站 NPC：紅衣女子（Red lady），青邪宮後花園破舊小屋最裡間（/d/chin/garden/lady_room）。
/*
LEGACY NPC. 名稱、英文 ID、敘述、年紀、性別、種族、裝備取自舊站畫面紀錄（DOCUMENTED，
docs/LEGACY_ROOM_NPC_COMPENDIUM.md）；職業、等級、強度、門派、行為依使用者提供的
「舊有 NPC 待製作清單」（2026-10-15）。
2027-01-03 放進地圖（原在 custom/legacy_npc/），設計見 docs/AREA_CHIN_WAR.md。
她就是梵雲飛的妻子梵夫人。看到血衣、聽完血衣上的事，會大叫「他沒死」（舊站原文）；
聽過這件事的人，才在小屋內的畫像後面找得到清風刀（/d/chin/garden/hut_inside.c 的 search 畫像）。
尚未製作的裝備（先空著）：短獵刀(Tanto)。
*/
inherit "/custom/legacy_npc/legacy_npc";

void create()
{
    seteuid(getuid());
    set_name("紅衣女子", ({ "red lady", "lady" }));
    set_race("human");
    set_class("fighter");
    set_level(40);
    set("gender", "female");
    set("age", 35);
    set("long",
        "一個身形婀娜的中年女子, 她豔美的臉龐和那如羊脂白玉般的肌膚, 不\n"
        "禁令你看傻了眼。她一臉茫然地看著你, 口中喃喃地唱著清淒的小調,\n"
        "你見到她的雙手染滿了血跡, 在她雪白的手臂上如一片片滿開的鮮紅牡\n"
        "丹 ...。\n");
    set("no_slave", 1);   // 任務人物：通靈之術附不上
    set_power("A");
    setup();
    carry_object("/d/npc/obj/white_dragon_plate")->wear();   // 混天白龍
    carry_object("/d/chin/npc/obj/iron_sword")->wield();   // 青鋼短劍
}

// 血衣（清風刀任務，/d/chin/npc/obj/bloodcloth.c，ID bloodcloth）：舊站原文四句，句間停一下；看完還給對方。
int accept_object(object who, object ob)
{
    if( !objectp(ob) || !ob->id("bloodcloth") || is_fighting() ) return 0;
    call_out("bloodcloth_react", 1, who, ob, 0);
    return 1;
}

void bloodcloth_react(object who, object ob, int step)
{
    if( !objectp(who) || environment(who) != environment() ) {
        if( objectp(ob) && environment(ob) == this_object() ) ob->move(environment());
        return;
    }
    switch( step ) {
    case 0:
        message_vision("$N聽過$n說完血衣上的內容﹐輕輕地將身子靠在$n身上﹐失魂落魄地盯著牆上的畫 ...\n",
            this_object(), who);
        break;
    case 1:
        command("emote 似乎想到了甚麼﹐自言自語地說﹕雲飛哥哥一直在這裡陪著我 ...");
        break;
    case 2:
        command("emote 又呆呆地沉默下來﹐盯著牆上的畫不言不語 ...");
        break;
    case 3:
        command("say 雲飛哥哥會回來的﹐他的佩刀還在這裡呢 ...");
        break;
    default:
        message_vision("$N突然臉色一變﹐縱身一躍大叫﹕他沒死！你沒死！！\n", this_object());
        who->set_temp("chin/red_lady_told", 1);
        if( objectp(ob) && environment(ob) == this_object() ) {
            if( ob->move(who) ) message_vision("$N把血衣塞回了$n手裡。\n", this_object(), who);
            else ob->move(environment());
        }
        return;
    }
    call_out("bloodcloth_react", 2, who, ob, step + 1);
}
