// /d/luocheng/npc/soul_umbrella.h — 羅城收魂傘任務：空空和尚與隨緣老道共用的流程與台詞。
// 設計見 docs/AREA_LUOCHENG.md「收魂傘任務」（使用者定案，2026-12-28）。
//
// 用法：NPC 檔先 #define UMB_ROLE "taoist" 或 "bonze"，再 #include 這個檔。
//
// 流程：
//   1. 當下看得見鬼（陰陽眼 apply/vision_of_ghost，天生或法術開的都算）的人走進法壇小院，隨緣老道才搭話開任務。
//   2. 交少陰符 49 張、正陽符 81 張給老道（可以分幾次交），老道糊出灰色的收魂傘。
//   3. 迷羅香與灰傘交給空空和尚（先後不拘），和尚祈福，換成黃色（HIY）的收魂傘，能 capture 收鬼。
//   4. 黃傘交給和尚或老道都一樣，照傘裡的鬼數換獎勵，傘清空還給玩家；另一個人在旁邊吐槽。
//      81 隻以上召出鬼王散殃（san_yang.c）。
// 進度記在玩家身上：luocheng_umbrella/stage（0 沒接、1 要符紙、2 拿到灰傘、3 拿到黃傘）、
// luocheng_umbrella/yin、luocheng_umbrella/yang（已經交了幾張符）。

#include <ansi.h>

#define UMB_KEY         "luocheng_umbrella/"
#define UMB_TICK        2
#define UMB_YIN_NEED    49
#define UMB_YANG_NEED   81
#define UMB_YIN_FILE    "/custom/item/scroll/yin"
#define UMB_YANG_FILE   "/custom/item/scroll/yang"
#define UMB_OBJ         "/d/luocheng/npc/obj/"
#define UMB_BOSS        "/d/luocheng/npc/san_yang"

string *UMB_RACE_GEAR = ({
    "malik_necklace", "dingling_legs", "woochan_ring", "jiaojao_boots", "girdle_of_headless", "yenhold_gauntlets",
    "ashura_mask", "yaksa_plate", "human_jade", "avatar_jewel", "blackteeth_mask", "rainner_robe",
});

/* ------------------------------------------------------------------
 * 兩人一搭一唱：每行 ({ 誰, 種類, 文字, 之後停幾 tick })
 * 誰：taoist、bonze、boss（散殃）。種類：
 *   say   說話（command("say …")）
 *   act   「動作﹕說話」同一行：文字寫成「動作|說話」，前段不上色、說的話 HIG；$N 是說話的人、$n 是玩家
 *   emote 小動作（command("emote …")）
 *   cyn   純敘述，青色（$N 是說話的人、$n 是玩家）
 *   call  呼叫說話的人身上的函式（文字是函式名稱，參數是玩家）
 * 說話的人不在場（被打死了）就跳過那一行。
 * ------------------------------------------------------------------ */

object umb_find(string who)
{
    object env = environment();

    if( !env ) return 0;
    switch( who ) {
    case "taoist": return present("taoist sui-yuan", env);
    case "bonze":  return present("bonze kong-kong", env);
    case "boss":   return present("san-yang", env);
    }
    return 0;
}

// 一段對話進行中（記開始的時間；說話的人中途被打死、對話斷掉時，一分鐘後自動解除）。
int umb_busy()
{
    int t;

    if( !environment() ) return 0;
    t = environment()->query_temp("luocheng_umbrella_busy");
    return t && time() - t < 60;
}

void umb_set_busy(int on)
{
    if( !environment() ) return;
    if( on ) environment()->set_temp("luocheng_umbrella_busy", time());
    else environment()->delete_temp("luocheng_umbrella_busy");
}

// 讓說話的人自己下指令（command() 只能對自己用；散殃也有同名函式）。
void umb_cmd(string str) { command(str); }

