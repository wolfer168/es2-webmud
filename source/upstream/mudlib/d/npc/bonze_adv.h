// /d/npc/bonze_adv.h — 和尚進階法門（三選二）學法任務的共用條件與說話節奏。
// 三位高僧共用：無想禪師（迷羅香法）、無慾師太（大悲咒）、大觀和尚（長生禪法）。
// 設計見 docs/martial_arts/寶蓮寺_門派設計.md「三選二學法任務」（使用者定案，2026-12-27）：
// - 寶蓮寺、天月庵弟子，善想禪要與門派武學都練到天賦上限，三門還沒學滿兩門，
//   走進高僧所在的房間，高僧就自己開口（不必 ask）。學了兩門就不能再學第三門。
// - 任務進度記在 bonze_adv/<法門代號>：0 沒接、1 起進行中（各任務自己定），-1 已學成。
// 用法：NPC 檔 #include 這個檔，並自己定義 TICK。

#define ADV_KEY     "bonze_adv/"

string *ADV_ALL = ({ "incense magic", "mercy magic", "longevity magic" });

int adv_learned(object me, string sk)
{
    return me->query_skill(sk, 1) > 0 || me->query_learn(sk) > 0;
}

int adv_count(object me)
{
    int n;
    foreach(string sk in ADV_ALL)
        if( adv_learned(me, sk) ) n++;
    return n;
}

/* 各派的門派武學（使用者定案，2026-12-27）。 */
string *adv_faction_arts(object me)
{
    switch( me->query("custom_faction") ) {
    case "bonze.kind": return ({ "kindness magic", "vajra staff" });
    case "bonze.moon": return ({ "moon magic", "moon whip", "leaf steps" });
    }
    return 0;
}

/* 修為夠不夠：善想禪要與門派武學都到天賦上限，三門還沒學滿兩門，這一門也還沒學過。 */
int adv_ready(object me, string sk)
{
    string *arts;

    if( !userp(me) || me->query_class() != "monk" ) return 0;
    if( !arrayp(arts = adv_faction_arts(me)) ) return 0;
    foreach(string s in ({ "absorption" }) + arts)
        if( me->query_skill(s, 1) < me->restored_skill_cap(s) ) return 0;
    if( adv_learned(me, sk) || adv_count(me) >= 2 ) return 0;
    return 1;
}

/* 玩家用 say 回話：以這些字開頭就算答應。 */
int adv_yes(string msg)
{
    if( !stringp(msg) ) return 0;
    foreach(string w in ({ "好", "是", "願意", "可以", "當然", "沒問題", "嗯", "行", "請", "謝", "多謝", "弟子願意" }))
        if( strsrch(msg, w) == 0 ) return 1;
    return 0;
}

/* 學成：直接給到一級（學會就能施展），練成敘述照技能檔的一句。 */
void adv_teach(object me, string sk)
{
    if( !adv_learned(me, sk) ) {
        me->advance_skill(sk, 1);
        SKILL_D(sk)->skill_completed(me, sk);
    }
    me->set(ADV_KEY + replace_string(sk, " ", "_"), -1);
}

int adv_stage(object me, string sk) { return me->query(ADV_KEY + replace_string(sk, " ", "_")); }
void adv_set_stage(object me, string sk, int n) { me->set(ADV_KEY + replace_string(sk, " ", "_"), n); }

/* ------------------------------------------------------------------
 * 一段段說話：lines 每項是 ({ 種類, 文字, 之後停幾 tick })。
 * 種類：say（NPC 說話）、cyn（青色敘述，$N 是 NPC、$n 是玩家）、
 * mutter（喃喃自語，說話的格式）、call（呼叫 NPC 自己的函式，文字是函式名稱）。
 * 說完前不理別人（adv_talking）；玩家走開就停。
 * ------------------------------------------------------------------ */
object adv_talking;

int adv_here(object who)
{
    return objectp(who) && environment(who) == environment() && living(this_object());
}

void adv_say_lines(object me, mixed *lines, int i)
{
    mixed *ln;

    if( !adv_here(me) || i >= sizeof(lines) ) { adv_talking = 0; return; }
    adv_talking = me;
    ln = lines[i];
    switch( ln[0] ) {
    case "say":    command("say " + ln[1]); break;
    case "cyn":    message_vision(CYN + ln[1] + "\n" NOR, this_object(), me); break;
    case "mutter":
        message("sound", CYN + name() + "喃喃道﹕" + ln[1] + "\n" NOR, environment());
        break;
    case "call":   call_other(this_object(), ln[1], me); break;
    }
    if( i + 1 >= sizeof(lines) ) { adv_talking = 0; return; }
    call_out("adv_say_lines", ln[2] * TICK, me, lines, i + 1);
}

void adv_start_lines(object me, mixed *lines)
{
    adv_talking = me;
    call_out("adv_say_lines", 1, me, lines, 0);
}
