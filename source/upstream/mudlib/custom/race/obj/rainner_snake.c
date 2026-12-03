/* CUSTOM RACE OBJECT: 雨師妾的小蛇（綁定在主人身上的裝備）
 *
 * 經驗與斑點記在主人身上（rainner/snake/<顏色>），本物件只是依記錄產生的
 * 裝備；每次登入由雨師妾種族重建。能力依斑點線性成長，斑點 120 時達到上限。
 * 不能丟棄（丟下會自己爬回來）、給人、放進容器或被偷（偷牠一定被發現），
 * 主人昏倒、死亡時也拿不走、不會掉進屍體，其他人無法穿戴。
 *
 * 命名（使用者指示，2026-12-04）：
 *   set <顏色> viper as <名稱>，或 set viper <第幾條> as <名稱>（依當時身上的排序，
 *   沒寫數字就是第一條）；名稱寫 none 取消。名稱記在主人身上（rainner/snake_name/<顏色>），
 *   登入重建時照樣套上。取名後所有訊息都顯示 白蛇「名稱」；ID 只有 <顏色> viper 與 viper。
 *   look 敘述一律帶命名指令提示；取了名字再多一行取消名字的提示（使用者指示，2026-12-04）。
 *   名稱規則同白甌繡袋題名：最多 6 個中文字（12 格），不可換行、顏色碼、$ % |，只限 Big5 的字。
 */
#include <ansi.h>
#include <armor.h>
#include <daemon.h>

#define MAX_SPOTS 120
#define LABEL_MAX_WIDTH 12

private string owner_id, color;
private int destructing;

void apply_name(object owner);

// 顏色 : ({ 中文名, 英文名, 部位, 滿級能力 })
// 青蛇的 spell / magic_ability 是咒術技巧 / 法術技巧的額外附加（query_ability）。
private mapping snake_data = ([
    "white":  ({ "白蛇", "white viper",  "waist_eq",
        ([ "con":5, "armor":25, "wittiness":25, "armor_vs_ice":100 ]) }),
    "black":  ({ "黑蛇", "black viper",  "leg_eq",
        ([ "dex":5, "intimidate":30, "attack":50, "awarness":100 ]) }),
    "green":  ({ "青蛇", "green viper",  "head_eq",
        ([ "spi":5, "spell":20, "magic_ability":20, "armor_vs_wind":100 ]) }),
    "red":    ({ "赤蛇", "red viper",    "hand_eq",
        ([ "str":5, "damage":20, "intimidate":30, "armor_vs_fire":100 ]) }),
    "yellow": ({ "黃蛇", "yellow viper", "neck_eq",
        ([ "cps":5, "move":50, "defense":50, "armor_vs_lightning":100 ]) }),
]);

void create() {
    seteuid(getuid());
    set_name("小蛇", ({ "viper" }));
    set_weight(0);
    setup();
    set("unit", "條");
    set("value", 0);
    set("no_drop", "你的小蛇緊緊纏在你身上，不肯離開。\n");
}

// drop 時：小蛇被放到地上，又自己爬回主人身上（使用者定案，2026-11-05）。
// 由 cmds/std/drop.c 與 daemon/misc/heat_commands.c 的 drop 呼叫。
int crawl_back(object me) {
    message_vision("$N將" + name() + "放到地上﹐" + name() + "扭了扭身子﹐又自己爬回$N身上。\n", me);
    return 1;
}

int query_spots() {
    object owner = environment();
    int exp, n;
    if (!owner || !color) return 0;
    exp = owner->query("rainner/snake/" + color);
    // 斑點 n 需要累計經驗 n^2 x 10。
    while (n < MAX_SPOTS && (n + 1) * (n + 1) * 10 <= exp) n++;
    return n;
}

// 依目前斑點重算能力；若正在穿戴，先脫下再穿上讓新數值生效。
void refresh() {
    mapping full, now = ([]);
    string key, part;
    int spots, worn;

    if (!color) return;
    apply_name(environment());
    part = snake_data[color][2];
    full = snake_data[color][3];
    spots = query_spots();
    foreach (key in keys(full)) now[key] = full[key] * spots / MAX_SPOTS;

    worn = query("equipped") != 0;
    if (worn) { destructing = 1; this_object()->unequip(); destructing = 0; }
    set("apply_armor/" + part, now);
    if (worn) this_object()->wear();
}

// look 敘述：斑點、餵養提示（長滿就不寫）、命名提示（一律寫）、取消名字提示（取了名才寫）。
void update_long(object owner) {
    int spots = query_spots();
    string id = snake_data[color][1];
    set("long", "一條雨師妾以自己鮮血餵養長大的" + snake_data[color][0]
        + (spots ? "，身上已經有" + chinese_number(spots) + "個斑點" : "，身上還沒有斑點")
        + (spots >= MAX_SPOTS ? "，成長已達極限。\n" : "。\n可以用 feed 指令餵養牠。\n")
        + "可以用 set " + id + " as 名字 指令替牠取名。\n"
        + (objectp(owner) && owner->query("rainner/snake_name/" + color)
            ? "可以用 set " + id + " as none 指令取消牠的名字。\n" : ""));
}

