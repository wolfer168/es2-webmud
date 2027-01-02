// /d/luocheng/npc/yonghe.c — 羅城 怪物：雍和（Brutal beast，舊站）。
// 雍和任務（使用者確認，2026-12-30）：
//   - 甲子峰頂洞（/d/luocheng/peak_cave.c）吃火靈丹打碎冰牆才出來；出場一聲嘯，
//     下一個 tick 沒人動手就「一道黑影閃過」直接逃到羅城廣場。
//   - 會主動攻擊；在羅城城裡隨處走動，不進安全區；要走出羅城就再「一道黑影閃過」回廣場。
//   - 特殊攻擊：冰咒（冰錐打全場，冰寒傷害防禦力擋得掉一部分）、噴毒（毒性強）、攝魂（傷神、自己回氣）。
//   - 第一次被打到瀕死：「一道黑影閃過」隨機出現在羅城任一房間，精氣神與形體全部補滿（只有一次）。
//   - 死後掉雍和首，另外一半機率掉雍和爪、一半掉雍和尾（舊站）。
// 敘述是舊站原文（改「他」→「牠」、「將牙舞爪」→「張牙舞爪」）。區域文件見 docs/AREA_LUOCHENG.md。

#include <npc.h>
#include <ansi.h>
#include <command.h>

#define OBJ         "/d/luocheng/npc/obj/"
#define SQUARE      "/d/luocheng/square"
#define YH_GIN      1500
#define YH_KEE      2800
#define YH_SEN      1000

// 瀕死時可以逃去的羅城房間（不含安全區、私塾密室、客棧客房）。
string *HIDE_ROOMS = ({
    "square", "north_street", "south_street", "west_street", "east_street1", "east_street2",
    "west_gate", "east_gate", "empty_house", "manor", "alley", "school", "altar_yard",
    "road", "bridge", "burning_pit", "post_house",
});

int escaped;    // 瀕死逃過一次了

void beast_special();
void wander();

void create()
{
    seteuid(getuid());
    set_name("雍和", ({ "brutal beast", "beast" }));
    set_race("beast");
    set_class("commoner");
    set_level(60);
    set("unit", "隻");
    set("age", 800);
    set("long", "雍和本是豐山上的怪獸﹐不知為何會躲在這裡﹐你看牠似猿而有爪﹐目細卻血紅﹐嘴巴突出似鳥卻現紅色﹐身上有毛而呈紅色﹐牠站起來比你高出兩三倍﹐這樣一隻龐然大物向你張牙舞爪﹐你不禁害怕起來。\n");
    set("beast_actions", ({
        ([ "action": "$N猛地人立起來﹐兩隻利爪交叉往$n的$l撕去", "damage_type": "抓傷" ]),
        ([ "action": "$N尖喙一啄﹐直取$n的$l", "damage_type": "刺傷" ]),
        ([ "action": "$N身子一擰﹐那條粗尾巴像鐵鞭一樣掃向$n的$l", "damage_type": "瘀傷" ]),
    }));
    set("attitude", "peaceful");     // 在冰牆後出場時先不動手，出了洞才主動攻擊
    set("no_slave", 1);
    set("chat_chance", 6);
    set("chat_msg", ({ (: wander :) }));
    set("chat_chance_combat", 25);
    set("chat_msg_combat", ({ (: beast_special :) }));
    set_beast(10);
    set_attr("con", 70);    // 形體上限照根骨算，要在 setup() 之前設
    set("hunt_msg", "$N一雙細目血紅欲滴﹐尖嘯一聲﹐伸爪向$n撲來！");   // 記仇敘述（combatd.c hunt_msg，使用者確認，2027-01-02）
    setup();
    foreach( string st, int v in ([ "gin": YH_GIN, "kee": YH_KEE, "sen": YH_SEN ]) ) {
        set_stat_maximum(st, v);
        set_stat_effective(st, v);
        set_stat_current(st, v);
    }
}

// 城裡沒在打的時候，房間裡看到的樣子（舊站「鬼鬼祟祟地躲在暗處」）。
varargs string short(int raw)
{
    string str = ::short(raw);

    if( raw || is_fighting() || !living(this_object()) || !environment() ) return str;
    if( environment()->query("map/area") == "羅城" ) return str + " ... 鬼鬼祟祟地躲在暗處";
    return str + " ... 蹲在碎冰堆裡﹐一雙紅眼直勾勾地盯著你";
}

/* ------------------------------------------------------------------
 * 出場、逃走、走動
 * ------------------------------------------------------------------ */

// 一道黑影閃過，換到另一個房間（不打了、對手也不再追著牠）。
void vanish_to(string dest)
{
    if( environment() )
        message("vision", "一道黑影閃過﹐雍和已經不見了！\n", environment());
    remove_all_enemy();
    move(dest);
    set("attitude", "aggressive");
}

// 冰牆碎了（peak_cave.c 呼叫）：一聲嘯，下一個 tick 沒人動手就逃到廣場。
void burst_out()
{
    command("say 哈哈！！");
    message_vision(HIR "$N猛地發嘯﹐只震得你雙耳欲聾！！\n" NOR, this_object());
    call_out("leave_cave", 2);
}

void leave_cave()
{
    if( !environment() ) return;
    if( is_fighting() ) {
        set("attitude", "aggressive");
        return;
    }
    vanish_to(SQUARE);
}