void umb_line(object me, mixed *ln)
{
    object who = umb_find(ln[0]);
    string *part;

    if( !objectp(who) || !living(who) ) return;
    switch( ln[1] ) {
    case "say":   who->umb_cmd("say " + ln[2]); break;
    case "emote": who->umb_cmd("emote " + ln[2]); break;
    case "act":
        part = explode(ln[2], "|");
        message_vision("$N" + part[0] + "﹕" HIG + part[1] + "\n" NOR, who, me);
        break;
    case "cyn":   message_vision(CYN + ln[2] + "\n" NOR, who, me); break;
    case "call":  call_other(who, ln[2], me); break;
    }
}

// keep：玩家走開也照樣說完（鬼王出場用）。
void umb_run(object me, mixed *lines, int i, int keep)
{
    if( !this_object() || !environment() ) return;
    if( i >= sizeof(lines) || (!keep && (!objectp(me) || environment(me) != environment())) ) {
        umb_set_busy(0);
        return;
    }
    umb_set_busy(1);
    umb_line(me, lines[i]);
    if( i + 1 >= sizeof(lines) ) {
        umb_set_busy(0);
        return;
    }
    if( lines[i][3] <= 0 ) {   // 停頓 0：下一句在同一個 tick 內立刻接著出現
        umb_run(me, lines, i + 1, keep);
        return;
    }
    call_out("umb_run", lines[i][3] * UMB_TICK + 1, me, lines, i + 1, keep);
}

varargs void umb_start(object me, mixed *lines, int keep)
{
    umb_set_busy(1);
    call_out("umb_run", 1, me, lines, 0, keep);
}

int umb_stage(object me) { return me->query(UMB_KEY "stage"); }
void umb_set_stage(object me, int n) { me->set(UMB_KEY "stage", n); }

/* ------------------------------------------------------------------
 * 台詞
 * ------------------------------------------------------------------ */

mixed *TALK_OPEN = ({
    ({ "taoist", "act",   "捻著稀稀落落的鬍子|這羅城的冤魂多得數不清﹐老道正想法子收拾。", 1 }),
    ({ "bonze",  "say",   "阿彌陀佛﹐收拾什麼﹐超度才是正途。", 1 }),
    ({ "taoist", "act",   "瞪了和尚一眼|不先收進來﹐你唸經給誰聽？", 1 }),
    ({ "bonze",  "act",   "雙手合十|冤魂聽見經聲﹐自然會來。", 1 }),
    ({ "taoist", "say",   "你唸了三天﹐一隻也沒來。", 1 }),
    ({ "bonze",  "emote", "咳了一聲﹐低頭撥起念珠。", 1 }),
    ({ "taoist", "act",   "忽然盯著$n的眼睛瞧了半天|閣下 ... 看得見那些東西吧？", 1 }),
    ({ "taoist", "act",   "轉頭對$n說道|這位朋友﹐老道想做一把收魂傘﹐就差符紙。", 1 }),
    ({ "taoist", "say",   "少陰符四十九張﹐正陽符八十一張﹐一張都不能少。", 1 }),
    ({ "bonze",  "act",   "小聲對$n說道|他上回畫的符﹐自己都認不出來。", 1 }),
    ({ "taoist", "say",   "少囉嗦！", 0 }),
});

mixed *TALK_MAKE = ({
    ({ "taoist", "emote", "把符紙一張張攤開﹐對著光看了半天﹐點了點頭。", 1 }),
    ({ "taoist", "cyn",   "$N削了幾根竹骨﹐把符紙一層層糊上去﹐忙得滿頭大汗。", 2 }),
    ({ "taoist", "call",  "umb_give_grey", 0 }),
    ({ "taoist", "act",   "含含糊糊地說道|傘是做好了﹐不過 ... 還得讓那和尚唸一唸。", 1 }),
    ({ "bonze",  "act",   "眉開眼笑|哦？道兄終於肯求貧僧了？", 1 }),
    ({ "taoist", "say",   "誰求你了！", 1 }),
    ({ "bonze",  "act",   "對$n說道|施主﹐貧僧祈福要點一炷迷羅香﹐寺裡帶來的早燒完了。", 0 }),
});

