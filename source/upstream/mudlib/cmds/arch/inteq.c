/* 巫師指令 inteq：變出一袋加悟性的裝備。NEW（使用者指示，2027-01-01）
 *   一個繡過的龍麟袋，籤牌題「INT EQ」；布衣與兩把短劍的字首固定是「無腸」（悟性+3）。
 *   其他部位用各區現有、不限種族、不是唯一物品裡悟性最高的；
 *   手、腿、腳沒有加悟性的裝備，放鎮嶽護腕、鎮嶽護腿與玄蛛皂白靴補滿。
 *   九個部位各一件、短劍一單握一左握，可以全部穿上不衝突（使用者指示，2027-01-01）。
 */
#include <command.h>
#include <daemon.h>

inherit F_CLEAN_UP;

#define BAG      "/custom/item/dragon_skin_bag_plus"
#define CLOTH    "/obj/area/obj/cloth"
#define SWORD    "/obj/area/obj/shortsword"
#define HELMET   "/d/shuiyue/npc/obj/skull_helmet"
#define ROSARY   "/d/swaylan/temple/npc/obj/rosary"
#define JADE     "/d/swaylan/forest/npc/obj/jade_armor"
#define RING     "/d/wutang/npc/obj/white_jade_ring"
#define TOPAZ    "/d/goat/npc/obj/topaz_belt"
#define BOOTS    "/d/npc/obj/spider_boots"
#define BRACERS  "/d/wuwei/npc/obj/zhenyue_bracers"
#define LEGGINGS "/d/wuwei/npc/obj/zhenyue_leggings"

// 袋裡的東西（照打開袋子時看到的順序）。
private string *ITEMS = ({ HELMET, ROSARY, CLOTH, JADE, TOPAZ, RING,
    BRACERS, LEGGINGS, BOOTS, SWORD, SWORD });

int main(object me, string arg)
{
    object bag, ob;
    int i;

    SECURED_ARCH_COMMAND;

    seteuid(ROOT_UID);
    if( arg && arg != "" ) return notify_fail("指令格式：inteq\n");

    bag = new(BAG);
    bag->set_bag_label("INT EQ");
    // 後放的排在前面，所以倒著放。
    for( i = sizeof(ITEMS) - 1; i >= 0; i-- ) {
        ob = new(ITEMS[i]);
        if( ITEMS[i] == CLOTH ) ENHANCE_D->apply_cloth_affix(ob, ([ "prefix": "無腸" ]));
        else if( ITEMS[i] == SWORD ) ENHANCE_D->apply_affix(ob, ([ "prefix": "無腸" ]));
        if( !ob->move(bag) ) destruct(ob);
    }

    if( bag->move(me) )
        message_vision("$N伸手往空中一探﹐取出了一個鼓鼓的龍麟袋。\n", me);
    else if( environment(me) && bag->move(environment(me)) )
        message_vision("$N伸手往空中一探﹐取出了一個鼓鼓的龍麟袋﹐身上放不下﹐落在了地上。\n", me);
    else {
        destruct(bag);
        return notify_fail("你身上和這裡都放不下了。\n");
    }
    return 1;
}

int help(object me)
{
write(@HELP
指令格式：inteq

變出一袋加悟性的全身裝備（籤牌 INT EQ），可以全部穿上不衝突。
布衣與兩把短劍都是字首無腸。
每下一次就多一袋。
HELP
    );
    return 1;
}
