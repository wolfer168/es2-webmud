// /d/xueshan/npc/obj/python_gall.c — 千年白蟒身上的蛇膽。交給風城李儒，換一封給柳清清的信（柳家拳法）；
// 冷梅莊劍士進階時交給榮府歐陽鐘煉九轉冰心丹（d/rongfu/npc/ou_yang_zhong.c，認 liuh_ken_gall 記號）。

inherit ITEM;

void create()
{
    set_name("蛇膽", ({ "python gall", "python", "gall" }));
    set_weight(100);
    if( !clonep() ) {
        set("unit", "顆");
        set("value", 0);
        set("long", "一顆墨綠色的蛇膽，比雞蛋還大一圈，摸上去冰冰涼涼的，隱隱透著一股腥苦的藥氣。\n");
    }
    set("liuh_ken_gall", 1);
    setup();
}
