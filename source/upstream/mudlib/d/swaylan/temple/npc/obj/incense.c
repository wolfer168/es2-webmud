// /d/swaylan/temple/npc/obj/incense.c — 迷羅香（寶蓮寺無想禪師販售，舊站十五兩銀子）。
// 禪定修養一萬以上才點得起來（只有和尚）；一個房間同時只能燒一炷；點燃後恢復 8～10 次，每 3 tick 一次。
// 學過迷羅香法的人點燃前可以先祝禱。規則都寫在 /daemon/skill/incense_magic.c。
// 設計見 docs/martial_arts/寶蓮寺_門派設計.md「迷羅香」（使用者定案，2026-12-26）。
// 可堆疊（使用者指示，2026-12-29）：點香時從一堆裡分出一炷供在地上，那一炷不再跟別堆合併。

inherit COMBINED_ITEM;

int heal, relief, pulses_left, interval;

void create()
{
    set_name("迷羅香", ({ "milo incense", "incense" }));
    if( !clonep() ) {
        set("unit", "些");
        set("base_unit", "炷");
        set("base_value", 1500);     // 十五兩銀子（舊站售價）
        set("base_weight", 50);
        set("long", "一炷暗褐色的線香﹐據說是寶蓮寺僧人用數十種草藥調製而成﹐"
            "點燃 (light) 後的香氣能讓人心神安寧。\n");
    }
    set_amount(1);
    setup();
}

void init()
{
    add_action("do_light", "light");
    add_action("do_pray", "pray");
}

// 從這一堆分出一炷（只有一炷就是自己）；分出來的那炷不跟別堆合併，點著後才不會被併掉。
object take_one(object me)
{
    object ob;

    if( query_amount() <= 1 ) {
        set_temp("no_combine", 1);
        return this_object();
    }
    ob = new(base_name(this_object()));
    ob->set_temp("no_combine", 1);
    ob->set_amount(1);
    add_amount(-1);
    ob->move(me);
    return ob;
}

int do_light(string arg)
{
    object me = this_player(), ob;
    int ok;

    if( !arg || !id(arg) || environment() != me ) return 0;
    ob = take_one(me);
    ok = SKILL_D("incense magic")->light_incense(me, ob);
    // 沒點成：分出來的那炷稍後放回原來那堆（不能當場放，免得蓋掉點不成的原因）。
    if( !ok && objectp(ob) ) call_out("merge_back", 0, ob);
    return ok;
}

void merge_back(object ob)
{
    if( !objectp(ob) || ob->query("burning") ) return;
    if( ob == this_object() ) {
        delete_temp("no_combine");
        return;
    }
    add_amount(1);
    destruct(ob);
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
