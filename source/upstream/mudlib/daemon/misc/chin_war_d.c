// /daemon/misc/chin_war_d.c — 「青邪封鬼」戰事管理。NEW（設計見 docs/AREA_CHIN_WAR.md，使用者定案 2027-01-02、2027-01-03）。
//
// 流程：
//   青邪宮後花園最裡面的祭壇（/d/chin/garden/altar）sacrifice 破蠡的虎心 → 虎心用掉，醞釀四句（每 tick 一句），
//   接著全服廣播三句（白色閃電 → 某某擅闖青邪禁地 → 烏雲鬼哭），第三句一出就開戰；從獻祭到開戰共 6 tick。
//   開戰時十二鬼將（太蠻馱八隻，共十九隻）與鬼兵二十隻在各自的出生房間生出來，之後自己走動、遇人就打
//   （/d/chin/npc/chin_war_ghost.h）。石門整場開著，讓後花園的人出得來。
//   十二鬼將全部倒下，鬼王顝蛪在青邪宮宮前（n40）現身；30 分鐘內打倒顝蛪就是封印成功，
//   時間到還沒打倒就是封印失敗，鬼物全部飄回後院的封印。
//
// 規則：
//   只要有虎心就能開；進行中（含醞釀）不能再開，有結果之後可以馬上再開，沒有冷卻。
//   青邪戰勳（score/chin_war）只給親手打倒鬼物的玩家；開戰、協助、封印成功都不另外給。
//   太蠻馱八隻：每倒下一隻，其他活著的太蠻馱都升 5 級、傷害力 +5、精氣神全滿；戰勳照倒下的順序 10、20……80。
//   戰事結束時，所有鬼物收走，鬼將的魂魄一起飄回封印，玩家身上的減益一起解除。
//
// 查戰勳：me->query_score("chin_war")；給戰勳：me->gain_score("chin_war", n)（feature/char/score.c）。

#include <ansi.h>

#define TICK            2
#define WAR_LIMIT       1800    // 開戰後 30 分鐘沒打倒顝蛪就收兵
#define WAR_LOG_D       "/daemon/misc/war_log_d"
#define CHIN            "/d/chin/"
#define CN              "/d/chin/npc/"
#define GARDEN_PATH     "/d/chin/garden/path"
#define KING_ROOM       "/d/chin/n40"

// 鬼將：檔名 → 出生房間（使用者在青邪宮全圖上定的，2027-01-03）。
#define GENERALS ({ \
    ({ "tiger_ghost", "p42" }), ({ "ghost_four", "n34" }), ({ "corpse_ghost", "p14" }), \
    ({ "heal_ghost", "n44" }), ({ "naro_ghost", "p46" }), ({ "white_ghost_leader", "n32" }), \
    ({ "owl_ghost", "n48" }), ({ "hag_ghost", "l30" }), ({ "uduo_ghost", "r28" }), \
    ({ "spine_ghost", "t48" }), ({ "shadow_ghost", "j48" }), \
    ({ "white_ghost", "b32" }), ({ "white_ghost", "d32" }), ({ "white_ghost", "h32" }), ({ "white_ghost", "j32" }), \
    ({ "white_ghost", "b38" }), ({ "white_ghost", "j38" }), ({ "white_ghost", "b40" }), ({ "white_ghost", "h40" }) })
// 鬼兵（地府鬼卒）二十隻，兩三隻一組，不放草原。
#define SOLDIERS ([ "n24": 3, "n28": 2, "l32": 2, "p32": 3, "n36": 2, "r24": 2, "r46": 3, "p44": 3 ])

static int running;             // 0 沒事；1 醞釀中；2 戰事中
static int log_no, white_down;
static object *ghosts = ({}), *souls = ({}), king;
static mapping jobs_left = ([]);
static function *jobs = ({});

void create() { seteuid(getuid()); }

void start_war(object me, string opener);
void summon_king();
void end_war(int win);