mixed *TALK_BLESS = ({
    ({ "bonze",  "cyn",   "$N點起迷羅香﹐捧著傘低聲唸起經來﹐香煙繞著傘骨慢慢打轉。", 2 }),
    ({ "bonze",  "cyn",   "傘面上的符字一個接一個亮了起來﹐透出一層淡淡的金光。", 1 }),
    ({ "bonze",  "call",  "umb_give_blessed", 0 }),
    ({ "bonze",  "say",   "好了﹐施主拿去吧。", 1 }),
    ({ "taoist", "act",   "撇了撇嘴|要不是老道的符畫得好﹐你唸到天亮也沒用。", 1 }),
    ({ "bonze",  "say",   "阿彌陀佛﹐道兄的符﹐貧僧方才順手幫你補了兩筆。", 1 }),
    ({ "taoist", "say",   "你 ... 你 ...", 0 }),
});

// 交傘換獎勵：[收傘的人][數量段] = ({ 收傘的人說的話, 另一個人的吐槽 })（「動作|話」或純說話）
mapping TURNIN = ([
    "taoist" : ([
        0 : ({ "act|看了看傘﹐搖頭說道|才這幾隻﹐老道開壇的香錢都不夠。", "say|道兄的香錢﹐不就是貧僧化緣化來的？" }),
        1 : ({ "say|這些碎銀是從傘裡抖出來的﹐大概是冤魂謝你的﹐收下吧。", "say|抖出來的？貧僧明明看見道兄從自己荷包裡掏的。" }),
        2 : ({ "say|這把劍是老道年輕時用的 ... 現在嘛﹐揮不太動了。", "say|道兄年輕時也揮不動。" }),
        3 : ({ "say|老道親手畫的思歸符﹐走到哪兒都回得了家。", "act|小聲說道|上回他自己用﹐回到李家村的豬圈裡去了。" }),
        4 : ({ "say|傘裡沾了怨氣的符紙﹐老道串起來了﹐戴著或許有點用處。", "say|道兄串的線﹐一扯就斷。" }),
        5 : ({ "say|當鋪裡翻出來的﹐羅城的人跑得急﹐好東西都沒帶走。", "say|阿彌陀佛﹐道兄這是在翻死人的東西。" }),
    ]),
    "bonze" : ([
        0 : ({ "say|施主﹐再多收幾位吧﹐貧僧唸一遍經﹐總不好只超度三五個。", "say|和尚唸經還論斤兩？" }),
        1 : ({ "say|冤魂留下一點心意﹐施主收著﹐也算了一樁因果。", "say|心意？那是他的香油錢﹐心疼得臉都綠了。" }),
        2 : ({ "say|貧僧在棺木底下撿到這把劍﹐出家人用不著﹐送給施主吧。", "say|棺材底下撿的也敢拿來送人？" }),
        3 : ({ "say|這是道兄畫的符﹐貧僧替他送了。", "say|哼﹐拿老道的東西做人情﹐倒挺大方。" }),
        4 : ({ "say|這串符貧僧唸過經﹐怨氣去了七八分。", "say|七八分？剩下那兩三分夠你頭痛的。" }),
        5 : ({ "say|有位冤魂託夢給貧僧﹐說這東西要送給有緣人。", "say|託夢？他昨晚睡得跟死豬一樣。" }),
    ]),
]);

mixed *TALK_BOSS = ({
    ({ "taoist", "act",   "看了傘一眼﹐臉色一變|這 ... 這也太多了。", 1 }),
    ({ "bonze",  "say",   "道兄﹐一起來吧﹐貧僧一個人壓不住。", 1 }),
    ({ "taoist", "say",   "這回聽你的。", 1 }),
    ({ "taoist", "cyn",   "$N繞著院子補插一圈桃木樁﹐空空和尚盤膝坐在中間﹐把收魂傘慢慢撐開。", 2 }),
    ({ "bonze",  "cyn",   "傘裡的冤魂一湧而出﹐院子裡陰風大作﹐桃木樁一根接一根裂開。", 1 }),
    ({ "bonze",  "call",  "umb_return_empty", 1 }),
    // 散殃出場到開口這幾句在同一個 tick 內說完（停頓 0），之後才是兩人的台詞（使用者指示，2026-12-29）。
    ({ "taoist", "cyn",   "地面喀啦一聲裂開一道縫﹐一股腥臭的黑氣從縫裡冒了上來。", 0 }),
    ({ "taoist", "call",  "umb_spawn_boss", 0 }),
    ({ "boss",   "act",   "仰天大笑|好一個和尚﹐好一個道士！", 0 }),
    ({ "boss",   "say",   "本王在下面餓了不知多少年﹐你們倒好﹐替本王把一城的冤魂收齊了。", 1 }),
    ({ "taoist", "act",   "罵道|都是你這禿驢﹐說什麼一次超度乾淨！", 1 }),
    ({ "bonze",  "act",   "罵道|是誰說傘裡越多越好的？", 1 }),
    ({ "taoist", "act",   "一把將和尚扯到身後﹐抽出桃木劍|躲好﹐別礙事。", 1 }),
    ({ "bonze",  "act",   "又擋到老道身前﹐雙掌合十|阿彌陀佛﹐道兄先走。", 1 }),
    // 再過 1 tick，四名鬼將一次全部出來，散殃開口後開戰。
    ({ "boss",   "call",  "start_battle", 0 }),
    ({ "boss",   "say",   "一個也別想走！", 0 }),
});

