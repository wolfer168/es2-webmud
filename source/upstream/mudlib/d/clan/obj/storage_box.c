// /d/clan/obj/storage_box.c — 置物箱（庫房內）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-07）。
// 全幫共用、固定在地上的容器，像大水缸一樣可以放東西進去（不裝水）；容量是大水缸的 15 倍。
// 伺服器重開就清空，不另外存檔。

inherit ITEM;

void create()
{
    seteuid(getuid());
    set_name("置物箱", ({ "storage box", "box" }));
    set_max_encumbrance(4500000);
    set("long", "一隻樟木打造的大箱子﹐箱身包著鐵皮﹐牢牢釘在地上﹐幫中弟兄用不著的東西﹐都往這裡頭擱。\n");
    set("unit", "隻");
    set("no_get", 1);
    setup();
}

varargs int accept_object(object me, object ob)
{
    if( ob && userp(ob) ) return notify_fail("你不能將玩家放到容器裡面。\n");
    return 1;
}
