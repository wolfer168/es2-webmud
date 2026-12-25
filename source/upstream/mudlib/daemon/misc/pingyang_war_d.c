// /daemon/misc/pingyang_war_d.c — 「平陽密函」事件管理：平陽寨與武威軍營的三條戰線。
// NEW（設計見 docs/AREA_PINGYANG.md）。
//
// 流程：
//   軍議堂（/d/pingyang/war_room）look 沙盤 → get 密函：
//     67% 被發現，沒拿到 → 甲線「寨中突圍」（全寨動員、寨門只進不出）。
//     33% 拿到密函（30 分鐘沒交出去就失效，改名「過時的密函」）。
//   密函交給公孫一笑 → 甲線；交給姜長纓 → 乙線「平陽來襲」（平陽寨攻打武威軍營）；
//   交給宗定遠 → 丙線「掃蕩平陽山」（碎石坡擺出軍鼓，交信的人敲三通開戰）。
//
// 共通規則：
//   全服同一時間只有一場；不限開啟條件，可以一再開啟。
//   NPC 之間只打暈不打死：參戰的 NPC 被別的 NPC 打昏就出局離場（見 /d/pingyang/war_npc.h）。
//   被玩家打昏的照常昏倒，玩家可以補刀；被玩家殺死也算出局。
//   哪一邊的人數先歸零就收尾；30 分鐘沒打完就各自收兵。結束後一切恢復原狀：
//   事件生出來的人收走，原本的 NPC 從後台（/d/pingyang/hold）送回原位、精氣神回滿。
//   事件中要「提升」原本就在的 NPC（例如公孫一笑 80 S 改 65 S），做法是把本人暫時收進後台，
//   另生一個提升過的分身頂替（NPC 的強度在 setup() 時算好，不能事後重算）。
//
// 一 tick 兩秒，事件程式每 tick 清點一次兩邊人馬、讓沒在打的人找對手或移動。

#include <ansi.h>

#define TICK            2
#define WAVE_GAP        (30 * TICK)     // 乙線、丙線攻方分三波進場，每波間隔 30 tick（使用者指示，2026-12-25）
#define WAR_LIMIT       (900 * TICK)    // 開戰後 900 tick（30 分鐘）沒打完就收兵（使用者指示，2026-12-22）
#define LETTER_LIMIT    1800    // 密函 30 分鐘沒交出去就失效
#define DRUM_LIMIT      1800    // 丙線軍鼓擺出來 30 分鐘沒人敲就撤
#define FOUND_CHANCE    67      // get 密函被發現的機率（%）
#define STARTER_REWARD  2500    // 開啟者的獎勵：軍人得戰場功勳，其他人得聲望

#define HOLD    "/d/pingyang/hold"
#define PY      "/d/pingyang/"
#define PYN     "/d/pingyang/npc/"
#define WW      "/d/wuwei/"
#define WWN     "/d/wuwei/npc/"

// 平陽寨的房間（寨門以上）：甲線動員的範圍、寨門封鎖的範圍。
#define FORT_ROOMS ({ "gate", "front_camp", "drill_ground", "barracks", "stone_steps", "mid_camp", \
    "granary", "armory", "plank_road", "upper_camp", "hall", "war_room", "watchtower", "cliff_foot", \
    "cliff_top", "cave1", "cave2", "stone_hall", "inner_chamber" })
// 甲線動員人馬生出來的房間：寨門到上寨。
#define MUSTER_ROOMS ({ "gate", "front_camp", "drill_ground", "barracks", "stone_steps", "mid_camp", \
    "granary", "armory", "plank_road", "upper_camp", "hall", "war_room", "watchtower" })
// 崖上的房間：丙線開戰時這裡的人全下到上寨一帶。
#define CLIFF_ROOMS ({ "cliff_top", "cave1", "cave2", "stone_hall", "inner_chamber" })
#define UPPER_ROOMS ({ "upper_camp", "hall", "war_room", "watchtower" })
// 武威軍營可以打的 16 格（營舍、傷兵營、伙房不准戰鬥，不算）。
#define CAMP_ROOMS ({ "gate", "recruit", "yard_e", "yard", "yard_w", "muster", "road_c", "road_e", \
    "road_w", "tent_main", "tent_staff", "armory", "granary", "stable", "prison", "tower" })

// 平陽寨原本就在、事件中會提升的人（檔名 → 是不是有名號）。
#define PY_NAMED ({ "gong_sun_yi_xiao", "kuo_lieh", "jen_ching_fei", "feng_tzu_yen", "tsao_shou_yi" })
#define PY_MINION ({ "robber", "bandit", "fierce_bandit", "evil_bandit" })
// 武威軍營參戰的一般官兵（原強度、算人數）；有名號的三位另外提升。
#define WW_SOLDIER ({ "gate_guard", "soldier", "captain" })
#define WW_NAMED ({ "tsung_dingyuan", "fan_tieshan", "lu_zhaoyuan" })