/* ------------------------------------------------------------------
 * 給東西
 * ------------------------------------------------------------------ */

void umb_hand(object me, object ob, string what)
{
    if( !objectp(ob) ) return;
    if( objectp(me) && environment(me) == environment() ) {
        message_vision("$N把" + what + "交給$n。\n", this_object(), me);
        if( ob->move(me) ) return;
    }
    if( environment() ) ob->move(environment());
}

void umb_give_grey(object me)
{
    if( !objectp(me) ) return;
    me->delete(UMB_KEY "yin");
    me->delete(UMB_KEY "yang");
    umb_set_stage(me, 2);
    umb_hand(me, new(UMB_OBJ "grey_umbrella"), "一把灰撲撲的收魂傘");
}

void umb_give_blessed(object me)
{
    if( !objectp(me) ) return;
    me->delete_temp(UMB_KEY "incense");
    me->delete_temp(UMB_KEY "grey");
    umb_set_stage(me, 3);
    umb_hand(me, new(UMB_OBJ "soul_umbrella"), "收魂傘");
}

// 鬼王出場：傘裡的鬼都放出去了，空傘還給玩家。
void umb_return_empty(object me)
{
    object umb;

    if( !environment() ) return;
    umb = environment()->query_temp("luocheng_umbrella_pending");
    environment()->delete_temp("luocheng_umbrella_pending");
    if( !objectp(umb) ) return;
    umb->set_ghosts(0);
    umb_hand(me, umb, "空了的收魂傘");
}

void umb_spawn_boss(object me)
{
    object boss;

    if( !environment() ) return;
    boss = new(UMB_BOSS);
    message_vision(CYN "一個高大的黑影從地縫裡慢慢爬了出來﹐眼裡兩團暗紅的光。\n" NOR, boss);
    boss->move(environment());
}

/* ------------------------------------------------------------------
 * 交傘
 * ------------------------------------------------------------------ */

int umb_tier(int n)
{
    if( n < 8 ) return 0;
    if( n < 16 ) return 1;
    if( n < 26 ) return 2;
    if( n < 50 ) return 3;
    if( n < 63 ) return 4;
    if( n < 81 ) return 5;
    return 6;
}

void umb_say(object who, string line, object me)
{
    string *part = explode(line, "|");

    if( !objectp(who) || !living(who) ) return;
    if( part[0] == "say" ) who->umb_cmd("say " + part[1]);
    else message_vision("$N" + part[1] + "﹕" HIG + part[2] + "\n" NOR, who, me);
}

object umb_reward(int tier)
{
    object ob;
    int n, silver;

    switch( tier ) {
    case 1:
        return 0;   // 銀子另外算（要知道鬼數）
    case 2: return new(UMB_OBJ "red_of_sword");
    case 3:
        ob = new(UMB_OBJ "hearth_scroll");
        ob->set_amount(3);
        return ob;
    case 4: return new(UMB_OBJ "curse_necklace");
    case 5: return new(UMB_OBJ + UMB_RACE_GEAR[random(sizeof(UMB_RACE_GEAR))]);
    }
    return 0;
}

