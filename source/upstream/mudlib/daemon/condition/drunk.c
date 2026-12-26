

inherit CONDITION;

private void create()
{
    seteuid(getuid());
    DAEMON_D->register_condition_daemon("drunk");
}

// 白象寺、寶蓮寺弟子：醉意過半（第三階段）。在判定各階段之前先記下醉意。
// 寶蓮寺、天月庵比照白象寺禁酒（使用者定案，2026-12-26，docs/martial_arts/寶蓮寺_門派設計.md、天月庵_門派設計.md）。
private int wele_level;

private int temperance_faction(object me)
{
    return member_array(me->query("custom_faction"), ({ "bonze.wele", "bonze.kind", "bonze.moon" })) >= 0;
}

private int wele_poisoned(object me, int drunk_cap)
{
    return temperance_faction(me) && wele_level >= drunk_cap / 2;
}

void condition_update(object me, string cnd, mixed cnd_data)
{
    object *inv, ob, target;
    int drunk_cap;

    if( !intp(cnd_data) || cnd_data < 1 || !living(me) ) {
        me->delete_condition(cnd);
        return;
    }

    drunk_cap = me->query_attr("spi", 1) * me->query_stat_maximum("water") / 100;
    drunk_cap += me->query_skill("force");
    wele_level = cnd_data;

    if( cnd_data >= drunk_cap ) {
        me->unconcious(" <爛醉如泥>");
        cnd_data = 0;
    } else if( cnd_data >= drunk_cap / 2 ) {
        switch(random(5)) {
        case 0:
            message_vision("$N醉得一蹋糊塗，「哇」地一聲吐了一地都是，噁 ...\n", me);
            me->consume_stat("food", cnd_data + random(cnd_data));
            cnd_data -= random(cnd_data);
            break;
        case 1:
            message_vision("$N醉得糊裡糊塗，將身上東西一件件脫了下來！\n", me);
            inv = all_inventory(me);
            inv->unequip();
            break;
        case 2:
            if( (ob = present("coin_money", me))
            ||	(ob = present("silver_money", me))
            ||	(ob = present("gold_money", me))
            ||	(ob = present("sycee_money", me))      // 金元寶也算（使用者指示，2026-11-07）
            ||	(ob = present("nugget_money", me)) ) {
                message_vision("$N醉得亂七八糟，將身上銀兩銅錢「嘩啦」一聲撒了滿地！\n", me);
                ob->move(environment(me));
                break;
            }
        case 3:
            me->unconcious(" <爛醉如泥>");
            cnd_data = 0;
            break;
        default:
            cnd_data -= 1;
            me->supplement_stat("kee", me->query_attr("con"));
            break;
        }
    } else if( cnd_data > drunk_cap / 4 ) {
        switch(random(5)) {
        case 0:
            message_vision("$N腳下一個不穩，咕咚一聲摔了一交！\n", me);
            me->damage_stat("kee", random(5)+1);
            cnd_data -= 10;
            break;
        case 1:    // Randomly drop something ... :P
            inv = all_inventory(me);
	    // 防止把蛇, 幫派信物等設有no_drop的物件丟掉 -Dragoon
	    // inv[random(sizeof(inv))]->move( environment(me) );
	    target = inv[random(sizeof(inv))];
	    if( !target->query("no_drop") )
		target->move( environment(me) );
            break;
        case 2:
            message_vision("$N醉態可掬，依依呀呀地唱起歌來。\n", me);
            break;
        default:
            cnd_data -= 1;
            me->supplement_stat("kee", me->query_attr("con")/2 );
            break;
        }
    } else if( cnd_data > drunk_cap / 8 ) {
        switch(random(10)) {
        case 0:
            message_vision("$N滿臉通紅，「呃」地一聲打了個嗝。\n", me);
            cnd_data -= 3;
            break;
        case 1:
            message_vision("$N酒意上湧，揉了揉眼睛。\n", me);
            break;
        default:
            cnd_data -= 1;
	    // 微醉狀態精氣神狀態值的恢復是平常的三倍。
            me->heal_stat("gin", me->query_attr("dex") / 3 );
            me->heal_stat("kee", me->query_attr("con") / 3 );
            me->heal_stat("sen", me->query_attr("spi") / 3 );
            break;
        }
    }
    else cnd_data -=1;

    // 白象寺弟子喝酒等於喝毒：醉到第三階段（醉意過半）起，每次發作另扣氣 10、形體 1
    // （使用者定案，2026-12-24，docs/martial_arts/白象寺_門派設計.md 第二節）。
    if( objectp(me) && wele_poisoned(me, drunk_cap) ) {
        tell_object(me, "酒氣在你經脈裡亂竄﹐五臟六腑像被火燎過一般。\n");
        me->consume_stat("kee", 10);
        if( objectp(me) ) me->consume_stat("HP", 1);
    }
    if( !objectp(me) ) return;

    me->set_condition(cnd, cnd_data);
}

void apply_drunk(object me, int drunkness)
{
    int drunk, drunk_cap;

    drunk = me->query_condition("drunk") + drunkness;

    // 白象寺、寶蓮寺弟子：每喝一口含酒的東西，重大惡行 +100（使用者定案，2026-12-24、2026-12-26）。
    if( drunkness > 0 && temperance_faction(me) )
        me->gain_score("mortal sin", 100);

    drunk_cap = me->query_attr("spi", 1) * me->query_stat_maximum("water") / 100;
    drunk_cap += me->query_skill("force");

    me->set_condition("drunk", drunk);
    if( drunk >= drunk_cap / 2 )
        tell_object(me, "你已經喝得天旋地轉，搖搖欲墜了，再喝下去定會醉倒。\n");
    else if( drunk >= drunk_cap / 4 )
        tell_object(me, "你已經有七分醉意了，眼睛看出去都是朦朧朧的一片。\n");
    else if( drunk >= drunk_cap / 8 )
        tell_object(me, "你覺得有些醉意了。\n");
}


