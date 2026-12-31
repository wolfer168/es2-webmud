// /d/fengcheng/npc/lee_ru.c — 舊站 NPC：李儒（Li ru）。
/*
LEGACY NPC. 名稱、英文 ID、敘述、年紀、性別、種族、裝備取自舊站畫面紀錄（DOCUMENTED，
docs/LEGACY_ROOM_NPC_COMPENDIUM.md）；職業、等級、強度、門派、行為依使用者提供的
「舊有 NPC 待製作清單」（2026-10-15）。尚未放入地圖。
舊站區域：柳家；房間：民宅。
尚未製作的裝備（先空著）：錦袍(Expensive cloth)。
柳家拳法（使用者指示，2027-01-01：加回舊站蛇膽路線）：收下雪山千年白蟒的蛇膽，寫一封信給天山的柳清清。
對話照舊站 es2_pal〈Quest--柳家拳法〉全文；每句隔 1 tick。
*/
#include <ansi.h>

inherit "/custom/legacy_npc/legacy_npc";

#define TICK 2   // 1 tick 約 2 秒
#define BUSY "liuh_ken/gall"
#define LETTER "/d/fengcheng/npc/obj/lee_letter"

void create()
{
    seteuid(getuid());
    set_name("李儒", ({ "lee ru", "lee", "ru" }));
    set_race("human");
    set_class("scholar");
    set_level(20);
    set("gender", "male");
    set("age", 85);
    set("long",
        "李儒乃是當地的名士，雖然曾是縣官，可是卻結識了不少江\n"
        "湖中人。相傳他的輕功獨步江湖，只可惜歲月不饒人，人到\n"
        "晚年身子是一天不如一天了。兩年前辭官回家養病。\n");
    // 任務 NPC：不可被通靈之術附身（使用者指示，2026-12-21）。
    set("no_slave", 1);
    set_power("B");
    setup();
    carry_object("/d/npc/obj/black_doli")->wear();   // 黑斗笠
    carry_object("/d/npc/obj/steel_longsword")->wield();   // 精鋼長劍
}

// ------------------------------------------------------------------
// 蛇膽 → 信：舊站原文的順序，每句隔 1 tick。收下的蛇膽刪掉。
// ------------------------------------------------------------------
int accept_object(object who, object ob)
{
    if( !ob->query("liuh_ken_gall") ) return 0;
    if( query_temp(BUSY) ) return 0;
    set_temp(BUSY, 1);
    call_out("drop_item", 1, ob);
    call_out("talk", 1, who, 0);
    return 1;
}

void drop_item(object ob)
{
    if( objectp(ob) && environment(ob) == this_object() ) destruct(ob);
}

void talk(object who, int step)
{
    object note;

    if( !objectp(who) || environment(who) != environment() ) {
        delete_temp(BUSY);
        return;
    }
    switch( step ) {
    case 0: command("say 真是有勞少俠了。"); break;
    case 1: command("emote 低頭沉思。"); break;
    case 2: message_vision("$N喃喃自語﹕" HIG "打得到千年蛇膽，想必身手一定不差。" NOR "\n", this_object()); break;
    case 3: command("emote 低頭沉思。"); break;
    case 4: command("emote 好像下了很大決心的樣子。"); break;
    case 5: command("say 老夫倒是有幾個會武功的朋友...."); break;
    case 6: command("emote 揮筆急書。"); break;
    default:
        delete_temp(BUSY);
        note = new(LETTER);
        if( note->move(who) )
            message_vision("$N交給$n一封信。\n", this_object(), who);
        else {
            note->move(environment());
            message_vision("$N把一封信擱在桌上。\n", this_object());
        }
        return;
    }
    call_out("talk", TICK, who, step + 1);
}
