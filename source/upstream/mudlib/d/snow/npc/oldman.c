/*---
description: 雪亭鎮的一位黑衣老人。
author: Annihilator <taedlar@gmail.com>
---*/
#include <npc.h>

inherit F_ROGUE;
inherit F_BANDIT;   // 土匪檔：殺死的軍人得到戰場功勳（使用者指示，2026-12-17）
#include "/d/sanyan/npc/star_quest.h"

private void
create()
{
  set_name("黑衣老人", ({ "old man", "man" }) );
  set_race("human");
  set_class("commoner");
  set_level(7);
  set_skill("sword", 25);
  set_skill("parry", 15);
  set_skill("dodge", 20);
  set_skill("dagger", 40);
  set_skill("stealing", 35);
  set_stat_notify("gin", 40);
  set_stat_notify("kee", 40);

  set("age", 65);
  set("no_slave", 1);   // 星光指環任務人物，茅山通靈之術附不上（CLAUDE.md）
  set("long",
	"一個身穿黑衣的老人﹐雖然年紀很大了﹐卻臉色紅潤﹐眼睛炯炯有神。\n");
  set("pursuer", 1);

  set_power("B");
  set("attitude", "peaceful");   // 不主動攻擊（土匪檔預設主動攻擊）
  setup();
  carry_object("/obj/area/obj/cloth")->wear();
  carry_object("/obj/area/obj/shortsword")->wield();
}

int
notify_stat (mapping flag)
{
  object ob;

  if (is_killing())
    {
      command("say ...");
      return ::notify_stat();
    }

  command("halt");
  do_chat("黑衣老人哈哈大笑﹐說道﹕年輕人﹐你的武藝不錯﹐小老兒服了你啦﹗\n");
  if (ob = query_temp("last_attacked_target"))
    command("steal something from " + ob->query("id"));

  return 1;
}


// ------------------------------------------------------------------
// 星光指環（岩心）任務的第一站（/d/sanyan/npc/star_quest.h）：只認雪亭鎮鄉校這位（五堂鎮廟前院也放了一位，不接話）。
// 玩家走進鄉校、還沒開始這條任務，過 1 tick 他自己開口（每次上線一次）；之後說「女娃」「女兒」會再說一遍。
// 收到舊銀髮簪換濁魚珠（es2tips〈旱魃簪 濁魚珠〉）。台詞都是舊站原句。
// ------------------------------------------------------------------
#define ZHUOYU "/d/snow/npc/obj/zhuoyu_ring"

int sq_home() { return environment() && base_name(environment()) == "/d/snow/court"; }

mixed *sq_story()
{
  return ({
    ({ "act", "忽然開口說道﹕現在的女孩子真是越來越任性了 ...", 1 }),
    ({ "act", "生氣的說﹕我家的那個女娃子聽說我幫她找了人家﹐竟然跑掉了。", 1 }),
    ({ "act", "繼續說﹕我看都是那個穿白衣服的賤人出的主意。", 1 }),
    ({ "cyn", "$N氣得說不出話來 ...", 0 }),
  });
}

void sq_greet(object me)
{
  if( !sq_here(me) || sq_step(me) || objectp(sq_talking) || is_fighting() ) return;
  sq_set(me, 1);
  sq_start(me, sq_story());
}

void init()
{
  object me = this_player();

  ::init();
  if( sq_home() && userp(me) && !sq_step(me) && !me->query_temp("sanyan_star/greeted") ) {
    me->set_temp("sanyan_star/greeted", 1);
    call_out("sq_greet", 2, me);
  }
}

void relay_say(object who, string msg)
{
  if( sq_home() && !is_fighting() ) sq_try(who, msg, SQ_WORDS, 0, 1, sq_story());
}

int accept_object(object who, object ob)
{
  if( !userp(who) || !ob->query("sanyan_hairpin") || !sq_home() ) return 0;
  if( sq_busy(who) ) return notify_fail(name() + "正忙著﹐沒空理你。\n");
  call_out("sq_take", 1, ob);
  sq_start(who, ({
    ({ "cyn", "$N接過舊銀髮簪﹐聽$n說完事情的由來﹐嘆了口氣。", 1 }),
    ({ "act", "說道﹕罷了罷了﹐女兒大了留不住啊。", 1 }),
    ({ "act", "又說道﹕這想來是他們的定情之物﹐就由我來交給她吧 ...", 1 }),
    ({ "act", "繼續說道﹕這枚戒指是我以前在羿水河邊撿到的﹐就送給你吧。", 0 }),
    ({ "call", "sq_give_ring", 0 }),
  }));
  return 1;
}

void sq_take(object ob)
{
  if( objectp(ob) && environment(ob) == this_object() ) destruct(ob);
}

void sq_give_ring(object me)
{
  object ring = new(ZHUOYU);

  if( objectp(me) && environment(me) == environment() ) {
    message_vision(CYN "$N交給$n一枚濁魚珠。\n" NOR, this_object(), me);
    if( ring->move(me) ) return;
  }
  ring->move(environment());
}