// 這間房間能不能走進去：羅城（map/area）裡、不是安全區。
int room_ok(object room)
{
    return objectp(room) && room->query("map/area") == "羅城" && !room->query("no_fight");
}

void wander()
{
    mapping exits;
    string *dirs, dir;
    object room;

    if( is_fighting() || !environment() ) return;
    if( !mapp(exits = environment()->query("exits")) || !sizeof(exits) ) return;
    dirs = keys(exits);
    dir = dirs[random(sizeof(dirs))];
    if( !stringp(exits[dir]) ) return;
    if( catch(room = load_object(exits[dir])) || !objectp(room) ) return;
    if( room->query("map/area") != "羅城" ) {     // 要出羅城了：回廣場
        vanish_to(SQUARE);
        return;
    }
    if( !room_ok(room) ) return;                    // 安全區不進去
    GO_CMD->main(this_object(), dir);
}

/* ------------------------------------------------------------------
 * 特殊攻擊
 * ------------------------------------------------------------------ */

object *here_enemies()
{
    return filter_array(query_enemy() - ({ 0 }), (: environment($1) == environment() :));
}

// 冰咒：冰錐打在場上所有的對手，冰寒傷害防禦力擋得掉一部分。
void ice_spell(object *enemy)
{
    message_vision(HIW "$N仰頭一聲怪嘯﹐四周寒氣驟起﹐無數冰錐朝四面八方激射而出！\n" NOR, this_object());
    foreach( object ob in enemy ) {
        int dam = 150 + random(150), ice = ob->query_temp("apply/armor_vs_ice");

        if( ice > 0 ) {
            dam = dam * 100 / (100 + ice);
            tell_object(ob, "冰錐扎在你身上﹐寒氣卻被擋去了大半。\n");
        } else {
            tell_object(ob, "冰錐扎進你的身子﹐寒氣直透骨髓！\n");
        }
        ob->consume_stat("kee", dam, this_object());
    }
}

// 噴毒：對一個對手噴毒，毒性強（沿用舊版通用的毒 poison，解毒藥與巫師 heal 都認得）。
void spit_poison(object ob)
{
    message_vision(HIM "$N紅喙一張﹐一股紫黑的毒液噴在$n臉上！\n" NOR, this_object(), ob);
    if( ob->query("life_form") != "living" ) return;
    tell_object(ob, "你只覺得臉上一陣火辣辣的劇痛﹐一股腥臭直衝腦門。\n");
    ob->set_condition("poison", ([
        "duration": 10,     // 發作十次
        "damage": 20,       // 每次扣形體（毒抗擋得掉一部分）
        "水": 8,            // 每次傷精
        "火": 15,           // 每次傷氣
        "金": 4,            // 每次傷神
    ]));
}

// 攝魂：傷一個對手的神，自己回氣（王秀才說牠以人的靈魂為食）。
void devour_soul(object ob)
{
    int dam = 60 + random(60);

    message_vision(CYN "$N張口一吸﹐$n只覺得魂魄像被一隻冰冷的手往外拽﹐眼前一陣發黑。\n" NOR, this_object(), ob);
    ob->consume_stat("sen", dam, this_object());
    supplement_stat("kee", dam * 2);
}

void beast_special()
{
    object *enemy = here_enemies();

    if( !sizeof(enemy) ) return;
    switch( random(3) ) {
    case 0: ice_spell(enemy); break;
    case 1: spit_poison(enemy[random(sizeof(enemy))]); break;
    case 2: devour_soul(enemy[random(sizeof(enemy))]); break;
    }
}

/* ------------------------------------------------------------------
 * 第一次瀕死：逃到羅城任一房間，全部補滿
 * ------------------------------------------------------------------ */

int near_death()
{
    mapping ex = query_exhausted(), de = query_destroyed();

    foreach( string st in ({ "gin", "kee", "sen", "HP" }) ) {
        if( (mapp(ex) && ex[st]) || (mapp(de) && de[st]) ) return 1;
        if( query_stat_maximum(st) > 0 && query_stat(st) * 10 < query_stat_maximum(st) ) return 1;
    }
    return 0;
}

void restore_all()
{
    foreach( string st in ({ "gin", "kee", "sen", "HP" }) ) {
        if( query_stat_maximum(st) <= 0 ) continue;
        set_stat_effective(st, query_stat_maximum(st));
        set_stat_current(st, query_stat_maximum(st));
    }
    clear_statistic_flags();
}

int escape_once()
{
    string *rooms;

    if( escaped || !environment() ) return 0;
    escaped = 1;
    rooms = map_array(HIDE_ROOMS, (: "/d/luocheng/" + $1 :)) - ({ base_name(environment()) });
    restore_all();
    vanish_to(rooms[random(sizeof(rooms))]);
    return 1;
}

// 瀕死要趕在系統處理昏倒、死亡（::heart_beat）之前（同鬼王散殃的寫法）。
static void heart_beat()
{
    if( environment() && living(this_object()) && !escaped && near_death() ) escape_once();
    ::heart_beat();
}

varargs void unconcious(string reason)
{
    if( escape_once() ) return;
    ::unconcious(reason);
}

void die()
{
    object env = environment();

    if( env ) {
        new(OBJ "yonghe_head")->move(this_object());
        new(OBJ + (random(2) ? "brutal_beasts_claw" : "brutal_beasts_tail"))->move(this_object());
    }
    ::die();
}
