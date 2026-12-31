// /d/pingyang/obj/secret_letter.c — 密函：壓在平陽寨軍議堂沙盤底下的信（「平陽密函」事件）。
// 姜長纓寫給公孫一笑；交給公孫一笑、姜長纓或宗定遠各走一條線（docs/AREA_PINGYANG.md）。
// 拿到後 30 分鐘沒交出去就失效，改名「過時的密函」（由 /daemon/misc/pingyang_war_d.c 呼叫 expire()）。

inherit ITEM;

void create()
{
    set_name("密函", ({ "secret letter", "letter" }));
    set_weight(20);
    if( !clonep() ) {
        set("unit", "封");
        set("value", 0);
        set("no_sell", 1);
    }
    set("long",
        "一封火漆封口的信，封皮上沒有署名。展開來，字跡剛硬，一筆一畫都像刻\n"
        "上去的：\n"
        "　　大哥台鑒：小弟蟄伏武威，倏忽數載，日日與定遠那廝同處一營，\n"
        "未敢有一刻或忘當年之仇。今得確信，半月之後，武威全營將移防擘雲大澤，\n"
        "營中上下人心浮動，正是出手之時。屆時小弟當於營中接應，以響箭為號。\n"
        "　　　　　　　　　　　　　　　　　　　　　　弟　長纓　頓首\n"
        "這封信可以交給 (give) 該看的人。\n");
    // 書信、地圖、詩句、指令表這類要保留原本排版，look 時不重排（2026-12-31）。
    set("preformatted_long", 1);
    setup();
}

int is_pingyang_letter() { return 1; }
int query_expired() { return query("expired"); }

void expire()
{
    set("expired", 1);
    set_name("過時的密函", ({ "secret letter", "letter" }));
}
