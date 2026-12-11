// /d/chin/npc/obj/clear_potion.c — 天清玉露（Clear potion），潘焦（N32 小庫房）販售，一瓶 320 兩銀子。
// 一瓶十口；每喝一口飲水 +10，身上每一種毒的發作次數各少 2 次；
// 喝到毒全部解掉時顯示一句解毒的敘述（十五字以內）。
// 設計：docs/AREA_CHIN.md（使用者，2026-12-10）。

inherit LIQUID_ITEM;

#define SIP_VOLUME  10

// 會「發作」的毒與各自的記數方式：
//   poison：舊版通用毒，duration 每 tick 減一、每 tick 發作一次。
//   blue_venom：藍涎刀之毒，left 以 tick 計、每 2 tick 發作一次。
//   其餘武器劇毒（custom/condition/weapon_poison.c）：left 就是剩下的發作次數。
private mapping POISONS = ([
    "poison":             ({ "duration", 1 }),
    "blue_venom":         ({ "left", 2 }),
    "hundred_poison":     ({ "left", 1 }),
    "maggot_poison":      ({ "left", 1 }),
    "phoenix_poison":     ({ "left", 1 }),
    "rain_poison":        ({ "left", 1 }),
    "skull_heart_poison": ({ "left", 1 }),
    "wraith_poison":      ({ "left", 1 }),
]);

void create()
{
    set_name("天清玉露", ({ "clear potion", "potion" }));
    if( !clonep() ) {
        set("long", "一瓶澄澈如水的玉露，湊近一聞，清冽的香氣直透腦門，據說能一點一滴化去體內的毒性。\n");
        set("density", 1);
        set("base_value", 320);   // 每單位 320 文 × 100 = 32000 文，即 320 兩銀子
        // 商店賣液體時要有容器裝；沒指定就會裝進玻璃瓶，玩家身上只看到「玻璃瓶」。
        set("default_container", "/d/chin/npc/obj/clear_potion_bottle");
    }
    setup();
    set_volume(SIP_VOLUME * 10);
}

int drink_ob(object me)
{
    string cnd;
    mixed *rule;
    mapping data;
    int had, left;
    object bottle = environment();

    message_vision("$N拔開瓶塞，喝了一口天清玉露，一股清涼直透肺腑。\n", me);
    me->supplement_stat("water", 10);

    foreach(cnd, rule in POISONS) {
        if( !mapp(data = me->query_condition(cnd)) ) continue;
        had++;
        // 直接改 data：set_condition() 會觸發 unapply/apply 而多開一條計時。
        data[rule[0]] -= 2 * rule[1];
        if( data[rule[0]] < rule[1] ) me->delete_condition(cnd);
        else left++;
    }
    if( had && !left )
        tell_object(me, "你體內的毒性已盡數化去。\n");

    // 最後一口：瓶子改成空瓶（自己的瓶子才改，倒進別的容器就不動）。
    if( query_volume() <= SIP_VOLUME && bottle && function_exists("set_empty", bottle) )
        bottle->set_empty();

    // add_volume 在喝光時會銷毀自己，放在最後。
    add_volume(-SIP_VOLUME);
    return 1;
}
