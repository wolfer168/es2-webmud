// process.c — 分解野獸屍體（解牲技巧 butchery）。
// 設計見 docs/AREA_XUESHAN.md「解牲技巧」（使用者定案，2027-01-01）：
// - 只能分解剛死的野獸屍體（chard.c 在野獸屍體上記 beast_strength、beast_file）。
// - 可分解的野獸強度 不超過 解牲技巧 / 20 + 1（無條件捨去）；技能 0 級就能分解強度 1 的小獸。
// - 一具屍體能分解 random(定力 / 10) + 1 次，第一次動刀時決定、記在屍體上，換人接手不重骰。
// - 每次固定取得 1 塊肉，另有 (解牲技巧 / 20)% 的機會剝下 1 張皮。
// - 肉、皮依野獸強度分三階：1～3、4～6、7 以上；特殊動物另定（黑龍：筋、鱗、骨）。
// - 分解完畢，屍體只剩零碎骨頭，身上的東西掉在地上。

#include <ansi.h>

inherit F_CLEAN_UP;

#define BUTCHERY "butchery"

private void create() { seteuid(getuid()); }

// 三階的肉與皮
private string *MEAT = ({ "/d/obj/game_meat", "/d/obj/prime_meat", "/d/obj/wild_beast_meat" });
private string *HIDE = ({ "/d/obj/rough_hide", "/d/obj/thick_hide", "/d/obj/wild_beast_hide" });

// 特殊動物：({ 每次取得的東西, 剝得下來的東西, 最後一刀取得的東西 })；0 表示照一般三階。
private mapping SPECIAL = ([
    "/d/longan/npc/black_dragon" : ({ "/d/obj/black_dragon_sinew", "/d/obj/black_dragon_scale",
                                      "/d/obj/black_dragon_bone" }),
    // 白額虎、破蠡：肉照一般，皮是完整的虎皮，最後一刀卸下虎骨；雍和：雍和皮、赤紅獸喙（使用者指示，2027-01-01）。
    "/d/mengjia/npc/white_tiger"    : ({ 0, "/d/obj/whole_tiger_skin", "/d/obj/tiger_bone" }),
    "/d/chin/npc/nightmare_tiger"   : ({ 0, "/d/obj/whole_tiger_skin", "/d/obj/tiger_bone" }),
    "/d/luocheng/npc/yonghe"        : ({ 0, "/d/obj/yonghe_hide", "/d/obj/beast_beak" }),
    // 其他有名字的野獸（使用者指示，2027-01-01）：
    "/d/chin/npc/old_ox"            : ({ 0, "/d/obj/divine_ox_hide", "/d/obj/divine_ox_horn" }),          // 踏天神牛
    "/d/chin/npc/ghost_toad"        : ({ 0, "/d/obj/ghost_toad_skin", "/d/obj/toad_venom" }),             // 鬼臉蟾
    "/d/chin/npc/huge_monkey"       : ({ 0, "/d/obj/snow_ape_pelt", "/d/obj/ape_arm_bone" }),             // 雪白巨猿
    "/d/chin/npc/fire_elephant"     : ({ 0, "/d/obj/demon_elephant_hide", "/d/obj/fire_elephant_tusk" }), // 太炎魔象
    "/d/xueshan/npc/python"         : ({ 0, "/d/obj/white_python_skin", "/d/obj/python_fang" }),          // 千年白蟒
    "/d/shuiyue/npc/leopard"        : ({ 0, "/d/obj/flame_leopard_skin", "/d/obj/leopard_claw" }),        // 炎豹
]);

private int tier(int strength)
{
    if( strength <= 3 ) return 0;
    if( strength <= 6 ) return 1;
    return 2;
}

private void give_goods(object me, string file, string how)
{
    object ob = new(file);

    message_vision(how + ob->query("base_unit") + ob->name() + "。\n", me);
    if( !ob->move(me) ) {
        ob->move(environment(me));
        tell_object(me, "你身上拿不下了﹐只好先把" + ob->name() + "擱在地上。\n");
    }
}

int main(object me, string arg)
{
    object corpse, env = environment(me), inv;
    mixed *special;
    int lv, strength, total, done, intel;

    if( !arg ) arg = "corpse";
    if( !env || !objectp(corpse = present(arg, env)) || !corpse->is_corpse() )
        return notify_fail("這裡沒有這樣的屍體。\n");
    if( undefinedp(me->query_skills()[BUTCHERY]) )
        return notify_fail("你不懂得怎麼處理獵物﹐胡亂下刀只會糟蹋了好肉。\n");
    if( me->is_busy() ) return notify_fail("你正忙著別的事。\n");
    if( me->is_fighting() ) return notify_fail("你正在打鬥﹐哪有空處理獵物？\n");
    if( corpse->query("player_corpse") || !(strength = corpse->query("beast_strength")) )
        return notify_fail("你只懂得處理野獸的屍體。\n");
    if( !corpse->is_character() )
        return notify_fail("這具屍體已經腐爛了﹐什麼也取不下來。\n");

    lv = me->query_skill(BUTCHERY, 1);
    if( strength > lv / 20 + 1 )
        return notify_fail("這頭野獸筋骨粗壯﹐以你的火候還不知道該從哪裡下刀。\n");

    // 分解次數：第一次動刀時決定，換人接手也不重骰。
    total = corpse->query("butcher/total");
    if( total < 1 ) {
        total = random(me->query_attr("cps") / 10) + 1;
        corpse->set("butcher/total", total);
    }
    done = corpse->query("butcher/done");
    if( done >= total ) return notify_fail("這具屍體上能取的東西都取完了。\n");

    special = SPECIAL[corpse->query("beast_file")];
    message_vision("$N蹲下身來﹐順著筋骨的紋路剖開" + corpse->name() + "。\n", me);
    give_goods(me, special && special[0] ? special[0] : MEAT[tier(strength)], "$N俐落地割下了一");
    // 剝皮：(解牲技巧 / 20)%，以萬分之一計 = 技能 × 5。
    if( random(10000) < lv * 5 )
        give_goods(me, special && special[1] ? special[1] : HIDE[tier(strength)], "$N又小心翼翼地剝下了一");

    done++;
    corpse->set("butcher/done", done);

    // 技能點數：智力公式 ×（野獸強度 1～10）。
    intel = me->query_attr("int");
    if( intel < 1 ) intel = 1;
    me->improve_skill_exact(BUTCHERY, ((random(intel) + 1) * (random(intel) + 1) + random(intel)) * strength);
    me->start_busy(2);

    if( done >= total ) {
        if( special && sizeof(special) > 2 && special[2] )
            give_goods(me, special[2], "$N從剩下的骨架裡卸下了一");
        foreach( inv in all_inventory(corpse) ) inv->move(env);
        message_vision("$N分解完畢﹐地上只剩下一堆零碎的骨頭。\n", me);
        destruct(corpse);
    }
    return 1;
}

int help(object me)
{
    write(@HELP
指令格式﹕process corpse

用解牲技巧分解野獸的屍體﹐取肉剝皮。只能處理剛死不久的野獸﹐屍體
腐爛之後就取不下東西了。技能越高﹐能處理的野獸越兇猛﹐剝下獸皮的
機會也越大。一具屍體能分解幾次﹐第一次下刀時就決定了﹐定力越高﹐
能分解的次數越多。

取得的獸肉、獸皮可以賣給雪嶺村的皮貨商。

相關參考：help butchery
HELP
    );
    return 1;
}
