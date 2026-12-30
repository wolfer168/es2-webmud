/* CUSTOM GHOST NPC: 髮鬼（舊站〈各種鬼魂〉，reference/es2_records/es2tips/2014-02-05-各種鬼魂-Ghosts.txt）
 * 龍安妖塔每層放 1～2 隻舊站的鬼（使用者指示，2026-12-30），放在妖塔四層；docs/AREA_LONGAN.md。
 */
inherit "/d/npc/ghost/std_ghost";

void create()
{
    set_name("髮鬼", ({ "kamioni" }));
    set("long",
        "一個長得十分秀氣的女鬼﹐一頭烏黑的秀髮猶如一條黑蟒 ...\n"
        "啊﹐她的頭髮真的就是一條黑蟒﹗﹗\n");
    set("ghost_chat", ({
        "髮鬼慢慢梳著頭髮﹐髮梢卻自己扭動起來﹐嘶嘶作響。\n",
        "髮鬼柔聲說道：「你看....我的頭髮....美不美....」\n",
    }));
    setup_ghost(40, 30);
}
