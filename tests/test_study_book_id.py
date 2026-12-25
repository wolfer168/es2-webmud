"""可以研讀（study）的東西都要有 book 這個 ID（CLAUDE.md「ID 要列齊、不加外來字」）。"""
from pathlib import Path
import re

MUD = Path(__file__).resolve().parents[1] / 'source' / 'upstream' / 'mudlib'


def test_study_items_answer_to_book():
    files = [f for f in MUD.rglob('*.c') if re.search(r'^inherit F_STUDY;', f.read_text(encoding='utf-8', errors='replace'), re.M)]
    assert len(files) > 25
    bad = [str(f.relative_to(MUD)) for f in files if '"book"' not in f.read_text(encoding='utf-8')]
    assert not bad, bad
