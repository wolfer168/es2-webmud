// /d/chin/npc/liu_kai_zhi.c — 青邪宮 NPC：劉愾之（Liu kai-zhi），V44 驛馬車內。
// 有人進車廂就喝一聲，把人推回車外（V46）；正在打鬥時不推。身上帶著寫給才丐的信。
// 被推出去過的人（到離線為止）再闖進來，他就直接動手，不再推人（行雲舞天腳任務，使用者同意 2026-12-11）。
// 設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
inherit "/custom/legacy_npc/legacy_npc";

void init()
{
    object ob = this_player();

    ::init();
    if( objectp(ob) && userp(ob) && living(this_object()) && !is_fighting() )
        call_out("push_out", 0, ob);
}

void push_out(object ob)
{
    if( !objectp(ob) || environment(ob) != environment() ) return;
    if( !living(this_object()) || is_fighting() ) return;
    if( ob->query_temp("chin/kaizhi_pushed") ) {
        command("say 又是你！");
        kill_ob(ob);
        return;
    }
    ob->set_temp("chin/kaizhi_pushed", 1);
    command("say 是誰！大膽！");
    message_vision("$N一掌推在$n胸口，硬生生把$n推出了車廂。\n", this_object(), ob);
    if( !ob->move("/d/chin/v46") ) return;
    message("vision", ob->name() + "跌跌撞撞地從車廂裡退了出來。\n", environment(ob), ({ ob }));
}

void create()
{
    seteuid(getuid());
    set_name("劉愾之", ({ "liu kai-zhi", "liu", "kai-zhi" }));
    set_race("human");
    set_class("fighter");
    set_level(20);
    set("gender", "male");
    set("age", 20);
    set("long", "一個風塵僕僕的年輕人，縮在驛馬車的車廂一角，懷裡緊緊護著什麼東西，聽見一點聲響便警覺地抬起頭來。看他的神色，像是一路上吃了不少苦頭。\n");
    set_power("B");
    setup();
    carry_object("/obj/area/obj/cloth")->wear();   // 布衣（設計表的 umber_robe 不存在，先穿布衣）
    carry_object("/d/chin/npc/obj/letter");
}
