/* CUSTOM GHOST NPC: 狂骨（舊站〈各種鬼魂〉，reference/es2_records/es2tips/2014-02-05-各種鬼魂-Ghosts.txt）
 * 龍安妖塔每層放 1～2 隻舊站的鬼（使用者指示，2026-12-30），放在妖塔三層；docs/AREA_LONGAN.md。
 */
inherit "/d/npc/ghost/std_ghost";

void create()
{
    set_name("狂骨", ({ "kyoukotu" }));
    set("long",
        "一具身著白色壽衣的人骨﹐在你週圍飄過來又飄過去...\n");
    set("ghost_chat", ({
        "狂骨的骨頭喀啦喀啦地響﹐在你身邊繞了一圈。\n",
        "狂骨幽幽地說道：「我死的好慘啊～～～～」\n",
    }));
    setup_ghost(40, 30);
}