// 依主人身上記的名字設定顯示名稱：白蛇 或 白蛇「名稱」；同時更新 look 敘述。
void apply_name(object owner) {
    string label;
    if (!color) return;
    if (objectp(owner)) label = owner->query("rainner/snake_name/" + color);
    set_name(snake_data[color][0] + (stringp(label) && label != "" ? "「" + label + "」" : ""),
        ({ snake_data[color][1], "viper" }));
    update_long(owner);
}

void set_owner(object owner, string c) {
    owner_id = owner->query("id");
    color = c;
    apply_name(owner);
    set("rainner_snake", color);
    set("wear_as", snake_data[color][2]);
}

string query_color() { return color; }
string query_base_name() { return color ? snake_data[color][0] : "小蛇"; }

void init() {
    add_action("do_name", "set");
}

// 命名指令只由主人身上的第一條小蛇處理，其他小蛇直接略過，避免重複處理。
int do_name(string arg) {
    object me = this_player(), ob, *snakes;
    string item, label, c, ch;
    int n = 1, width = 0;

    if (!arg || environment() != me || me->query("id") != owner_id) return 0;
    snakes = filter_array(all_inventory(me),
        (: $1->query("rainner_snake") && $1->query_owner_id() == $2 :), owner_id);
    if (!sizeof(snakes) || snakes[0] != this_object()) return 0;

    if (sscanf(arg, "%s as %s", item, label) != 2) {
        if (sscanf(arg, "%s as", item) == 1 && (item == "viper" || sscanf(item, "viper %d", n) == 1
        ||  sscanf(item, "%s viper", c) == 1))
            return notify_fail("指令格式 : set <顏色> viper as <名稱>  或  set viper <第幾條> as <名稱>\n");
        return 0;
    }

    if (item == "viper" || sscanf(item, "viper %d", n) == 1) {
        if (n < 1 || n > sizeof(snakes))
            return notify_fail("你身上沒有那麼多條小蛇。\n");
        ob = snakes[n - 1];
    } else if (sscanf(item, "%s viper", c) == 1) {
        if (undefinedp(snake_data[c])) return 0;
        foreach (object o in snakes)
            if (o->query("rainner_snake") == c) { ob = o; break; }
        if (!ob) return notify_fail("你身上沒有" + snake_data[c][0] + "。\n");
    } else return 0;

    c = ob->query_color();
    if (label == "none") {
        if (!me->query("rainner/snake_name/" + c))
            return notify_fail(ob->query_base_name() + "本來就沒有名字。\n");
        me->delete("rainner/snake_name/" + c);
        ob->apply_name(me);
        write("你不再叫" + ob->query_base_name() + "的名字了。\n");
        return 1;
    }

    // 名稱只能是一行乾淨的文字：不可換行，不可夾帶顏色碼與控制字元，頭尾不留空白。
    if (label[0] == ' ' || label[<1] == ' ')
        return notify_fail("名字的頭尾不能留空白。\n");
    foreach (ch in explode(label, "")) {
        if (strlen(ch) == 1 && (ch[0] < ' ' || ch[0] == 127 || ch == "$" || ch == "%" || ch == "|"))
            return notify_fail("名字不能換行，也不能夾帶顏色碼或特殊字元。\n");
        width += (strlen(ch) > 1) ? 2 : 1;
    }
    if (width > LABEL_MAX_WIDTH)
        return notify_fail("名字太長了﹐最多六個中文字。\n");
    if (!BIG5_D->valid_text(label))
        return notify_fail("名字裡有些字太罕見了﹐請換成常用的字。\n");

    me->set("rainner/snake_name/" + c, label);
    ob->apply_name(me);
    write("你替" + ob->query_base_name() + "取名叫「" + label + "」。\n");
    return 1;
}

string query_owner_id() { return owner_id; }

// 只能待在主人身上。
varargs int move(mixed dest, int silently) {
    if (stringp(dest)) dest = find_object(dest);
    if (!objectp(dest) || !owner_id || dest->query("id") != owner_id || !userp(dest))
        return notify_fail(name() + "緊緊纏在主人身上，不肯離開。\n");
    return ::move(dest, silently);
}

varargs int wear(string on_part) {
    object owner = environment();
    int ok;
    if (!owner || owner->query("id") != owner_id)
        return notify_fail(name() + "只認得自己的主人。\n");
    if (!query("apply_armor")) refresh();
    ok = ::wear(on_part);
    if (ok) owner->set("rainner/worn/" + color, 1);
    return ok;
}

int unequip() {
    object owner = environment();
    int ok = ::unequip();
    // 登出或物件銷毀時會自動脫下，這時不要記成「主人脫下了」。
    if (ok && !destructing && owner && owner->query("id") == owner_id)
        owner->set("rainner/worn/" + color, 0);
    return ok;
}

void remove(string euid) {
    destructing = 1;
    ::remove(euid);
}
