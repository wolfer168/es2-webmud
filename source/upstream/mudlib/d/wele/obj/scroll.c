// /d/wele/obj/scroll.c — 《護法論》殘卷（藏經閣書架上，「怒目低眉」任務第一關讀理用）。
// 三段：戒定慧對照武學、大悲船師的故事、金剛與菩薩之問（只寫問題，不寫答案）。
// 讀完記號 wele/nuhmu/read，回方丈室由無念大師問三個問題（docs/martial_arts/白象寺_門派設計.md）。
inherit ITEM;

void create()
{
    set_name("《護法論》殘卷", ({ "sutra scroll", "scroll" }));
    set("unit", "卷");
    set("no_get", 1);
    set_weight(300);
    set("long", "一卷燒去了一角的舊經卷，攤開擱在書架上，紙色焦黃，字跡倒還清楚，可以讀讀看 (read scroll)。\n");
    setup();
}

void init()
{
    add_action("do_read", "read");
}

int do_read(string arg)
{
    object me = this_player();

    if( !arg || !id(arg) ) return 0;
    write(@TEXT
《護法論》殘卷

　　其一　戒定慧
　　習武之人，亦有三學。戒者，一招一式皆有分寸，可傷而不傷，
可殺而不殺，是為武之戒。定者，臨敵之際，刀臨頸而心不亂，是為
武之定。慧者，一掌未出，先看清當出手還是當收手，是為武之慧。

　　其二　大悲船師
　　昔有船師，載五百商人渡海。夜聞一惡人謀盡殺眾商，船師思之：
若告眾人，眾人必殺之，彼此皆造大惡；若默然不言，五百人皆死。
船師遂獨自出手，制此惡人，寧以一身擔其罪業。故知手段剛烈，未必
心無慈悲。

　　其三　金剛菩薩之問
　　或問：金剛何以怒目？菩薩何以低眉？
　　（以下燒缺）
TEXT
    );
    if( me->query("wele/nuhmu/stage") == 1 && !me->query("wele/nuhmu/read") ) {
        me->set("wele/nuhmu/read", 1);
        tell_object(me, "你把殘卷從頭到尾讀了一遍﹐心裡隱隱有些明白了﹐該回去見方丈了。\n");
    }
    return 1;
}
