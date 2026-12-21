from pathlib import Path

MUD = Path(__file__).resolve().parents[1] / 'source' / 'upstream' / 'mudlib'


def read(p):
    return (MUD / p).read_text(encoding='utf-8')


def test_arbao_gives_comb_mark_only_when_comb_received():
    # 阿寶：沒有 arbaomanto 的人都討吃的；梳子確定到玩家手上才給標記（使用者定案，2026-12-21）。
    s = read('d/snow/npc/child.c')
    assert '#define COMB_MARK "arbaomanto"' in s
    assert 'hungry' not in s
    body = s[s.index('private void give_comb'):s.index('private void exchange')]
    assert body.index('command("give comb to "') < body.index('player->set_temp(COMB_MARK, 1)')
    assert 'environment(comb) == player' in body


def test_gammer_needs_comb_mark_and_gives_coin_mark():
    s = read('d/snow/npc/gammer.c')
    assert 'coin_given' not in s
    acc = s[s.index('int accept_object('):]
    assert acc.index('query_temp(COMB_MARK)') < acc.index('我的梳子')
    give = s[s.index('private void give_coin'):s.index('void relay_say')]
    assert 'who->set_temp(COIN_MARK, 1)' in give
    assert '#define COIN_MARK "gammercoin"' in s


def test_coin_takers_need_coin_mark_and_clear_it():
    for p in ('d/graveyard/npc/wu_changuei.c', 'd/goat/npc/li_fong_hwa.c', 'd/qiaoyin/npc/crone.c'):
        s = read(p)
        acc = s[s.index('int accept_object('):]
        acc = acc[:acc.index('\n}\n')]
        assert 'who->query_temp("gammercoin")' in acc, p
        assert 'who->delete_temp("gammercoin")' in acc, p


def test_quest_npcs_cannot_be_slaved():
    for p in ('d/snow/npc/child.c', 'd/snow/npc/gammer.c', 'd/qiaoyin/npc/crone.c',
              'd/graveyard/npc/wu_changuei.c', 'd/goat/npc/li_fong_hwa.c'):
        assert 'set("no_slave", 1);' in read(p), p
    s = read('daemon/skill/mao-shan_mysticism.c')
    body = s[s.index('int check_slave('):s.index('void vanish_puppet')]
    assert 'target->query("no_slave")' in body


def test_gammer_comb_given_mark():
    # 交過梳子的人有 gammercomb，同一次上線再交只說「人老了」（使用者定案，2026-12-21）。
    s = read('d/snow/npc/gammer.c')
    assert '#define GAVE_MARK "gammercomb"' in s
    acc = s[s.index('int accept_object('):]
    assert acc.index('query_temp(GAVE_MARK)') < acc.index('set_temp(GAVE_MARK, 1)') < acc.index('ask_join')
