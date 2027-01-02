// /d/fengcheng/npc/obj/lee_letter.c — 李儒收下蛇膽後寫的信。交給天山小木屋的柳清清，學柳家拳法。

inherit ITEM;

void create()
{
    set_name("信", ({ "note" }));
    set_weight(10);
    if( !clonep() ) {
        set("unit", "封");
        set("value", 0);
        set("long", "一封簡短的信.\n");
    }
    set("liuh_ken_note", 1);
    setup();
}
