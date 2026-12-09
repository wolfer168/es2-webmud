/*---
description: 定義寺廟房間(復活點)相關功能。
author: Annihilator <taedlar@gmail.com>
---*/
#include <ansi.h>

inherit ROOM;

// 原本是空的，蓋掉了 ROOM 的 setup()：房間沒有設定 euid，也不會重置，
// 房間裡的 NPC（例如寶蓮寺住持）生不出來。改為沿用 ROOM 的 setup()（2026-12-05）。
void setup() {
  ::setup();
}

void init() {
  add_action ("do_enter", "enter");
}

string extra_room_desc() {
  if (this_player() && (wizardp(this_player()) || this_player()->query("life_form") == "ghost"))
    return HIR "    你看見地面上有一個紅色的漩渦(swirl)在不斷旋轉 ...\n" NOR;
  return ::extra_room_desc();
}

int do_enter (string arg) {
  if (!this_player() || this_player()->query("life_form") != "ghost") {
    write ("你走進漩渦的中央，但甚麼事都沒有發生。\n");
    return 1;
  }

  write (HIW "\n你覺得一陣暈眩 ...\n\n" NOR);
  /* 幫眾還陽：昏倒之前先把信物整理成剛好一個，沒有就補一個（使用者指示，2026-12-09）。 */
  "/daemon/misc/clan_d"->ensure_symbol(this_player());
  if( !CHAR_D->make_living_faint (this_player()) )
    CHAR_D->make_living (this_player());   /* 舊版 chard 沒有此函式時的保險 */
  return 1;
}

varargs int do_look (object me, string arg) {
  if (arg == "swirl" || arg == "漩渦") {
    if (!wizardp(me) && me->query("life_form")!="ghost")
      return ::do_look (me, arg);
    write ("這個漩渦散發著詭異的紅光，你不確定是否應該鼓起勇氣走進去(enter) ...\n");
    return 1;
  }

  return ::do_look(me, arg);
}

