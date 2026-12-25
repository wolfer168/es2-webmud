/* 武威虎符腰牌 — 累計完成十件軍功差事後，向點兵官領取（docs/AREA_WUWEI.md 任務一）。
 * 綁定領取者（做法同武威軍槍）；只有武威軍營的軍人能繫上。 */
#include <armor.h>

inherit F_WAIST_EQ;

private string owner_id;

void create()
{
    set_name("武威虎符腰牌", ({ "tiger tally", "tally", "belt" }));
    set_weight(800);
    setup_waist_eq();

    if( !clonep() ) {
        set("unit", "條");
        set("value", 0);
        set("long",
            "一條黑皮腰帶，帶扣是半隻銅鑄的虎符，與另外半隻在營中主將手裡合得上，\n"
            "是武威營軍功的憑證。\n");
        set("wear_as", "waist_eq");
        set("apply_armor/waist_eq", ([
            "armor": 10,
            "attack": 10,
            "move": 20,
        ]));
    }
    set("no_drop", "這條虎符腰牌是軍功的憑證﹐不能離身。\n");
    set("no_steal", 1);
    setup();
}

void set_owner(object who) { owner_id = who->query("id"); }
string query_owner_id() { return owner_id; }

string query_autoload() { return owner_id ? owner_id : "1"; }
void autoload(string param) { owner_id = param; }

varargs int move(mixed dest, int silently)
{
    if( stringp(dest) ) dest = find_object(dest);
    if( owner_id && (!objectp(dest) || !userp(dest) || dest->query("id") != owner_id) )
        return notify_fail("這條虎符腰牌是主人的軍功憑證﹐不肯離開。\n");
    return ::move(dest, silently);
}

varargs int wear(string on_part)
{
    object owner = environment();

    if( !owner_id || !owner || owner->query("id") != owner_id )
        return notify_fail("這條腰牌只認得自己的主人。\n");
    if( owner->query("custom_faction") != "soldier.wuwei" )
        return notify_fail("這是武威營軍功的憑證﹐不是武威營的軍人戴不得。\n");
    return ::wear(on_part);
}