// 有名號的人倒下時的全頻廣播（被殺死或被打暈出局都算）。
#define DOWN_MSG ([ \
    "gong_sun_yi_xiao": "平陽寨寨主公孫一笑終於倒了下去，平陽寨的人馬頓時一陣大亂。", \
    "kuo_lieh":         "平陽寨二寨主郭烈力戰到最後一刻，倒下時手裡的刀仍緊緊握著不放。", \
    "jen_ching_fei":    "平陽寨三寨主任輕飛腳下一個踉蹌，再也沒能站起來。", \
    "feng_tzu_yen":     "平陽寨軍師封子硯倒在亂軍之中，懷裡的兵書散了一地。", \
    "tsao_shou_yi":     "平陽寨教頭曹守義拄著長槍不肯倒下，撐到最後一口氣才頹然跪倒。", \
    "tsung_dingyuan":   "武威軍營主將宗定遠身中數刀，昏倒在亂軍之中。", \
    "fan_tieshan":      "武威軍營點兵官樊鐵山力竭倒地，手中長槍仍直直指著前方。", \
    "lu_zhaoyuan":      "武威軍營徵兵官呂招遠一個失神，被人打倒在山道上。", \
    "jiang_changying":  "姜長纓仰天長嘆一聲，倒了下去，終究沒能等到平陽寨踏進中軍大帳的那一刻。", \
])

// 往目標走的下一步（房間檔名 → 方向）。乙線往中軍大帳，丙線往聚義廳。
#define TO_TENT ([ "gate": "west", "recruit": "north", "yard_e": "west", "yard": "north", \
    "yard_w": "east", "muster": "eastdown", "road_c": "north", "road_e": "west", "road_w": "east", \
    "tent_staff": "west", "armory": "west", "granary": "south", "stable": "east", \
    "prison": "north", "barracks": "north", "tower": "down", "hospital": "west", "kitchen": "south" ])
#define TO_HALL ([ "s_road": "northup", "mountain_path": "northwest", "scree": "north", \
    "lookout": "eastup", "gate": "north", "front_camp": "west", "barracks": "west", \
    "drill_ground": "northup", "stone_steps": "eastup", "mid_camp": "northup", "granary": "west", \
    "armory": "east", "plank_road": "westup", "upper_camp": "north", "watchtower": "east", \
    "war_room": "west", "cliff_foot": "south" ])

// 狀態
static string phase = "idle";   // idle／letter（密函在外）／signal（乙線廣播中）／drum（丙線等擂鼓）
                                // ／jia／yi／bing（交戰中）／ending（收尾廣播中）
static string line = "";        // 交戰中的是哪一條線
static string starter = "";     // 這一場的開啟者（領獎的人）
static object letter;           // 在外的密函
static object drum;             // 丙線的軍鼓
static int drums;               // 軍鼓敲了幾通
static object *side_py = ({});  // 平陽寨這一邊還在場上的人（昏倒的也算，醒來再戰）
static object *side_ww = ({});  // 武威軍營這一邊還在場上的人
static string *fallen = ({});   // 這一場已經廣播過倒下的有名號人物（檔名）
static object *clones = ({});   // 事件生出來的人（收尾時收走）
static mixed *held = ({});      // 收進後台的原本 NPC：({ 物件, 原本的房間 })
static mixed *groups = ({});    // 武威編隊：乙線每格四人一組、丙線三人一組
static object neutral;          // 丙線隨軍上山、兩邊都不打的姜長纓
static mapping pending;         // 正要生出來的分身要套用的等級與強度
static int wave;                // 乙線、丙線攻方已經進場到第幾波（1～3）
static function *jobs = ({});   // 排隊中的生人工作：一次生太多人會超過單次執行量上限，分批做

void tick();
int check_end();
void start_jia(object who);
void start_drum(object who);
void start_bing();
void start_yi();
void yi_wave();
void bing_wave();
void finish(string result);

void create()
{
    seteuid(getuid());
}

// ------------------------------------------------------------------
// 查詢
// ------------------------------------------------------------------

string query_phase() { return phase; }
string query_line() { return line; }
int gate_locked() { return phase == "jia"; }
int letter_available() { return phase == "idle"; }
object *query_side(string s) { return s == "py" ? side_py - ({ 0 }) : side_ww - ({ 0 }); }
int query_standing(string s) { return sizeof(filter_array(query_side(s), (: living :))); }

private object *in_game_users()
{
    return filter_array(users(), (: environment($1) :));
}

// 全頻廣播：前後各空一行，色碼在換行前收掉（網頁版才不會把只有色碼的行併掉）。
private void shout(string color, string msg)
{
    message("system", "\n" + color + msg + NOR + "\n", in_game_users());
}

private string short_file(object ob)
{
    string *parts = explode(base_name(ob), "/");

    return parts[sizeof(parts) - 1];
}

// ------------------------------------------------------------------
// NPC 掛鉤（/d/pingyang/war_npc.h）
// ------------------------------------------------------------------

// 分身在 setup() 之前呼叫：套用事件指定的等級與強度。
void boost_me(object ob)
{
    if( !mapp(pending) || !objectp(ob) ) return;
    if( pending["level"] ) ob->set_level(pending["level"]);
    if( pending["power"] ) ob->set_power(pending["power"]);
}

int is_participant(object ob)
{
    return objectp(ob) && (member_array(ob, side_py) != -1 || member_array(ob, side_ww) != -1);
}

private void heal_full(object ob)
{
    foreach(string s in ob->query_stat_name()) {
        ob->set_stat_current(s, ob->query_stat_maximum(s));
        ob->set_stat_effective(s, ob->query_stat_maximum(s));
    }
    ob->clear_statistic_flags();
}

// 把原本的 NPC 收進後台，記下要送回的房間。
private void stash(object ob, string room)
{
    if( !objectp(ob) ) return;
    ob->remove_all_enemy();
    ob->remove_all_killer();
    ob->move(HOLD);
    held += ({ ({ ob, room }) });
}

void destruct_later(object ob)
{
    if( objectp(ob) ) destruct(ob);
}

