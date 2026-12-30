// /d/longan/npc/obj/fire_pill.c — 火靈丹（舊站 Fire_protection pill）：龍安王秀才給的至陽丹藥（雍和任務）。
// 吃下後約五分鐘內，甲子峰頂洞（/d/luocheng/peak_cave.c）的冰牆才打得碎（玩家 temp yonghe_fire 記到期時間）。
// 區域文件見 docs/AREA_LUOCHENG.md「雍和任務」。

inherit ITEM;

#define FIRE_SECONDS    300

void create()
{
    set_name("火靈丹", ({ "fire pill", "pill" }));
    set_weight(10);
    if( clonep() )
        set_default_object(__FILE__);
    else {
        set("unit", "顆");
        set("long", "一顆朱紅的丹丸﹐捏在指間微微發燙﹐隱隱有一股硫磺味。\n");
        set("value", 0);
        set("no_pawn", 1);
    }
}

int stuff_ob(object me)
{
    message_vision("$N吃下一顆火靈丹。\n", me);
    tell_object(me, "一股熱氣從丹田直衝上來﹐洞裡的寒氣再也侵不進身。\n");
    me->set_temp("yonghe_fire", time() + FIRE_SECONDS);
    destruct(this_object());
    return 1;
}
