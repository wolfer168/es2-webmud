// /d/wele/npc/bell_monk.c — 白象寺 NPC：撞鐘僧（新做，使用者確認人物名單，2026-12-24）。
// 守小鐘樓；ask monk about 懸鐘閣 說起天火前留下的銅鈴。
// 區域文件見 docs/AREA_WELE.md。

#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("撞鐘僧", ({ "bell monk", "bell", "monk" }));
    set_race("human");
    set_class("monk");
    set_level(20);
    set("gender", "male");
    set("age", 55);
    set("attitude", "peaceful");
    set("long", "一個瘦高的老僧，雙手粗糙，指節粗大，看得出撞了一輩子的鐘，耳朵卻有些背了，跟人說話總要大聲些。\n");
    set("custom_faction", "bonze.wele");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 仰頭望著那口古鐘﹐輕輕嘆了口氣。" :),
        (: command, "say 這口鐘多年沒響啦﹐上頭懸鐘閣那串銅鈴﹐倒是天火以前就掛著的。" :),
    }));
    set_power("B");
    setup();
    carry_object("/d/wele/npc/obj/monk_robe")->wear();
}

void accept_inquiry(object me, string key)
{
    if( strsrch(key, "懸鐘閣") != -1 || strsrch(key, "銅鈴") != -1 )
        command("say 懸鐘閣上那串銅鈴是天火以前就掛著的﹐寺裡別的東西燒了大半﹐偏偏它一只也沒少。");
    else if( strsrch(key, "鐘") != -1 )
        command("say 這口鐘是早年鳴鐘示警用的﹐太平日子裡﹐用不著它響。");
    else command("say 嗯﹖施主說甚麼﹖大聲點﹐老衲耳朵不大靈光啦。");
}