void umb_turn_in(object me, object umb)
{
    string other = UMB_ROLE == "taoist" ? "bonze" : "taoist";
    object partner = umb_find(other), reward;
    int n, tier, silver, i;
    string *lines;

    if( !objectp(umb) ) { umb_set_busy(0); return; }
    if( !objectp(me) || environment(me) != environment() ) {
        // 人走了：傘留在原地，鬼一隻不少。
        umb->move(environment());
        umb_set_busy(0);
        return;
    }
    n = umb->query_ghosts();
    tier = umb_tier(n);

    if( tier == 6 ) {
        if( !objectp(partner) || !living(partner) ) {
            command("say 這麼多冤魂﹐我一個人可壓不住﹐等那傢伙回來再說。");
            umb_hand(me, umb, "收魂傘");
            umb_set_busy(0);
            return;
        }
        environment()->set_temp("luocheng_umbrella_pending", umb);
        umb_start(me, TALK_BOSS, 1);
        return;
    }

    lines = TURNIN[UMB_ROLE][tier];
    umb_say(this_object(), lines[0], me);
    if( tier == 1 ) {
        for(i = 0; i < n; i++) silver += 63 + random(19);
        reward = new("/obj/money/silver");
        reward->set_amount(silver);
        umb_hand(me, reward, chinese_number(silver) + "兩銀子");
    } else if( objectp(reward = umb_reward(tier)) ) {
        umb_hand(me, reward, reward->query("unit") == "疊" ? "三張思歸符" : "一" + reward->query("unit") + reward->name());
    }
    if( tier > 0 ) umb->set_ghosts(0);
    umb_hand(me, umb, "收魂傘");
    call_out("umb_quip", UMB_TICK, me, partner, lines[1]);
}

void umb_quip(object me, object partner, string line)
{
    umb_say(partner, line, me);
    umb_set_busy(0);
}

/* ------------------------------------------------------------------
 * 收東西（give）
 * ------------------------------------------------------------------ */

int umb_need(object me, string key, int need)
{
    return need - me->query(UMB_KEY + key);
}

// 老道：收符紙（可以分幾次交）。
int umb_accept_scroll(object me, object ob, string key, int need, string cname)
{
    int left = umb_need(me, key, need), amt = ob->query_amount();

    if( umb_stage(me) < 1 ) return notify_fail(name() + "瞄了一眼符紙﹐擺擺手說不用了。\n");
    if( left <= 0 ) return notify_fail(name() + "擺擺手﹕" + cname + "已經夠了。\n");
    if( amt > left ) return notify_fail(name() + "數了數﹐搖頭道﹕" + cname + "只差" + chinese_number(left) + "張﹐多了用不著。\n");
    me->add(UMB_KEY + key, amt);
    call_out("umb_after_scroll", 1, me, ob);
    return 1;
}

void umb_after_scroll(object me, object ob)
{
    int yin, yang;

    if( objectp(ob) ) destruct(ob);
    if( !objectp(me) ) return;
    yin = umb_need(me, "yin", UMB_YIN_NEED);
    yang = umb_need(me, "yang", UMB_YANG_NEED);
    if( yin > 0 || yang > 0 ) {
        command("say 嗯﹐" + (yin > 0 ? "少陰符還差" + chinese_number(yin) + "張" : "少陰符夠了")
            + "﹐" + (yang > 0 ? "正陽符還差" + chinese_number(yang) + "張。" : "正陽符夠了。"));
        return;
    }
    umb_start(me, TALK_MAKE);
}

// 和尚：收迷羅香與灰傘（先後不拘）。
int umb_accept_bless(object me, object ob, string what)
{
    if( me->query_temp(UMB_KEY + what) )
        return notify_fail(name() + "雙手合十﹕這個貧僧已經收下了。\n");
    me->set_temp(UMB_KEY + what, 1);
    call_out("umb_after_bless", 1, me, ob);
    return 1;
}

void umb_after_bless_rest(object me);

