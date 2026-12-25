"""NPC 裝備照區域擺放、搬走的檔案沒有人還寫舊路徑（docs/NPC_ITEM_PLACEMENT.md）。"""
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
sys.path.insert(0, str(Path(__file__).resolve().parent))
from check_item_placement import problems
from placement import MOVED, resolve


def test_items_follow_placement_rule():
    stale, misplaced = problems()
    assert not stale, '\n'.join(stale)
    assert not misplaced, '\n'.join(misplaced)


def test_moved_paths_reach_existing_files():
    missing = [old for old in MOVED if not resolve(old).exists()]
    assert not missing, missing
