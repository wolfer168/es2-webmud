from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def test_left_hand_holds_only_one_kind_of_weapon():
    # 左手只能裝備一種武器：已有左手劍就不能再裝左手匕首／左手刀（使用者指示，2026-12-04）。
    s = (ROOT / 'source/upstream/mudlib/std/race/humanoid.c').read_text(encoding='utf-8')
    assert 'if( skill[0..9]=="secondhand" ) {' in s
    assert 'used[0..9]=="secondhand" && used != skill' in s
    assert '你的左手已經裝備了' in s and '，無法再裝備' in s
    # 檢查要放在「雙手都沒有空」之前，否則一主一副時看到的是別的訊息。
    assert s.index('你的左手已經裝備了') < s.index('你的雙手都沒有空可以裝備這個武器。')
