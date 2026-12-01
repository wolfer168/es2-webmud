// lao_wan.c — 老萬：武威軍營馬廄的馬伕，任務三（糧倉失火）嫌疑人之一。
// 密信藏在他看管的馬槽，但他不識字，可以排除。
#include <npc.h>
#include <ansi.h>
#include "/d/wuwei/wuwei.h"

inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("老萬", ({ "lao wan", "lao", "wan" }));
    set("title", "馬伕");
    set_race("human");
    set_class("commoner");
    set_level(15);
    set("gender", "male");
    set("age", 55);
    set("long", "老萬是武威軍營馬廄的馬伕，一輩子跟馬打交道，身上總帶著一股草料與馬汗的味道。\n");
    set_power("C");
    setup();
    carry_object("/d/npc/obj/hemp_cloth")->wear();
    carry_object("/d/npc/obj/clothboot")->wear();
}

int accept_fight() { return 0; }

void accept_inquiry(object who, string key)
{
    if( member_array(key, ({ "糧倉", "縱火", "內奸", "奸細", "密信", "馬槽" })) == -1 ) {
        command("say 馬兒餵得好好的，您別驚了牠們。");
        return;
    }
    command("say 俺不識字呀，那封信也不知是誰塞進槽裡的。");
    if( who->query(GS_STAGE) >= 2 ) who->set("wuwei/granary/groom", 1);
}
