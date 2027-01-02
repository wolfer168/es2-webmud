// /d/chin/npc/shadow_ghost.c — 青邪封鬼戰事：佞白鬼將僭影（Shadow ghost，新補五位之一），在綠沼潛行出生。
// 設計見 docs/AREA_CHIN_WAR.md（使用者定案，2027-01-02、2027-01-03）：
//   HIB，60 S，戰勳 500。雙影牙匕、輕裝（影紗衣、無聲靴）。
//   潛行：出場就躲在暗處（隱藏值 SNEAK_HIDE，警覺比這高的人才看得到）；潛行時遇到人，先快速背刺再開打。
//   戰鬥中每回合 70% 改用快速背刺出手（傷害照瑯夷派快 b 的意思打折：一般背刺 170%，快 b 七成約 150%）。
//   血量（氣）少於一半就逃：脫離戰鬥往相鄰一格跑，地上留一串血跡寫出他往哪邊走；到了重新潛行，
//   3 tick 後才會再背刺。不回血；最多逃兩次，第三次就不跑了，打到死為止。
// 「佞白」「僭影」取踰越本分、以下犯上的意思（使用者定名，2027-01-02）。
// 共用規則見 chin_war_ghost.h。

#include "/d/chin/npc/chin_war_ghost.h"

#define SNEAK_HIDE      80
#define AMBUSH_PCT      170
#define QUICK_PCT       150
#define MAX_FLEE        2
#define REST_TICKS      3

static int flees, rest, stood;

#define DIR_NAME ([ "north": "北邊", "south": "南邊", "east": "東邊", "west": "西邊", \
    "northeast": "東北邊", "northwest": "西北邊", "southeast": "東南邊", "southwest": "西南邊", \
    "up": "上頭", "down": "底下", "enter": "裡頭", "out": "外頭" ])

void create()
{
    seteuid(getuid());
    war_ghost_setup(HIB, 500, "awe", "shadow");
    set_name("佞白鬼將僭影", ({ "shadow ghost", "ghost" }));
    general_setup(60);
    set("long", "一張慘白的臉﹐身子卻淡得像一層煙﹐總是貼著別人的背後站著﹐等你回頭時已經不在那裡。\n");
    setup();
    carry_object("/d/chin/npc/obj/shadow_fang_dagger")->wield("dagger");
    carry_object("/d/chin/npc/obj/shadow_fang_dagger")->wield("secondhand dagger");
    carry_object("/d/chin/npc/obj/shadow_gauze")->wear();
    carry_object("/d/chin/npc/obj/silent_boots")->wear();
    war_map_art();
    war_set_combat_chat();
    war_ghost_after_setup();
}

void hide() { set_temp("pending/hidden", SNEAK_HIDE); }

void war_arrive()
{
    hide();
    if( environment() ) tell_room(environment(), CYN "你背後好像有人輕輕笑了一聲﹐回頭卻什麼也沒有。\n" NOR);
}

// 潛行中遇到人：快速背刺。
int war_ambush(object ob)
{
    if( !query_temp("pending/hidden") || rest > 0 ) return 0;
    delete_temp("pending/hidden");
    message_vision(HIB "一團淡煙似的影子貼到了$n的背後 ...\n" NOR, this_object(), ob);
    kill_ob(ob);
    ob->fight_ob(this_object());
    war_extra_hit(ob, query_temp("weapon/dagger"), AMBUSH_PCT);
    return 1;
}

// 戰鬥中快速背刺。
void war_special()
{
    object victim = query_opponent();

    if( !objectp(victim) || environment(victim) != environment() ) return;
    message_vision(HIB "$N身子一淡﹐轉眼已繞到$n身後﹐影牙匕無聲無息地扎了下去！\n" NOR, this_object(), victim);
    war_extra_hit(victim, query_temp("weapon/dagger"), QUICK_PCT);
}

private void flee()
{
    object env = environment();
    mapping exits;
    string *dirs = ({}), dir;

    if( !objectp(env) || !mapp(exits = env->query("exits")) ) return;
    foreach( string d, mixed dest in exits )
        if( roam_ok(dest) ) dirs += ({ d });
    if( !sizeof(dirs) ) return;
    dir = dirs[random(sizeof(dirs))];
    flees++;
    remove_all_enemy();
    message_vision(HIB "$N身上中了幾處傷﹐身子一淡﹐化作一縷煙往" + (DIR_NAME[dir] || "遠處") + "飄去。\n" NOR, this_object());
    GO_CMD->main(this_object(), dir);
    if( environment() == env ) return;
    tell_room(env, CYN "地上留著一串淡淡的血跡﹐一路往" + (DIR_NAME[dir] || "遠處") + "去了。\n" NOR);
    hide();
    rest = REST_TICKS;
}

void war_passive()
{
    int max = query_stat_maximum("kee");

    if( rest > 0 ) rest--;
    if( !is_fighting() || max <= 0 || query_stat("kee") * 2 >= max ) return;
    if( flees < MAX_FLEE ) {
        flee();
        return;
    }
    if( !stood ) {
        stood = 1;
        command("say 好﹐好 ... 這回不跑了。");
    }
}