int query_running() { return running; }
object *query_ghosts() { return ghosts - ({ 0 }); }
object *query_souls() { return souls - ({ 0 }); }
object query_king() { return king; }
int can_start() { return !running; }
int query_white_down() { return white_down; }

private object *in_game_users()
{
    return filter_array(users(), (: environment($1) :));
}

// 全頻廣播：前後各空一行，色碼在換行前收掉。
private void shout(string color, string msg)
{
    message("system", "\n" + color + msg + NOR + "\n", in_game_users());
}

// 青邪宮一帶（含後花園、往太乙觀的路）的人都聽得到。
private void area_msg(string msg)
{
    foreach( object u in in_game_users() ) {
        string f = base_name(environment(u));
        if( strsrch(f, CHIN) == 0 || strsrch(f, "/d/taiyi/") == 0 ) tell_object(u, msg);
    }
}

// 排一件生人的工作；每次 call_out 做幾件，避免一次生幾十個人超過執行量上限。
private void job(function f)
{
    jobs += ({ f });
    if( find_call_out("work") == -1 ) call_out("work", 0);
}

void work()
{
    int n;

    while( sizeof(jobs) && n < 6 ) {
        function f = jobs[0];
        jobs = jobs[1..];
        catch(evaluate(f));
        n++;
    }
    if( sizeof(jobs) ) call_out("work", 0);
}

// ------------------------------------------------------------------
// 開戰
// ------------------------------------------------------------------

#define BREW ({ \
    "刻紋裡的虎血一路流到壇腳﹐一點一點滲進了土裡。", \
    "小徑那頭的鬼鴉一下子全飛了起來﹐嘎嘎亂叫著四散逃開。", \
    "地底傳出一聲悶響﹐腳下的泥土跟著微微一震。" })

void start_brew(object me, object altar)
{
    if( running ) return;
    running = 1;
    message_vision(CYN "$N把虎心按進壇面的凹槽﹐虎血順著壇上的刻紋慢慢流了開去。\n" NOR, me);
    call_out("brew", TICK, 0, altar, me->name(1), me);
}

void brew(int step, object altar, string opener, object me)
{
    if( step < sizeof(BREW) ) {
        if( objectp(altar) ) tell_room(altar, CYN + BREW[step] + "\n" NOR);
        call_out("brew", TICK, step + 1, altar, opener, me);
        return;
    }
    switch( step - sizeof(BREW) ) {
    case 0:
        shout(HIY, "一道耀眼的白色閃電「蚩 !」地一聲如銀蛇般從青邪宮衝上雲霄！");
        break;
    case 1:
        shout(HIW, opener + "擅闖青邪禁地﹐三十年前封鬼之役的鬼將被一一釋放了！");
        break;
    default:
        shout(HIB, "烏雲壓頂﹐鬼哭四起﹐青邪山上殺氣沖天！");
        start_war(me, opener);
        return;
    }
    call_out("brew", TICK, step + 1, altar, opener, me);
}

private void spawn(string file, string room)
{
    object ob, env;

    if( running != 2 ) return;
    if( catch(env = load_object(CHIN + room)) || !objectp(env) ) return;
    ob = new(CN + file);
    if( !ob->move(env) ) { destruct(ob); return; }
    ghosts += ({ ob });
    if( function_exists("war_arrive", ob) ) ob->war_arrive();
}

void start_war(object me, string opener)
{
    running = 2;
    white_down = 0;
    ghosts = ({});
    souls = ({});
    king = 0;
    catch(log_no = WAR_LOG_D->war_start("chin", "", me));
    catch(GARDEN_PATH->open_gate(0));
    catch(tell_room(load_object(GARDEN_PATH), "石門那頭傳來一陣轟隆巨響﹐整面石門被震得大開！\n"));
    foreach( mixed *g in GENERALS ) job((: spawn, g[0], g[1] :));
    foreach( string room, int n in SOLDIERS )
        for( int i = 0; i < n; i++ ) job((: spawn, "hell_soldier", room :));
    remove_call_out("war_timeout");
    call_out("war_timeout", WAR_LIMIT);
}