// 有名號的人倒下（昏倒或被殺）：這一場第一次倒下才全頻廣播。
private void announce_down(object ob)
{
    string f = short_file(ob);

    if( undefinedp(DOWN_MSG[f]) || member_array(f, fallen) != -1 ) return;
    fallen += ({ f });
    shout(HIW, DOWN_MSG[f]);
}

// 參戰的 NPC 比試落敗（NPC 之間用 fight，勝負一分就收招）：回傳 1，由掛鉤改成真的昏倒。
int on_lose(object ob)
{
    return is_participant(ob);
}

// 參戰的 NPC 昏倒：NPC 之間只打暈不打死，倒在原地，時間到自己醒來再戰（被玩家打昏也一樣，玩家可以補刀）。
void on_faint(object ob)
{
    if( !is_participant(ob) ) return;
    announce_down(ob);
    call_out("check_end", 0);
}

// 參戰的 NPC 被殺死：從場上除名。
void on_death(object ob)
{
    if( !is_participant(ob) ) return;
    side_py -= ({ ob, 0 });
    side_ww -= ({ ob, 0 });
    groups = map(groups, (: $1 - ({ $2, 0 }) :), ob);
    clones -= ({ ob });
    announce_down(ob);
    call_out("check_end", 0);
}

// ------------------------------------------------------------------
// 生人、提升
// ------------------------------------------------------------------

// 生一個事件用的人放到 room；level 為 0 表示照檔案原本的強度。
private object spawn(string file, int level, string power, string side, string room)
{
    object ob;

    pending = level ? ([ "level": level, "power": power ]) : 0;
    if( catch(ob = new(file)) ) ob = 0;
    pending = 0;
    if( !objectp(ob) ) return 0;
    if( !ob->move(room) ) {
        destruct(ob);
        return 0;
    }
    clones += ({ ob });
    if( side == "py" ) side_py += ({ ob });
    else if( side == "ww" ) side_ww += ({ ob });
    return ob;
}

// 在 room 裡找檔名是 file 的 NPC（不是玩家）。
private object find_npc(string room, string file)
{
    object r;

    if( catch(r = load_object(room)) || !objectp(r) ) return 0;
    foreach(object ob in all_inventory(r))
        if( !userp(ob) && base_name(ob) == file && member_array(ob, clones) == -1 ) return ob;
    return 0;
}

// 把原本在 room 的那位收進後台，換一個提升過的分身到 dest（沒給就留在原房間）。
private object replace(string room, string file, int level, string power, string side, string dest)
{
    object orig = find_npc(room, file);

    if( objectp(orig) ) stash(orig, room);
    return spawn(file, level, power, side, dest ? dest : room);
}

// 丙線：平陽寨的人身上帶黃金（小兵 3～5 兩、有名號的 5～10 兩、公孫一笑 30 兩）。
private void give_gold(object ob, int amount)
{
    object gold;

    if( !objectp(ob) || amount < 1 ) return;
    gold = new("/obj/money/gold");
    gold->set_amount(amount);
    if( !gold->move(ob) ) destruct(gold);
}

// 武威槍法平時就有（d/wuwei/wuwei_pike.h）；帶隊的校尉另外學虎賁陣訣，等級同槍法。
private void drill_wuwei(object ob, int leader)
{
    if( !objectp(ob) || !leader ) return;
    ob->set_skill("tiger_array", ob->query_skill("wuwei_pike", 1));
    ob->map_skill("strategy", "tiger_array");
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

    while( sizeof(jobs) && n < 8 ) {
        function f = jobs[0];
        jobs = jobs[1..];
        catch(evaluate(f));
        n++;
    }
    if( sizeof(jobs) ) call_out("work", 0);
}

// 乙線武威：每格一名校尉帶三名巡營士兵編成一隊（50 A，武威槍法），校尉交戰時布陣。
// 工作照順序做，校尉先生出來，同一格的士兵再編進他的隊伍。
private void yi_member(string room, int leader)
{
    object ob, lead;

    ob = spawn(WWN + (leader ? "captain" : "soldier"), 50, "A", "ww", room);
    if( !objectp(ob) ) return;
    drill_wuwei(ob, leader);
    if( leader ) { groups += ({ ({ ob }) }); return; }
    foreach(mixed *grp in groups) {
        if( !sizeof(grp) || !objectp(lead = grp[0]) || environment(lead) != environment(ob) ) continue;
        lead->add_team_member(ob);
        ob->set_leader(lead);
        groups -= ({ grp });
        groups += ({ grp + ({ ob }) });
        return;
    }
}

private void replace_one(object ob, string room, string to, int named, int gold)
{
    object c;

    if( !objectp(ob) || environment(ob) != find_object(room) ) return;
    c = replace(room, base_name(ob), named ? 65 : 50, named ? "S" : "A", "py", to);
    if( gold ) give_gold(c, named == 2 ? 30 : named ? 5 + random(6) : 3 + random(3));
}

private void spawn_gold(string file, int level, string power, string room, int gold)
{
    give_gold(spawn(file, level, power, "py", room), gold);
}

