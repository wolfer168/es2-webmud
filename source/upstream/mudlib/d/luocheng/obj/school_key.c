// /d/luocheng/obj/school_key.c — 銅鑰匙：後街窄巷的小溝裡撈得到（d/luocheng/alley.c），開私塾密室的暗門。
// 區域文件見 docs/AREA_LUOCHENG.md。

inherit ITEM;

void create()
{
    set_name("銅鑰匙", ({ "copper key", "key" }));
    set_weight(50);
    if( clonep() )
        set_default_object(__FILE__);
    else {
        set("unit", "把");
        set("long", "一把沾滿爛泥的銅鑰匙﹐柄上刻著一個小小的「塾」字。\n");
        set("value", 10);
        set("lock", "luocheng_school");   // 開私塾的暗門（d/luocheng/school.c）
    }
}
