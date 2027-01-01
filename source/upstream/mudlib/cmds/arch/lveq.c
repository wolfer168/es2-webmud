/* 巫師指令 lveq：變出三袋升級用的裝備。NEW（使用者指示，2026-12-29）
 *   三個繡過的龍麟袋，籤牌分別題「CON EQ」「DEX EQ」「SPI EQ」（根骨、機敏、靈性）。
 *   衣服與短劍的詞綴固定，不擲骰；其他裝備直接用各區現有的檔案。
 *   lveq 的衣服與短劍只有字首；lveq 0 字首、字尾都有（使用者指示，2027-01-01）。
 *   三袋最後各放一串怨咒符鍊（使用者指示，2027-01-01）。
 * 袋子依 CON、DEX、SPI 的順序排在身上最前面（bag、bag 2、bag 3）。
 */
#include <command.h>
#include <daemon.h>

inherit F_CLEAN_UP;

#define BAG      "/custom/item/dragon_skin_bag_plus"
#define CLOTH    "/obj/area/obj/cloth"
#define SWORD    "/obj/area/obj/shortsword"
#define HAIRPIN  "/d/snow/obj/hairpin"
#define JADE     "/d/npc/obj/bi_jade_armor"
#define BOOTS    "/d/npc/obj/spider_boots"
#define ZHENYUE  "/d/wuwei/npc/obj/zhenyue_belt"
#define TOPAZ    "/d/goat/npc/obj/topaz_belt"
#define CRYSTAL  "/d/lee/npc/obj/crystal_ring"
#define SHEEP    "/d/lee/npc/obj/sheepskin_ring"
#define SAPPHIRE "/d/kangping/npc/obj/sapphire_ring"
#define NECKLACE "/d/luocheng/npc/obj/curse_necklace"

// 每袋：籤牌名稱、衣服與短劍的前綴、後綴、袋裡的東西（照打開袋子時看到的順序）。
private mixed *SETS = ({
    ({ "CON EQ", "太陽", "風波",
       ({ HAIRPIN, CLOTH, SWORD, SWORD, ZHENYUE, JADE, BOOTS, CRYSTAL, NECKLACE }) }),
    ({ "DEX EQ", "焦僥", "風波",
       ({ SHEEP, JADE, HAIRPIN, ZHENYUE, BOOTS, CLOTH, SWORD, SWORD, NECKLACE }) }),
    ({ "SPI EQ", "巫首", "羅漢",
       ({ CLOTH, HAIRPIN, JADE, BOOTS, SAPPHIRE, SWORD, SWORD, TOPAZ, NECKLACE }) }),
});

private object make_item(string file, string prefix, string suffix)
{
    object ob = new(file);
    mapping affix = ([ "prefix": prefix ]);

    if( suffix ) affix["suffix"] = suffix;
    if( file == CLOTH ) ENHANCE_D->apply_cloth_affix(ob, affix);
    else if( file == SWORD ) ENHANCE_D->apply_affix(ob, affix);
    return ob;
}

private object make_bag(mixed *data, int full)
{
    object bag = new(BAG), ob;
    string *files = data[3];
    int i;

    bag->set_bag_label(data[0]);
    // 後放的排在前面，所以倒著放。
    for( i = sizeof(files) - 1; i >= 0; i-- ) {
        ob = make_item(files[i], data[1], full ? data[2] : 0);
        if( !ob->move(bag) ) destruct(ob);
    }
    return bag;
}

int main(object me, string arg)
{
    object bag;
    int i, dropped;

    SECURED_ARCH_COMMAND;

    seteuid(ROOT_UID);
    if( arg && arg != "" && arg != "0" ) return notify_fail("指令格式：lveq [0]\n");

    for( i = sizeof(SETS) - 1; i >= 0; i-- ) {
        bag = make_bag(SETS[i], arg == "0");
        if( bag->move(me) ) continue;
        if( environment(me) && bag->move(environment(me)) ) dropped++;
        else destruct(bag);
    }
    message_vision("$N伸手往空中一探﹐取出了三個鼓鼓的龍麟袋。\n", me);
    if( dropped ) write("你身上放不下﹐有些袋子落在了地上。\n");
    return 1;
}

int help(object me)
{
write(@HELP
指令格式：lveq [0]

lveq     變出三袋升級用的裝備，衣服與短劍只有字首
lveq 0   同樣三袋，衣服與短劍字首、字尾都有

三袋依序是：
    bag      CON EQ   根骨
    bag 2    DEX EQ   機敏
    bag 3    SPI EQ   靈性
每下一次就多三袋。
HELP
    );
    return 1;
}
