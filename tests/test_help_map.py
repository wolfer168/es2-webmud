"""help map 區域相對位置圖：與產生工具一致、寬度、Big5、每個區域都有列到。"""
import re, subprocess, sys, unicodedata
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source/upstream/mudlib'
HELP = MUD / 'docs/help/map.txt'
# 不是玩家走得到的「區域」（交通工具上）
SKIP = {'人力車', '羿水'}


def width(s):
    return sum(2 if unicodedata.east_asian_width(c) in 'WFA' else 1 for c in s)


def test_matches_generator():
    out = subprocess.run([sys.executable, str(ROOT / 'tools/build_help_map.py'), '--print'],
                         capture_output=True, text=True, check=True).stdout
    assert out == HELP.read_text(encoding='utf-8'), '請重跑 python3 tools/build_help_map.py'


def test_width_and_big5():
    for line in HELP.read_text(encoding='utf-8').split('\n'):
        assert width(line) <= 76, line
        line.encode('cp950')


def test_every_area_listed():
    text = HELP.read_text(encoding='utf-8')
    areas = set()
    for f in (MUD / 'd').rglob('*.c'):
        for m in re.finditer(r'"map/area"\s*,\s*"([^"]+)"', f.read_text(encoding='utf-8', errors='ignore')):
            areas.add(m.group(1))
    missing = sorted(a for a in areas - SKIP if a not in text)
    assert not missing, '區域地圖沒列到：%s' % '、'.join(missing)
