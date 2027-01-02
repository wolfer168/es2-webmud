// /d/fengcheng/npc/chen_xue_liang.c — 風城 NPC：劍甲門傳人 陳學亮（D16 交叉路口）。
//
// 教強化之術（enhance，設計見 docs/martial_arts/劍甲門_強化之術.md）：
//   ask chen about 強化之術 → 條件夠了，他說三句話（遇到同好開心、樂意分享所學、教給玩家）後傳授。
//   條件（程式內部）：法術（magic）60、等級 10、兵刃精熟（weapon mastery）經驗 50000。
//   條件不夠時只說江湖口吻的婉拒，不提數字。
// 另外販賣小木系列練習武器（/obj/weapon/），房間裡有玩家時每 10 次呼吸（1 次呼吸＝1 tick）擲一次 random(101) > 80，中了才招呼一句（使用者指定，2027-01-02）。

#include <ansi.h>
#include <npc.h>

inherit F_VILLAGER;
inherit F_VENDOR;

#define SKILL_ID  "enhance"
#define TICK      2   // 1 tick 約 2 秒
#define HAWK      (10 * TICK)  // 每 10 次呼吸（tick）擲一次

void create()
{
    seteuid(getuid());
    set_name("陳學亮", ({ "chen xue-liang", "chen", "xue-liang", "xue liang", "xue", "liang" }));
    set("title", "劍甲門傳人");
    set_race("human");
    set_class("alchemist");
    set_level(60);
    set("gender", "male");
    set("age", 35);
    set("long", "劍甲門的傳人，身形精瘦，雙手布滿了打鐵留下的老繭。劍甲門無門戶之見，但凡對鑄兵鍛甲有天份的人，他都肯傾囊相授。\n"
        "他身旁擺著一排小木兵器，可以看看 (list) 有哪些貨色，再向他購買 (buy)。\n");
    set("merchandise", ([
        "/obj/weapon/small_wooden_axe" : 10,
        "/obj/weapon/small_wooden_blade" : 10,
        "/obj/weapon/small_wooden_hammer" : 10,
        "/obj/weapon/small_wooden_dagger" : 10,
        "/obj/weapon/small_wooden_needle" : 10,
        "/obj/weapon/small_wooden_pike" : 10,
        "/obj/weapon/small_wooden_staff" : 10,
        "/obj/weapon/small_wooden_sword" : 10,
    ]));
    set_skill("unarmed", 60);
    set_skill("dodge", 60);
    set_skill("parry", 60);
    set_power("A");
    setup();
}

void init()
{
    ::init();
    add_action("do_vendor_list", "list");
    if( userp(this_player()) && find_call_out("hawk") == -1 )
        call_out("hawk", HAWK);
}

// 每 10 次呼吸擲一次，random(101) > 80 才招呼一句；房間裡沒有玩家就停，等下一位玩家進來再開始。
void hawk()
{
    object *who;

    if( !environment() ) return;
    who = filter_array(all_inventory(environment()), (: userp :));
    if( !sizeof(who) ) return;
    // 打鬥、昏迷，或正在傳授強化之術時不插話。
    if( random(101) > 80 && living(this_object()) && !is_fighting()
    &&  !sizeof(filter_array(who, (: $1->query_temp("fengcheng/chen_teaching") :))) )
        command("say 強化之術不好修習，貧道便賣些基礎武器讓你們練習。");
    call_out("hawk", HAWK);
}

void say_to(object who, string msg)
{
    if( !objectp(who) || environment(who) != environment() ) return;
    command("say " + msg);
}

void accept_inquiry(object who, string key)
{
    if( key != "強化之術" && key != "enhance" ) return;
    if( who->query_skill(SKILL_ID, 1) > 0 ) {
        command("say 強化之術你已經會了，往後多下些苦功便是。");
        return;
    }
    if( who->query_temp("fengcheng/chen_teaching") ) return;   // 正在傳授，不重複
    if( who->query_skill("magic", 1) < 60 ) {
        command("say 強化之術是法術一路，你的法術根基尚淺，還是先多下些功夫吧。");
        return;
    }
    if( who->query_level() < 10 ) {
        command("say 江湖路上你才走了沒幾步，閱歷太淺，過些時日再來吧。");
        return;
    }
    if( who->query_score("weapon mastery") < 50000 ) {
        command("say 你在兵刃上的歷練還不夠深，不明白武器的脾性，這門功夫教了也是白教。");
        return;
    }
    who->set_temp("fengcheng/chen_teaching", 1);
    command("say 難得遇上同好，貧道今日真是開心！");
    call_out("say_to", TICK, who, "劍甲門的鑄兵鍛甲之術向來不藏私，貧道樂意與有緣人分享所學。");
    call_out("say_to", 2 * TICK, who, "強化之術的法門與要訣，貧道這就傳授給你，往後行走江湖，自有用處。");
    call_out("teach", 3 * TICK, who);
}

void teach(object who)
{
    if( !objectp(who) ) return;
    who->delete_temp("fengcheng/chen_teaching");
    if( environment(who) != environment() ) return;
    who->set_skill(SKILL_ID, 1);
    who->set_learn(SKILL_ID, 1);
    tell_object(who, CYN + "陳學亮將「強化之術」的法術和要訣傳授給你。\n" NOR);
}