// 平陽寨原本就在的人全部提升（rooms 裡的有名號 65 S、小兵 50 A）；dest 有給就搬過去。
private void boost_fortress(string *rooms, mixed dest, int gold)
{
    object r, ob;
    string f, to;

    foreach(string room in rooms) {
        if( catch(r = load_object(PY + room)) || !objectp(r) ) continue;
        foreach(ob in all_inventory(r)) {
            if( userp(ob) || !living(ob) || member_array(ob, clones) != -1 ) continue;
            f = short_file(ob);
            if( strsrch(base_name(ob), PYN) != 0 ) continue;
            to = stringp(dest) ? dest : (pointerp(dest) ? dest[random(sizeof(dest))] : PY + room);
            if( member_array(f, PY_NAMED) != -1 )
                job((: replace_one, ob, PY + room,
                    f == "gong_sun_yi_xiao" && pointerp(dest) ? PY "hall" : to,
                    f == "gong_sun_yi_xiao" ? 2 : 1, gold :));
            else if( member_array(f, PY_MINION) != -1 )
                job((: replace_one, ob, PY + room, to, 0, gold :));
        }
    }
}

// NPC 開口說話（和 say 指令同樣的格式）。
private void npc_say(object npc, string msg)
{
    if( objectp(npc) && environment(npc) )
        message("sound", npc->name() + "說道﹕" HIG + msg + "\n" NOR, environment(npc));
}

// ------------------------------------------------------------------
// 密函
// ------------------------------------------------------------------

// 軍議堂 get 密函。傳回 1 表示這封信已經被動過（到手或被發現），軍議堂要等重置才再放一封。
int take_letter(object me, object room)
{
    object feng;

    if( phase != "idle" ) return 0;
    if( random(100) < FOUND_CHANCE ) {
        if( objectp(feng = present("feng tzu-yen", room)) && living(feng) )
            npc_say(feng, "放下，那不是你該碰的東西。");
        else
            tell_room(room, "平陽山悍匪喝道﹕" HIG "做什麼！你是誰！\n" NOR);
        message_vision("$N的手才碰到信角，門外已經響起一片刀出鞘的聲音。\n", me);
        call_out("start_jia", 1, me);
        phase = "starting";
        return 1;
    }
    letter = new(PY "obj/secret_letter");
    if( !letter->move(me) ) {
        destruct(letter);
        write("你身上的東西太重，拿不動這封信。\n");
        return 0;
    }
    phase = "letter";
    write("你趁四下無人，悄悄把密函從沙盤底下抽出來，揣進了懷裡。\n");
    remove_call_out("letter_expire");
    call_out("letter_expire", LETTER_LIMIT);
    return 1;
}

void letter_expire()
{
    if( objectp(letter) ) letter->expire();
    letter = 0;
    if( phase == "letter" ) phase = "idle";
}

// 密函（或過時的密函）交給 NPC：公孫一笑、姜長纓、宗定遠的 accept_object() 呼叫。
int letter_given(object npc, object who, object ob)
{
    string f = short_file(npc);

    if( !objectp(ob) || !ob->is_pingyang_letter() || !userp(who) ) return 0;
    if( ob->query_expired() || ob != letter || phase != "letter" ) {
        switch( f ) {
        case "gong_sun_yi_xiao":
            message_vision("$N瞥了一眼，隨手把信湊到燭火上燒了。\n", npc);
            npc_say(npc, "過了時的東西，還拿來做什麼。");
            call_out("destruct_later", 0, ob);
            return 1;
        case "jiang_changying":
            message_vision("$N看著信，眼神一沉，把它揉成一團塞進懷裡，一句話也沒說。\n", npc);
            call_out("destruct_later", 0, ob);
            return 1;
        case "tsung_dingyuan":
            message_vision("$N看完信，臉上淡淡的，看不出喜怒。\n", npc);
            npc_say(npc, "信上說的日子早就過了，你拿這個來做什麼？");
            return 0;
        }
        return 0;
    }
    remove_call_out("letter_expire");
    letter = 0;
    call_out("destruct_later", 0, ob);
    switch( f ) {
    case "gong_sun_yi_xiao":
        message_vision("$N看完密函，慢慢把信折好。\n", npc);
        npc_say(npc, "既然你發現了這個秘密，就不能讓你活著離開。");
        phase = "starting";
        call_out("start_jia", 1, who);
        return 1;
    case "jiang_changying":
        message_vision("姜長纓瞧見$N手上的密函，立即奪門而出。\n", who);
        phase = "signal";
        starter = who->query("id");
        line = "";
        stash(npc, base_name(environment(npc)));
        call_out("yi_signal", TICK, 0);
        return 1;
    case "tsung_dingyuan":
        message_vision("$N讀完密函，沉默良久，才把信湊到燭火上燒了。\n", npc);
        npc_say(npc, "與其等他們打上門來，不如本帥先聲奪人。");
        if( who->query_class() == "soldier" )
            npc_say(npc, "你先到平陽山下的碎石坡候著，等大軍一到，咱們一起建功。");
        else
            npc_say(npc, "這事你幫本帥一把，平陽寨的財寶，事後任你挑選。你先到平陽山下的碎石坡候著。");
        start_drum(who);
        return 1;
    }
    return 0;
}

// ------------------------------------------------------------------
// 甲線：寨中突圍
// ------------------------------------------------------------------

private void begin_war(string which, object who)
{
    phase = which;
    line = which;
    if( objectp(who) ) starter = who->query("id");
    remove_call_out("tick");
    remove_call_out("war_timeout");
    call_out("tick", TICK);
    call_out("war_timeout", WAR_LIMIT);
}