void umb_after_bless(object me, object ob)
{
    // 迷羅香可以堆疊（2026-12-29）：整堆交過來只收一炷，多的還給施主。
    if( objectp(ob) && objectp(me) && ob->query_amount() > 1 ) {
        ob->add_amount(-1);
        message_vision("$N留下一炷迷羅香﹐把其餘的還給了$n。\n", this_object(), me);
        ob->move(me);
        umb_after_bless_rest(me);
        return;
    }
    if( objectp(ob) ) destruct(ob);
    umb_after_bless_rest(me);
}

void umb_after_bless_rest(object me)
{
    if( !objectp(me) ) return;
    if( !me->query_temp(UMB_KEY "grey") ) {
        command("say 香是有了﹐傘呢？");
        return;
    }
    if( !me->query_temp(UMB_KEY "incense") ) {
        command("say 施主﹐還得有一炷迷羅香才行。");
        return;
    }
    umb_start(me, TALK_BLESS);
}

int accept_object(object me, object ob)
{
    string mark;

    if( !userp(me) ) return 0;
    if( umb_busy() ) return notify_fail(name() + "正忙著﹐沒空理你。\n");
    if( environment()->query_temp("luocheng_boss") )
        return notify_fail(name() + "正忙著對付鬼王﹐哪有空理你。\n");
    mark = ob->query("luocheng_umbrella");
    if( mark == "blessed" ) {
        umb_set_busy(1);
        call_out("umb_turn_in", 1, me, ob);
        return 1;
    }
    if( UMB_ROLE == "taoist" ) {
        if( base_name(ob) == UMB_YIN_FILE )
            return umb_accept_scroll(me, ob, "yin", UMB_YIN_NEED, "少陰符");
        if( base_name(ob) == UMB_YANG_FILE )
            return umb_accept_scroll(me, ob, "yang", UMB_YANG_NEED, "正陽符");
        if( mark == "grey" )
            return notify_fail(name() + "把傘推了回來﹕老道的傘沒問題﹐拿去給那和尚唸一唸。\n");
    } else {
        if( mark == "grey" ) return umb_accept_bless(me, ob, "grey");
        if( ob->id("milo incense") ) return umb_accept_bless(me, ob, "incense");
    }
    return 0;
}

/* ------------------------------------------------------------------
 * 臨死前互相調侃（使用者指示，2026-12-29）：說話的人快斷氣，句子斷斷續續；
 * 另一個人還活著就回他一句，已經不在（或昏過去）就只有臨死那句。
 * ------------------------------------------------------------------ */

mapping LAST_WORDS = ([
    "taoist" : ({
        "禿驢 ... 老道 ... 先走一步 ... 你那往生咒 ... 可別 ... 唸錯了 ...",
        "道兄放心﹐貧僧這回一個字都不唸錯﹐唸完再跟你算這筆帳。",
        "禿驢 ... 你等等 ... 老道 ... 這就下去 ... 跟你吵 ...",
    }),
    "bonze" : ({
        "道兄 ... 貧僧 ... 四大皆空 ... 就是 ... 你那張符 ... 還是 ... 畫歪了 ...",
        "死禿驢﹐到這時候還挑老道的符！你給我撐著﹐別走！",
        "道兄 ... 你走得 ... 太急 ... 符紙 ... 都沒帶上 ...",
    }),
]);

void umb_last_words()
{
    string other = UMB_ROLE == "taoist" ? "bonze" : "taoist";
    object partner = umb_find(other);
    string *w = LAST_WORDS[UMB_ROLE];

    // 一條命只說一次；打鬥中多半是先昏倒再被殺，所以昏倒前就說，死時已經說過就不再說。
    if( !environment() || !living(this_object()) || query_temp("umb_last_said") ) return;
    set_temp("umb_last_said", 1);
    if( objectp(partner) ) {
        command("say " + w[0]);
        if( living(partner) ) partner->umb_cmd("say " + w[1]);
    } else
        command("say " + w[2]);
}

// 昏倒後醒過來就算撿回一條命，下次快斷氣時再說一次。
varargs void revive(int quiet)
{
    delete_temp("umb_last_said");
    ::revive(quiet);
}

varargs void unconcious(string reason)
{
    umb_last_words();
    ::unconcious(reason);
}

void die()
{
    umb_last_words();
    ::die();
}