// ------------------------------------------------------------------
// 戰況
// ------------------------------------------------------------------

private int generals_alive()
{
    int n;

    foreach( object ob in ghosts - ({ 0 }) )
        if( ob->query("chin_war_general") && ob != king ) n++;
    return n;
}

// 鬼物倒下（chin_war_ghost.h 的 die()，物件還在）。
void ghost_down(object ob)
{
    if( running != 2 || !objectp(ob) ) return;
    ghosts -= ({ ob, 0 });
    if( ob == king ) {
        call_out("end_war", 0, 1);
        return;
    }
    if( ob->query("chin_war_white") ) {
        object *whites;
        white_down++;
        whites = filter_array(ghosts, (: objectp($1) && $1->query("chin_war_white") && living($1) :));
        foreach( object w in whites ) w->white_rage(sizeof(whites) == 1);
    }
    if( ob->query("chin_war_general") && !generals_alive() && !objectp(king) )
        call_out("summon_king", TICK);
}

void summon_king()
{
    object env;

    if( running != 2 || objectp(king) ) return;
    shout(HIW, "十二鬼將一一倒下﹐青邪宮底下卻傳來鐵鍊崩斷的聲音。");
    if( catch(env = load_object(KING_ROOM)) || !objectp(env) ) return;
    tell_room(env, CYN "宮前的青石磚一塊塊崩裂開來﹐一股黑氣從裂縫裡直沖上來。\n" NOR);
    call_out("raise_king", TICK, env);
}

void raise_king(object env)
{
    if( running != 2 || objectp(king) || !objectp(env) ) return;
    tell_room(env, CYN "一團妖霧從裂縫裡湧出﹐霧中站起一個被八條鎖鏈縛住的巨影。\n" NOR);
    king = new(CN + "kuei_chieh");
    if( !king->move(env) ) { destruct(king); return; }
    ghosts += ({ king });
    king->command("say 三十年 ... 本王等的就是這一天。");
}

void add_soul(object ob)
{
    if( objectp(ob) ) souls += ({ ob });
}

// ------------------------------------------------------------------
// 收兵
// ------------------------------------------------------------------

void war_timeout()
{
    end_war(0);
}

void end_war(int win)
{
    if( running != 2 ) return;
    running = 0;
    remove_call_out("war_timeout");
    jobs = ({});
    if( win ) {
        shout(HIR, "鬼王顝蛪仰天發出撕心裂肺的嘶吼﹕不！不 ... 不不不～～～～！");
        shout(HIY, "各路人馬合力重設封印﹐肆虐青邪宮的十二鬼將與鬼王顝蛪總算被暫時壓制了下來。");
    } else
        shout(HIY, "青邪宮的陰風慢慢退去﹐鬼物一隻隻往後院的封印飄了回去﹐青邪宮裡只剩滿地折斷的兵刃。");
    // 魂魄一起飄回封印、減益解除。
    foreach( object s in souls - ({ 0 }) ) catch(s->return_to_seal(1));
    souls = ({});
    // 還在場上的鬼物收走（屍體與掉下的兵器防具不動）。
    foreach( object g in ghosts - ({ 0 }) ) {
        if( g == king && win ) continue;
        if( environment(g) ) tell_room(environment(g), CYN + g->name() + CYN "化作一縷黑煙﹐往後院的方向飄走了。\n" NOR);
        catch(destruct(g));
    }
    ghosts = ({});
    king = 0;
    catch(GARDEN_PATH->close_gate());
    catch(WAR_LOG_D->war_end(log_no));
    log_no = 0;
}

// 巫師用：強制收兵（update 前可以先叫）。
void stop_war()
{
    if( running == 1 ) {
        remove_call_out("brew");
        running = 0;
        return;
    }
    end_war(0);
}

void remove()
{
    if( running == 2 ) end_war(0);
}