void start_jia(object who)
{
    int i;

    begin_war("jia", who);
    shout(HIR, "平陽山上號角連聲，一寨接一寨地響了開去。");
    shout(HIC, "公孫一笑朗聲道：封了寨門！敢闖寨就把小命擱在這吧！");
    boost_fortress(FORT_ROOMS, 0, 0);
    job((: spawn, PYN "kuo_lieh", 65, "S", "py", PY "upper_camp" :));
    for( i = 0; i < 3; i++ )  job((: spawn, PYN "vanguard", 50, "A", "py", PY + MUSTER_ROOMS[random(sizeof(MUSTER_ROOMS))] :));
    for( i = 0; i < 8; i++ )  job((: spawn, PYN "axeman", 50, "A", "py", PY + MUSTER_ROOMS[random(sizeof(MUSTER_ROOMS))] :));
    for( i = 0; i < 14; i++ ) job((: spawn, PYN "lackey", 50, "A", "py", PY + MUSTER_ROOMS[random(sizeof(MUSTER_ROOMS))] :));
}

// ------------------------------------------------------------------
// 乙線：平陽來襲
// ------------------------------------------------------------------

void yi_signal(int step)
{
    string *msg = ({
        "武威軍營外一支響箭破空而起，尖嘯聲拖得老長，久久不散。",
        "遠處隱隱傳來悶雷似的聲響，細聽之下，竟是千百隻馬蹄踏地的聲音。",
        "馬蹄聲越來越近，夾著一陣陣喊殺，官道上的塵土都震了起來。",
        "殺聲震天，馬蹄如雷，已經到了營門外！",
        "平陽寨突襲武威軍營！",
    });

    if( phase != "signal" ) return;
    shout(HIR, msg[step]);
    if( step + 1 < sizeof(msg) ) call_out("yi_signal", TICK, step + 1);
    else call_out("start_yi", TICK);
}

void start_yi()
{
    object ob;
    string room;
    int i;

    if( phase != "signal" ) return;
    begin_war("yi", 0);
    groups = ({});
    shout(HIR, "武威軍營戰鼓齊鳴，全營官兵披甲執槍，立即武裝備戰！");

    // 武威：有名號的三位 65 S；16 格每格一名校尉、三名巡營士兵（50 A，武威槍法）；原本的官兵照常算人數。
    job((: replace, WW "tent_main", WWN "tsung_dingyuan", 65, "S", "ww", 0 :));
    job((: replace, WW "muster", WWN "fan_tieshan", 65, "S", "ww", 0 :));
    job((: replace, WW "recruit", WWN "lu_zhaoyuan", 65, "S", "ww", 0 :));
    foreach(room in CAMP_ROOMS) {
        object r;
        job((: yi_member, WW + room, 1 :));
        for( i = 0; i < 3; i++ ) job((: yi_member, WW + room, 0 :));
        if( catch(r = load_object(WW + room)) || !objectp(r) ) continue;
        foreach(ob in all_inventory(r))
            if( !userp(ob) && living(ob) && member_array(ob, clones) == -1
            &&  member_array(short_file(ob), WW_SOLDIER) != -1 && strsrch(base_name(ob), WWN) == 0 )
                side_ww += ({ ob });
    }

    // 平陽寨：有名號的四位與逃回去的姜長纓 65 S，帶 30 名雜兵（50 A），分三波從官道岔口殺進轅門。
    wave = 0;
    yi_wave();
}

// 乙線平陽寨分三波進場，每波間隔 30 tick（使用者指示，2026-12-25）。
void yi_wave()
{
    int i;

    if( phase != "yi" ) return;
    switch( ++wave ) {
    case 1:     // 郭烈帶先鋒 4、刀斧手 6
        job((: spawn, PYN "kuo_lieh", 65, "S", "py", WW "gate" :));
        for( i = 0; i < 4; i++ ) job((: spawn, PYN "vanguard", 50, "A", "py", WW "road8" :));
        for( i = 0; i < 6; i++ ) job((: spawn, PYN "axeman", 50, "A", "py", WW "road8" :));
        break;
    case 2:     // 任輕飛、曹守義帶刀斧手 4、嘍囉 8
        shout(HIR, "營門外塵頭又起，平陽寨的第二路人馬殺到了！");
        job((: replace, PY "upper_camp", PYN "jen_ching_fei", 65, "S", "py", WW "gate" :));
        job((: replace, PY "drill_ground", PYN "tsao_shou_yi", 65, "S", "py", WW "gate" :));
        for( i = 0; i < 4; i++ ) job((: spawn, PYN "axeman", 50, "A", "py", WW "road8" :));
        for( i = 0; i < 8; i++ ) job((: spawn, PYN "lackey", 50, "A", "py", WW "road8" :));
        break;
    case 3:     // 公孫一笑、姜長纓帶嘍囉 8
        shout(HIR, "平陽寨帥旗壓陣，公孫一笑親率最後一路人馬殺進武威軍營！");
        job((: replace, PY "inner_chamber", PYN "gong_sun_yi_xiao", 65, "S", "py", WW "gate" :));
        job((: spawn, WWN "jiang_changying", 65, "S", "py", WW "gate" :));
        for( i = 0; i < 8; i++ ) job((: spawn, PYN "lackey", 50, "A", "py", WW "road8" :));
        job((: shout, HIC, "公孫一笑在轅門前厲聲喝道：定遠奸賊！納命來！" :));
        return;
    }
    call_out("yi_wave", WAVE_GAP);
}

// ------------------------------------------------------------------
// 丙線：掃蕩平陽山
// ------------------------------------------------------------------

void start_drum(object who)
{
    phase = "drum";
    line = "";
    starter = who->query("id");
    drums = 0;
    drum = new(PY "obj/war_drum");
    drum->move(PY "scree");
    remove_call_out("drum_timeout");
    call_out("drum_timeout", DRUM_LIMIT);
}

