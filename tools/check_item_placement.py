#!/usr/bin/env python3
"""檢查 NPC 裝備有沒有放在該放的資料夾（docs/NPC_ITEM_PLACEMENT.md）。

用法：python3 tools/check_item_placement.py
只讀檔，不改任何東西。列出兩種問題，有任何一項就以非 0 結束：
  1. 還寫著舊路徑：程式裡寫的檔案已經搬走（adm/etc/moved_paths）；原處還留著舊檔也算。
     在正式主機上跑，可以找出還沒上線的創作裡要改的路徑。
  2. 放錯位置：custom/armor、custom/weapon、custom/item 的袋子，或某一區 npc/obj/ 裡的裝備，
     照目前用到它的區域應該放在別的資料夾。
"""
from collections import defaultdict
from pathlib import Path
import os
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source/upstream/mudlib'
SUBAREAS = ('lunmay', 'buxuan', 'forest', 'temple')      # 文國縣 d/swaylan 的子區
STRING = re.compile(r'(__DIR__\s*)?"([\w/.\-]+)"')


def strip_comments(text):
    text = re.sub(r'/\*.*?\*/', '', text, flags=re.S)
    return re.sub(r'(?m)(^|\s)//.*$', '', text)


def load_moved():
    moved = {}
    for line in (MUD / 'adm/etc/moved_paths').read_text(encoding='utf-8').splitlines():
        if line.strip() and not line.startswith('#'):
            old, new = line.split()
            moved[old] = new
    return moved


def final_path(path, moved):
    for _ in range(10):
        if path not in moved:
            break
        path = moved[path]
    return path


def area(path):
    """檔案屬於哪一區；不屬於任何區域（舊站 NPC、裝備庫、系統程式）傳回 None。"""
    part = path.strip('/').split('/')
    if part[0] == 'd':
        if part[1] == 'swaylan' and len(part) > 3 and part[2] in SUBAREAS:
            return '/'.join(part[:3])
        return '/'.join(part[:2])
    if part[:2] in (['custom', 'zhenwu'], ['custom', 'home']):
        return '/'.join(part[:2])
    return None


def scan():
    files, refs = set(), []
    for base, _, names in os.walk(MUD):
        for name in names:
            if name.endswith(('.c', '.h')):
                p = Path(base) / name
                rel = '/' + p.relative_to(MUD).as_posix()
                files.add(rel[:-2] if name.endswith('.c') else rel)
                text = strip_comments(p.read_text(encoding='utf-8', errors='replace'))
                for m in STRING.finditer(text):
                    target = os.path.normpath((os.path.dirname(rel) + '/' if m[1] else '') + m[2])
                    refs.append((rel, target[:-2] if target.endswith('.c') else target))
    return files, refs


def problems():
    files, refs = scan()
    moved = load_moved()
    stale = [f'{user} 寫著 {target}，已搬到 {final_path(target, moved)}'
             for user, target in refs if target in moved]
    users = defaultdict(set)
    for user, target in refs:
        if area(user):
            users[target].add(area(user))
    misplaced = []
    for item in sorted(files):
        in_library = (item.startswith(('/custom/armor/', '/custom/weapon/'))
                      or re.fullmatch(r'/custom/item/\w+(?<!_plus)', item))   # 袋子；繡過的 plus 版與符紙留在原處
        in_area = item.startswith('/d/') and '/npc/obj/' in item and not item.startswith('/d/npc/')
        used = users[item]
        if not used or not (in_library or in_area):
            continue
        folder = f'/{next(iter(used))}/npc/obj/' if len(used) == 1 and used != {'d/npc'} else '/d/npc/obj/'
        want = folder + item.rsplit('/', 1)[1]
        if want != item:
            misplaced.append(f'{item} 應該放 {want}（用到的區域：{"、".join(sorted(used))}）')
    return stale, misplaced


def main():
    stale, misplaced = problems()
    print(f'還寫著舊路徑：{len(stale)} 處')
    print(''.join(f'  {s}\n' for s in stale), end='')
    print(f'放錯位置：{len(misplaced)} 件')
    print(''.join(f'  {s}\n' for s in misplaced), end='')
    return 1 if stale or misplaced else 0


if __name__ == '__main__':
    sys.exit(main())
