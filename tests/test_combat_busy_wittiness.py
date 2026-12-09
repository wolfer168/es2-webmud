from pathlib import Path

ROOT = Path(__file__).resolve().parents[1] / "source/upstream/mudlib"


def test_busy_defender_wittiness_halved():
    s = (ROOT / "feature/char/attack.c").read_text(encoding="utf-8")
    assert "opp->is_busy() || opp->query_forfeited_round()" in s
    assert "wittiness = 0;" in s


def test_heart_beat_tracks_forfeited_round():
    s = (ROOT / "std/char.c").read_text(encoding="utf-8")
    assert "forfeited_round = 1;" in s and "forfeited_round = 0;" in s