void drum_timeout()
{
    if( phase != "drum" ) return;
    if( objectp(drum) ) destruct(drum);
    phase = "idle";
    starter = "";
}

int knock_drum(object me, object ob)
{
    if( phase != "drum" || ob != drum ) {
        write("鼓槌擱在鼓架上，這會兒用不著擂鼓。\n");
        return 1;
    }
    if( me->query("id") != starter ) {
        write("你拿起鼓槌敲了一下，鼓聲悶悶的，山下沒有半點回應。\n");
        return 1;
    }
    drums++;
    message_vision("$N掄起鼓槌，奮力擂響了軍鼓。\n", me);
    switch( drums ) {
    case 1:
        shout(HIR, "第一通鼓聲響徹山谷，山腳下的林子裡轟然爆出一片喝聲，震得飛鳥四散。");
        break;
    case 2:
        shout(HIR, "第二通鼓聲過後，林中忽然靜了下來，只聽得兵刃輕碰、戰馬低嘶，大軍蓄勢待發。");
        break;
    default:
        remove_call_out("drum_timeout");
        start_bing();
        break;
    }
    return 1;
}

// 丙線武威的一組：一名校尉帶兩名巡營士兵（不提升），編成一隊擺陣。
private void make_group()
{
    object lead, m;
    object *grp;

    lead = spawn(WWN "captain", 0, 0, "ww", PY "scree");
    if( !objectp(lead) ) return;
    drill_wuwei(lead, 1);
    grp = ({ lead });
    for( int j = 0; j < 2; j++ ) {
        m = spawn(WWN "soldier", 0, 0, "ww", PY "scree");
        if( !objectp(m) ) continue;
        drill_wuwei(m, 0);
        lead->add_team_member(m);
        m->set_leader(lead);
        grp += ({ m });
    }
    groups += ({ grp });
}

void start_bing()
{
    int i;

    begin_war("bing", 0);
    if( objectp(drum) ) destruct(drum);
    shout(HIR, "武威軍營的大軍漫山殺上，要一舉掃平平陽寨！");
    shout(HIC, "公孫一笑朗聲道：狗賊，你哪來的狗膽上門找死！");

    // 平陽寨：全員提升、帶黃金；崖上的人全下到上寨一帶，公孫一笑坐鎮聚義廳；郭烈現身。
    boost_fortress(FORT_ROOMS - CLIFF_ROOMS, 0, 1);
    boost_fortress(CLIFF_ROOMS, map(UPPER_ROOMS, (: PY + $1 :)), 1);
    job((: spawn_gold, PYN "kuo_lieh", 65, "S", PY "hall", 5 + random(6) :));

    // 武威：宗定遠、樊鐵山、呂招遠 65 S；八組（一名校尉帶兩名巡營士兵，不提升）三人一組擺陣上山，
    // 分三波進場，每波間隔 30 tick（使用者指示，2026-12-25）。
    groups = ({});
    wave = 0;
    bing_wave();
}

void bing_wave()
{
    int i;

    if( phase != "bing" ) return;
    switch( ++wave ) {
    case 1:     // 呂招遠帶 3 組
        job((: replace, WW "recruit", WWN "lu_zhaoyuan", 65, "S", "ww", PY "scree" :));
        for( i = 0; i < 3; i++ ) job((: make_group :));
        break;
    case 2:     // 樊鐵山帶 3 組
        shout(HIR, "山腳下戰鼓又響，武威軍營的第二路官兵往平陽寨殺上來了！");
        job((: replace, WW "muster", WWN "fan_tieshan", 65, "S", "ww", PY "scree" :));
        for( i = 0; i < 3; i++ ) job((: make_group :));
        break;
    case 3:     // 宗定遠帶 2 組；姜長纓跟著主將隨軍上山，兩邊都不打、也不算人數
        shout(HIR, "武威帥旗上山，宗定遠親率最後一路官兵直撲平陽寨！");
        job((: replace, WW "tent_main", WWN "tsung_dingyuan", 65, "S", "ww", PY "scree" :));
        for( i = 0; i < 2; i++ ) job((: make_group :));
        neutral = find_npc(WW "yard_w", WWN "jiang_changying");
        if( objectp(neutral) ) {
            held += ({ ({ neutral, WW "yard_w" }) });
            neutral->move(PY "scree");
        }
        return;
    }
    call_out("bing_wave", WAVE_GAP);
}

// ------------------------------------------------------------------
// 交戰中的每一 tick
// ------------------------------------------------------------------

private int valid_user(object ob)
{
    return objectp(ob) && userp(ob) && !wizardp(ob) && living(ob) && ob->query("life_form") != "ghost";
}

private int fortress_room(object r)
{
    string p;

    if( !objectp(r) ) return 0;
    p = base_name(r);
    return strsrch(p, PY) == 0 && member_array(p[sizeof(PY)..], FORT_ROOMS) != -1;
}

private int camp_room(object r)
{
    string p;

    if( !objectp(r) ) return 0;
    p = base_name(r);
    return strsrch(p, WW) == 0 && member_array(p[sizeof(WW)..], CAMP_ROOMS) != -1;
}

// 這條線上，這個房間是不是交戰範圍。
private int war_room(object r)
{
    if( line == "yi" ) return camp_room(r);
    return fortress_room(r) || (line == "bing" && objectp(r)
        && member_array(base_name(r), ({ PY "scree", PY "lookout", PY "mountain_path", PY "s_road" })) != -1);
}

