// /d/swaylan/temple/npc/obj/incense.c — 迷羅香（寶蓮寺無想禪師販售，舊站十五兩銀子）。
// 禪定修養一萬以上才點得起來（只有和尚）；一個房間同時只能燒一炷；點燃後恢復 8～10 次，每 3 tick 一次。
// 學過迷羅香法的人點燃前可以先祝禱。規則都寫在 /daemon/skill/incense_magic.c。
// 設計見 docs/martial_arts/寶蓮寺_門派設計.md「迷羅香」（使用者定案，2026-12-26）。

inherit ITEM;

int heal, relief, pulses_left, interval;

void create()
{
    set_name("迷羅香", ({ "milo incense", "incense" }));
    set_weight(50);
    if( !clonep() ) {
        set("unit", "炷");
        set("value", 1500);     // 十五兩銀子（舊站售價）
        set("long", "一炷暗褐色的線香﹐據說是寶蓮寺僧人用數十種草藥調製而成﹐"
            "點燃 (light) 後的香氣能讓人心神安寧。\n");
    }
    setup();
}

void init()
{
    add_action("do_light", "light");
    add_action("do_pray", "pray");
}

int do_light(string arg)
{
    if( !arg || !id(arg) || environment() != this_player() ) return 0;
    return SKILL_D("incense magic")->light_incense(this_player(), this_object());
}

int do_pray(string arg)
{
    if( !arg || !id(arg) || environment() != this_player() ) return 0;
    return SKILL_D("incense magic")->start_prayer(this_player(), this_object());
}

void burn_out()
{
    if( environment() )
        tell_room(environment(), "迷羅香燃到了盡頭﹐最後一縷青煙也散去了。\n");
    destruct(this_object());
}

void pulse()
{
    object daemon = SKILL_D("incense magic");

    if( objectp(daemon) ) daemon->incense_pulse(this_object(), heal, relief);
    if( --pulses_left <= 0 ) {
        burn_out();
        return;
    }
    call_out("pulse", interval);
}

/* 由 incense_magic.c 的 light_incense() 呼叫：香已移到地上。 */
void start_burning(int amount, int fatigue, int times, int seconds)
{
    heal = amount;
    relief = fatigue;
    pulses_left = times;
    interval = seconds;
    set("burning", 1);
    set("no_get", "香正燃著﹐還是別去動它吧。\n");
    set("long", "一炷迷羅香正供在地上燃著﹐青煙裊裊﹐散出一股教人心神安寧的清香。\n");
    call_out("pulse", interval);
}
