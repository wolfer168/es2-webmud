import re
from pathlib import Path

SRC = (Path(__file__).resolve().parents[1]
       / "source/upstream/mudlib/cmds/std/meditation.c").read_text(encoding="utf-8")


def _thoughts():
    block = re.search(r"THOUGHTS = \(\{(.*?)\}\);", SRC, re.S).group(1)
    return re.findall(r'"([^"]+)"', block)


def test_monk_only_and_not_in_combat():
    assert 'query_class() != "monk"' in SRC
    assert "is_fighting()" in SRC


def test_recovers_sen_only():
    # 使用者定案（2026-12-25）：只回神，不回精、氣
    assert 'private string *STATS = ({ "sen" });' in SRC
    assert "supplement_stat(st, a)" in SRC
    assert "heal_stat(st, a / 2" in SRC


def test_ten_thoughts_and_nine_then_ten():
    t = _thoughts()
    assert len(t) == 10
    assert t[8] == "一呼一吸﹐再細一些…"
    assert t[9] == "一呼一吸﹐再慢一些…"
    assert "({ 0, 1, 2, 3, 4, 5, 6, 7, 8 })" in SRC   # 第 10 句不進牌堆
    assert 'if( t == 8 ) me->set_temp(TEMP "/after9", 1);' in SRC


def test_start_and_end_messages():
    for msg in ("盤腿而坐﹐低誦一聲佛號", "收功起身﹐眼中神光湛然",
                "緩緩收攝氣息﹐睜開眼睛站了起來", "正自冥思﹐忽遭襲擊只得倉促迎敵"):
        assert msg in SRC


def test_stops_when_it_cannot_recover():
    # 2026-12-28 修正：飲水歸零會一直卡在打坐裡
    assert "string blocked_msg(object me)" in SRC
    assert "if( msg = blocked_msg(me) ) {" in SRC
    for msg in ("MSG_THIRSTY", "MSG_HUNGRY", "MSG_HEAVY"):
        assert f"return {msg};" in SRC
