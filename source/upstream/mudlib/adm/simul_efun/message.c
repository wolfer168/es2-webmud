/*---
description: 這裡定義了訊息相關的模組函數。
author: Annihilator <taedlar@gmail.com>
---*/

// Write vision message to first-person, second-person and third-person.
// 動作訊息一律整行送出，由玩家的視窗自己換行（使用者決定，2026-12-21）：
// 原本在 70 格處用 cjk_wrap 硬切，常把一個詞拆成兩行（例如「走／了進去」）。
// nowrap 參數保留只是為了相容舊的呼叫（傳 1 的地方不必改），已不影響結果。
varargs void message_vision (string msg, object me, object you, int nowrap) {
    string my_gender, your_gender, my_name, your_name;
    string str1, str2, str3;
    int width;

    if (! me)
        return;
    width = 0; // 不自動切行，見上方說明
    my_name= me->name();
    my_gender = me->query("gender");
    str1 = replace_string (msg,  "$P", gender_self(my_gender));
    str1 = replace_string (str1, "$N", gender_self(my_gender));
    if (you) {
        if (you != me) {
            your_name= you->name();
            your_gender= you->query ("gender");
            str2 = replace_string (msg,  "$P", gender_pronoun(my_gender));
            str2 = replace_string (str2, "$p", gender_self(your_gender));
            str2 = replace_string (str2, "$N", my_name);
            str2 = replace_string (str2, "$n", gender_self(your_gender));
            message("vision", cjk_wrap (str2, width, -1), you); // second-person
            str1 = replace_string (str1, "$p", gender_pronoun(your_gender));
            str1 = replace_string (str1, "$n", your_name);
        } else {
            str1 = replace_string (str1, "$p", gender_self(my_gender) + "自己");
            str1 = replace_string (str1, "$n", gender_self(my_gender) + "自己");
        }
    }
    message ("vision", cjk_wrap (str1, width, -1), me); // first-person

    if (environment(me)) {
        str3 = replace_string (msg,  "$P", my_name);
        str3 = replace_string (str3, "$N", my_name);
        if( you ) {
            if( you != me ) {
                str3 = replace_string (str3, "$p", your_name);
                str3 = replace_string (str3, "$n", your_name);
            } else {
                str3 = replace_string (str3, "$p",
                        gender_pronoun (my_gender) + "自己");
                str3 = replace_string (str3, "$n",
                        gender_pronoun (my_gender) + "自己");
            }
        }
        message ("vision", cjk_wrap (str3, width, -1),  environment(me), ({ me, you }) ); // third-person
    }
}

void tell_object (object ob, string str) {
    if( ob ) message("tell_object", str, ob);
}

varargs void tell_room (mixed ob, string str, object *exclude) {
    if( ob ) message("tell_room", str, ob, exclude);
}

void shout (string str) {
    message("shout", str, users(), this_player());
}

void write (string str) {
    if( this_player() )		 message("write", str, this_player());
    else if( previous_object() ) message("write", str, previous_object());
    else			 efun::write(str);
}

varargs void say (string str, mixed exclude) {
    if( living(previous_object()) )
        message("say", str, environment(previous_object()), previous_object());
    else if( this_player() )
        message("say", str, environment(this_player()), this_player());
}
