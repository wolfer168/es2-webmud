// /d/wele/npc/arhat.c — 羅漢陣的銅羅漢（十八尊共用一個檔，由石室 spawn_arhat() 呼叫 set_arhat() 決定是哪一尊）。
// 設計見 docs/martial_arts/白象寺_門派設計.md 第四節「十八銅人巷」（使用者定案，2026-12-24）：
// - 強度：一般 40 A、四式那八尊 45 A、沉思羅漢 50 A。
// - 武功：羅漢降魔功、杞庸步法，再從空手千葉掌法、拿杖區冥杖法、拿刀杞庸火焰刀三種裡隨機一種（各 1/3）；
//   技能等級照主修算法：人物等級 × 3。銅杖、銅刀打敗後不會掉。
// - 不主動攻擊，只擋住往深處的出口（見 maze/maze.h）。
// - 打敗後不留屍體：收勢退回壁龕，換成一尊不會動的銅像，不再攔路。
// 英文 ID 依十八羅漢各尊者的典故意譯（使用者要求，2026-12-23）。
#include <ansi.h>
#include <npc.h>

#define STATUE  "/d/wele/obj/arhat_statue"

mapping ARHATS = ([
    "jingzuo":   ({ "靜坐羅漢", "mighty arhat" }),
    "bajiao":    ({ "芭蕉羅漢", "forest-dweller arhat" }),
    "kaixin":    ({ "開心羅漢", "inner-buddha arhat" }),
    "jubo":      ({ "舉缽羅漢", "almsbowl arhat" }),
    "fuhu":      ({ "伏虎羅漢", "tiger-tamer arhat" }),
    "xiaoshi":   ({ "笑獅羅漢", "lion-friend arhat" }),
    "zuolu":     ({ "坐鹿羅漢", "deer-rider arhat" }),
    "qixiang":   ({ "騎象羅漢", "elephant-tamer arhat" }),
    "tuota":     ({ "托塔羅漢", "stupa-bearer arhat" }),
    "tanshou":   ({ "探手羅漢", "stretching arhat" }),
    "huanxi":    ({ "歡喜羅漢", "orator arhat" }),
    "budai":     ({ "布袋羅漢", "sack-bearer arhat" }),
    "xianglong": ({ "降龍羅漢", "dragon-tamer arhat" }),
    "kanmen":    ({ "看門羅漢", "gatekeeper arhat" }),
    "waer":      ({ "挖耳羅漢", "pure-ear arhat" }),
    "guojiang":  ({ "過江羅漢", "seafarer arhat" }),
    "changmei":  ({ "長眉羅漢", "long-brow arhat" }),
    "chensi":    ({ "沉思羅漢", "silent-practice arhat" }),
]);

// 四式那八尊（成對領悟）45 A；沉思羅漢 50 A；其餘 40 A。
string *STYLE_ARHATS = ({ "jubo", "fuhu", "tuota", "guojiang", "qixiang", "xiaoshi", "huanxi", "kanmen" });

string arhat_key;
int defeated;

void create()
{
    seteuid(getuid());
    set_name("銅羅漢", ({ "arhat" }));
    set_race("human");
    set_class("monk");
    set("gender", "male");
    set("age", 500);
    set("unit", "尊");
    set("long", "一尊銅鑄的羅漢﹐銅身泛著暗沉的光澤﹐關節處卻轉動自如﹐像是活的一般。\n");
    set("no_slave", 1);
}

void set_arhat(string key)
{
    mixed *info;
    string *words;
    int lv, sk;
    string style;

    if( !arrayp(info = ARHATS[key]) ) return;
    arhat_key = key;
    // 稱號有連字號的，另列空格的寫法（CLAUDE.md 的 ID 規則）。
    words = explode(info[1], " ");
    set_name(info[0], ({ info[1] }) + words + (({ replace_string(words[0], "-", " ") }) - words));
    set("long", "一尊銅鑄的" + info[0] + "﹐銅身泛著暗沉的光澤﹐關節處卻轉動自如﹐像是活的一般。\n");

    lv = key == "chensi" ? 50 : member_array(key, STYLE_ARHATS) != -1 ? 45 : 40;
    set_level(lv);
    set_power("A");
    sk = lv * 3;
    set_skill("luohan force", sk);
    set_skill("chi-yung steps", sk);
    map_skill("force", "luohan force");
    map_skill("dodge", "chi-yung steps");
    switch( random(3) ) {
    case 0:
        style = "unarmed";
        set_skill("buddha hands", sk);
        map_skill("unarmed", "buddha hands");
        map_skill("parry", "buddha hands");
        break;
    case 1:
        style = "staff";
        set_skill("anima staff", sk);
        map_skill("twohanded staff", "anima staff");
        map_skill("parry", "anima staff");
        break;
    default:
        style = "blade";
        set_skill("chi-yung blaze blade", sk);
        map_skill("twohanded blade", "chi-yung blaze blade");
        break;
    }
    setup();
    if( style == "staff" ) carry_object("/d/wele/npc/obj/copper_staff")->wield("twohanded staff");
    if( style == "blade" ) carry_object("/d/wele/npc/obj/copper_blade")->wield("twohanded blade");
}

string query_arhat_key() { return arhat_key; }

/* 打敗：換成銅像，通知石室；不留屍體，兵器跟著消失。 */
void defeat(object who)
{
    object room = environment(), statue;

    if( defeated ) return;
    defeated = 1;
    if( objectp(room) ) {
        message_vision(HIY "$N周身銅光一斂﹐退回壁龕﹐不再動彈。\n" NOR, this_object());
        statue = new(STATUE);
        statue->set_statue(name(), query("id"));
        statue->move(room);
        if( function_exists("arhat_defeated", room) ) room->arhat_defeated(arhat_key, who);
    }
    remove_all_enemy();
    foreach( object ob in all_inventory(this_object()) ) destruct(ob);
    destruct(this_object());
}

void die()
{
    object who = last_damage_giver();
    defeat(who);
}

varargs void unconcious(string reason)
{
    if( defeated ) return;
    // 昏倒時系統接著還會替這尊補一點精氣神，所以等這一拍結束再換成銅像。
    remove_all_enemy();
    call_out("defeat", 0, last_damage_giver());
}

void lose_fight(object opponent)
{
    call_out("defeat", 0, opponent);
}
