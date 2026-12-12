/* CUSTOM A-H RACE COMMAND: woochan replete */
#include <ansi.h>
inherit F_CLEAN_UP;
private void create() { seteuid(getuid()); }
int main(object me, string arg) {
    int age, water_cost, water_now, n, fatigue;
    if (me->query_race() != "woochan") return notify_fail("你不是無腸，無法使用 replete。\n");
    if (me->is_busy()) return notify_fail("你正忙著。\n");
    if (me->query_stat("sen") < 20) return notify_fail("你的神不足 20 點。\n");
    age = me->query("age");
    me->consume_stat("sen", 20);
    me->heal_stat("gin", age);
    me->heal_stat("kee", age);
    me->heal_stat("sen", age);
    // 原始種族資料：形體目前值與最大值各恢復 1+年紀/20，疲勞降低 1+年紀/20。
    n = 1 + age / 20;
    me->heal_stat("HP", n);
    me->supplement_stat("HP", n);
    fatigue = me->query_stat("fatigue") - n;
    me->set_stat_current("fatigue", fatigue < 0 ? 0 : fatigue);
    water_cost = me->query_stat_maximum("water") / 6;
    water_now = me->query_stat("water");
    if (water_now > 0) me->consume_stat("water", water_cost > water_now ? water_now : water_cost);
    me->start_busy(1);
    message_vision(HIC "$N全身上下發出一陣青氣﹐使得身上的傷口漸漸癒合了。\n" NOR, me);
    return 1;
}
int help(object me) { write("指令格式：replete\n消耗神 20，恢復精／氣／神受損的格子各「年紀」點，不恢復當前值；形體目前值與最大值各恢復 1+年紀/20，疲勞降低 1+年紀/20；另扣飲水最大值 1/6，飲水不足可照常使用並最低扣至 0。無冷卻，busy 1 tick。\n"); return 1; }
