// /d/luocheng/npc/obj/oolong_pill.c — 羅城：烏龍丸（黃記藥鋪賣藥老人販售）。
// 舊站各地藥鋪都賣「烏龍丸(Oolong pill)」（舊站五兩銀子；羅城賣十兩、一次 50 顆）（reference/es2_records/es2tips/2014-01-26-藥鋪-藥草-藥房.txt）。
// 使用者指示（2026-12-29）：比烏心丹（/obj/alchemist/black_pill.c）效果強一倍，飲水、食物減半：
//   精、氣各回 30（烏心丹 15）；口渴扣的水 15（烏心丹 30）、填肚子的量 3（烏心丹 5，減半進位）；
//   吃了昏沉（扣神）照烏心丹。寫法照烏心丹，不接煉丹系統。

inherit COMBINED_ITEM;

void create()
{
    set_name("烏龍丸", ({ "oolong pill", "pill" }));
    if( !clonep() ) {
        set("unit", "些");
        set("long",
            "烏龍丸是藥鋪照著烏心丹的方子加重了藥力配出來的﹐顏色更黑﹐氣味也衝﹐\n"
            "恢復體力的效果強得多﹐吃了也不像烏心丹那樣口乾舌燥﹐只是一樣叫人昏昏\n"
            "沈沈的。\n");
        set("base_unit", "粒");
        set("base_value", 1000);   // 十兩銀子一顆（使用者指示，2026-12-29）
        set("base_weight", 5);
        set("pill_grade", 3);   // 丹藥階級：一階最高、三階最低（同烏心丹）
        set("no_pawn", 1);      // 丹藥不能賣給當鋪、不能典當，只能賣回藥鋪（同烏心丹）
    }
    set_amount(1);
    setup();
}

int stuff_ob(object me)
{
    if( me->query_stat_maximum("food") - me->query_stat("food") < 3 )
        return notify_fail(gender_self(me) + "的肚子已經撐得連這粒藥丸也吞不下去了。\n");
    message_vision("$N吞下一粒烏黑發亮的藥丸。\n", me);
    me->consume_stat("water", 15);
    me->supplement_stat("food", 3);
    me->damage_stat("sen", 1);
    me->consume_stat("sen", 4);
    me->supplement_stat("gin", 30);
    me->supplement_stat("kee", 30);
    add_amount(-1);
    return 1;
}

// 只合併同一檔案的堆疊（寫法同烏心丹）。
varargs int move(mixed dest, int silent)
{
    object other;
    if (!::move(dest, silent)) return 0;
    if (query_temp("no_combine")) return 1;
    foreach (other in all_inventory(environment())) {
        if (other != this_object() && base_name(other) == base_name(this_object())) {
            add_amount(other->query_amount());
            destruct(other);
        }
    }
    return 1;
}
