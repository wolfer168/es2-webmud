// /d/luocheng/obj/shanhai_book.c — 【山海經】：羅城私塾密室搜書櫃掉出來的（d/luocheng/secret_room.c）。
// 雍和任務：私塾王老師（龍安王秀才）的書，交給他換火靈丹。不能研讀。敘述第一句是舊站原文。
// 區域文件見 docs/AREA_LUOCHENG.md。

inherit ITEM;

void create()
{
    set_name("【山海經】", ({ "shanhai book", "book" }));
    set_weight(300);
    if( clonep() )
        set_default_object(__FILE__);
    else {
        set("unit", "本");
        set("long", "這本書是講述本朝的海灣地理﹐風土人情和各神怪的描述的。\n扉頁上用小楷寫著「王氏藏書」四個字。\n");
        set("value", 0);
        set("yonghe_book", 1);
    }
}