// 找房間裡的敵人：對面陣營的參戰者；平陽寨這一邊也找玩家。
private object *foes_in(object ob, object r)
{
    object *enemy = (member_array(ob, side_py) != -1) ? side_ww : side_py;
    object *found = ({});

    if( !objectp(r) ) return found;
    foreach(object o in all_inventory(r)) {
        if( o == ob || !living(o) ) continue;
        if( member_array(o, enemy) != -1 ) found += ({ o });
        else if( member_array(ob, side_py) != -1 && valid_user(o) ) found += ({ o });
    }
    return found;
}

private void engage(object ob, object foe)
{
    if( userp(foe) ) {
        ob->kill_ob(foe);
        foe->fight_ob(ob);
    } else {
        ob->fight_ob(foe);
        foe->fight_ob(ob);
    }
}

private string step_dir(object ob)
{
    object r = environment(ob);
    mapping exits, path;
    string *dirs = ({}), here, d;
    object next;

    if( !r || !mapp(exits = r->query("exits")) ) return 0;
    // 隔壁有敵人就先過去。
    foreach(d, mixed dest in exits) {
        if( !stringp(dest) || catch(next = load_object(dest)) || !objectp(next) ) continue;
        if( !war_room(next) || next->query("no_fight") ) continue;
        dirs += ({ d });
        if( sizeof(foes_in(ob, next)) ) return d;
    }
    // 攻方往目標走（乙線平陽寨往中軍大帳、丙線武威往聚義廳），偶爾散開。
    path = 0;
    if( line == "yi" && member_array(ob, side_py) != -1 ) path = TO_TENT;
    if( line == "bing" && member_array(ob, side_ww) != -1 ) path = TO_HALL;
    here = base_name(r);
    here = here[strsrch(here, "/", -1) + 1..];
    if( mapp(path) && !undefinedp(path[here]) && random(100) < 60 ) return path[here];
    if( base_name(r) == WW "road8" ) return "west";     // 乙線：先從官道岔口殺進轅門
    if( mapp(path) || line == "jia" ) return sizeof(dirs) ? dirs[random(sizeof(dirs))] : 0;
    return 0;   // 守方原地堅守
}

private void act(object ob)
{
    object r = environment(ob), *foes;
    string d;

    if( !r || !living(ob) || ob->is_busy() ) return;
    if( ob->is_fighting() ) {
        // 和玩家交手的人留下來打；只和 NPC 交手的照樣移動（使用者指示，2026-12-25）：
        // 收招離開這一場，往下一格推進，免得整批人卡在同一格互打。
        if( sizeof(filter_array(ob->query_enemy(), (: objectp($1) && userp($1) :))) ) return;
        if( random(100) >= 50 || !stringp(d = step_dir(ob)) ) return;
        ob->remove_all_enemy();
        "/cmds/std/go"->main(ob, d);
        return;
    }
    foes = foes_in(ob, r);
    if( sizeof(foes) ) {
        engage(ob, foes[random(sizeof(foes))]);
        return;
    }
    // 丙線的隊員跟著校尉走，不各自亂跑。
    if( objectp(ob->query_leader()) && environment(ob->query_leader()) == r ) return;
    if( random(100) >= 50 ) return;
    if( stringp(d = step_dir(ob)) ) "/cmds/std/go"->main(ob, d);
}

// 擺陣：乙線、丙線校尉交戰時偶爾布陣（由 tick 另外呼叫，避免在 act() 裡用指令）。
private void tactics()
{
    foreach(mixed *grp in groups) {
        object lead;
        if( !sizeof(grp) || !objectp(lead = grp[0]) || !living(lead) || !lead->is_fighting() ) continue;
        if( random(3) ) continue;
        lead->force_tactic(({ "arrow", "snake", "circle" })[random(3)]);
    }
}

void tick()
{
    if( phase != "jia" && phase != "yi" && phase != "bing" ) return;
    side_py -= ({ 0 });
    side_ww -= ({ 0 });
    foreach(object ob in side_py + side_ww) if( objectp(ob) ) act(ob);
    if( phase == "yi" || phase == "bing" ) tactics();
    if( objectp(neutral) && phase == "bing" ) {
        object lead = 0;
        foreach(object o in side_ww) if( objectp(o) && base_name(o) == WWN "tsung_dingyuan" ) lead = o;
        if( !lead && sizeof(side_ww) ) lead = side_ww[0];
        if( objectp(lead) && environment(lead) != environment(neutral) && !neutral->is_fighting() ) {
            message("vision", neutral->name() + "提著槍，默默地跟了上去。\n", environment(neutral), neutral);
            neutral->move(environment(lead));
        }
    }
    if( check_end() ) return;
    call_out("tick", TICK);
}

int check_end()
{
    if( phase != "jia" && phase != "yi" && phase != "bing" ) return 1;
    if( sizeof(jobs) ) return 0;     // 人還沒生完
    side_py -= ({ 0 });
    side_ww -= ({ 0 });
    // 歸零：這一邊的人全都倒在地上（被玩家殺掉的已經除名）。NPC 之間只打暈、醒來再戰，
    // 光靠 NPC 互打幾乎分不出勝負，要玩家介入才會推動；否則 900 tick 後收兵（使用者指示，2026-12-22）。
    // 攻方還有後續的波次沒進場，場上的攻方全倒也不算歸零（使用者同意，2026-12-25）。
    if( !(line == "yi" && wave < 3) && !sizeof(filter_array(side_py, (: living :))) ) {
        finish(line + "_py_down");
        return 1;
    }
    if( line != "jia" && !(line == "bing" && wave < 3) && !sizeof(filter_array(side_ww, (: living :))) ) {
        finish(line + "_ww_down");
        return 1;
    }
    return 0;
}

void war_timeout()
{
    if( phase != "jia" && phase != "yi" && phase != "bing" ) return;
    finish(line + "_timeout");
}

// ------------------------------------------------------------------
// 收尾
// ------------------------------------------------------------------

private void reward(string id, int fame_too)
{
    object who = find_player(id);

    if( !objectp(who) ) return;
    if( who->query_class() == "soldier" ) {
        who->gain_score("military service", STARTER_REWARD);
        tell_object(who, HIY "平陽寨這一役總算落幕，你在其中立下的戰功也記上了一筆。\n" NOR);
    } else if( fame_too ) {
        who->gain_score("reputation", STARTER_REWARD);
        tell_object(who, HIY "平陽寨這一役總算落幕，你的名頭也跟著在江湖上傳開了。\n" NOR);
    }
}

// 一切恢復原狀：事件生出來的人收走、原本的人送回原位。
void restore_all()
{
    foreach(object ob in clones) {
        if( !objectp(ob) ) continue;
        if( environment(ob) && living(ob) )
            message("vision", ob->name() + "匆匆退了下去。\n", environment(ob), ob);
        destruct(ob);
    }
    clones = ({});
    // 留在場上的原本 NPC（例如乙線營裡原本的守兵）：停手、補滿，昏倒的扶起來。
    foreach(object ob in side_py + side_ww) {
        if( !objectp(ob) || member_array(ob, clones) != -1 ) continue;
        ob->remove_all_enemy();
        ob->remove_all_killer();
        heal_full(ob);
        if( !living(ob) ) ob->revive(1);
    }
    foreach(mixed *h in held) {
        object ob = h[0];
        if( !objectp(ob) ) continue;
        ob->remove_all_enemy();
        ob->remove_all_killer();
        heal_full(ob);
        if( !living(ob) ) ob->revive(1);
        if( !stringp(h[1]) || h[1] == "" || !ob->move(h[1]) ) destruct(ob);
    }
    held = ({});
    side_py = ({});
    side_ww = ({});
    groups = ({});
    fallen = ({});
    neutral = 0;
    if( objectp(drum) ) destruct(drum);
}

void finish(string result)
{
    string who = starter;

    if( phase == "ending" || phase == "idle" ) return;
    phase = "ending";
    remove_call_out("tick");
    remove_call_out("war_timeout");
    remove_call_out("check_end");
    remove_call_out("work");
    remove_call_out("yi_wave");
    remove_call_out("bing_wave");
    wave = 0;
    jobs = ({});
    restore_all();
    switch( result ) {
    case "jia_py_down":
        shout(HIY, "廝殺聲漸漸停歇，平陽寨上經此一役元氣大傷。");
        reward(who, 1);
        break;
    case "jia_timeout":
        shout(HIY, "平陽山上的號角聲歇了，寨門重新敞開，山道上的刀光撤得乾乾淨淨，彷彿什麼事也不曾發生。");
        break;
    case "yi_py_down":
        shout(HIY, "武威軍營前的喊殺聲漸漸歇了，營門外橫七豎八倒著平陽寨的人馬。");
        call_out("ending_line", TICK, "宗定遠站在中軍大帳前，望著平陽山的方向，久久沒有說話......", 0, 0);
        call_out("ending_line", TICK * 2, "平陽寨這一役元氣大傷，所有計畫只能按下不發。", who, 1);
        return;
    case "yi_ww_down":
        shout(HIY, "武威軍營的帥旗轟然倒下，平陽寨的人馬一路殺進了中軍大帳。");
        call_out("ending_line", TICK, "公孫一笑立在帳前，看著昏倒在地的宗定遠，只說了一句：這條命先寄著。", 0, 1);
        return;
    case "yi_timeout":
        shout(HIY, "平陽寨久攻武威軍營不下，鳴金收兵，退回了平陽山。");
        break;
    case "bing_py_down":
        shout(HIY, "平陽寨聚義廳前的大旗被一槍挑落，武威軍營的人馬佔下了整座山寨。");
        call_out("ending_line", TICK, "廝殺聲漸漸停歇，平陽寨上經此一役元氣大傷。", 0, 1);
        call_out("bing_reward", TICK, who);
        return;
    case "bing_ww_down":
        shout(HIY, "武威軍營的人馬一路敗退下山，平陽寨的寨門前，只留下滿地折斷的槍桿。");
        break;
    case "bing_timeout":
        shout(HIY, "武威軍營鳴金收兵，大軍緩緩退下了平陽山。");
        break;
    }
    phase = "idle";
    line = "";
    starter = "";
}

// 收尾的第二、三段廣播；last 為 1 是最後一段：回到閒置，who 有給就發獎勵。
void ending_line(string msg, string who, int last)
{
    shout(HIY, msg);
    if( !last ) return;
    if( stringp(who) && who != "" ) reward(who, 1);
    phase = "idle";
    line = "";
    starter = "";
}

// 丙線掃平：交密函的人是軍人才另得戰場功勳（「財寶」就是山賊身上的黃金）。
void bing_reward(string who)
{
    object ob = find_player(who);

    if( objectp(ob) && ob->query_class() == "soldier" ) {
        ob->gain_score("military service", STARTER_REWARD);
        tell_object(ob, HIY "平陽寨這一役總算落幕，你在其中立下的戰功也記上了一筆。\n" NOR);
    }
}
