#!/usr/bin/env python3
"""產生 help map 的區域相對位置圖（比照網頁地圖的方格）。

畫布以「格」為單位：一格 = 兩個半形寬（中文字、框線字都佔一格；zMUD 與網頁版都這樣顯示）。
方塊寬 5 格、高 3 行；欄距 6 格、列距 5 行。四個字的區域名，方塊往空的一側加寬一格。
用法：python3 tools/build_help_map.py   → 重新產生 docs/help/map.txt
新增或改接區域時，改下面的 box()／連線，再重跑一次。
"""
PX, PY = 6, 5
COL0, ROW0 = -2, -4
W, H = 40, 80
cv = [['  '] * W for _ in range(H)]
B = {}


def cx(c): return (c - COL0) * PX
def ry(r): return (r - ROW0) * PY


def put(x, y, g):
    cv[y][x] = g


def box(key, c, r, name, span=1, grow=0):
    """grow: -1 往左加寬一格、1 往右加寬一格。"""
    left = cx(c) + (grow if grow < 0 else 0)
    right = cx(c) + 4 + (span - 1) * PX + (grow if grow > 0 else 0)
    top = ry(r)
    B[key] = dict(l=left, r=right, t=top, b=top + 2)
    put(left, top, '╭'); put(right, top, '╮')
    put(left, top + 2, '╰'); put(right, top + 2, '╯')
    for x in range(left + 1, right):
        put(x, top, '─'); put(x, top + 2, '─')
    put(left, top + 1, '│'); put(right, top + 1, '│')
    inner = (right - left - 1) * 2          # 半形寬
    pad = inner - len(name) * 2
    label = ' ' * (pad // 2) + name + ' ' * (pad - pad // 2)
    put(left + 1, top + 1, label)
    for x in range(left + 2, right):
        put(x, top + 1, '')


def center(k, c=None):
    if c is not None:
        return cx(c) + 2
    return (B[k]['l'] + B[k]['r']) // 2


def mid(k):
    return B[k]['t'] + 1


# 連線只用橫線、直線與轉角：先記下每一格往哪些方向接，最後再換成框線字。
LINK = {}
GLYPH = {
    frozenset('LR'): '─', frozenset('UD'): '│',
    frozenset('DR'): '┌', frozenset('DL'): '┐', frozenset('UR'): '└', frozenset('UL'): '┘',
    frozenset('UDR'): '├', frozenset('UDL'): '┤', frozenset('DLR'): '┬', frozenset('ULR'): '┴',
    frozenset('UDLR'): '┼', frozenset('L'): '─', frozenset('R'): '─', frozenset('U'): '│', frozenset('D'): '│',
}


def path(*pts):
    """依序經過各點（只能水平或垂直走），首尾兩點是緊貼方塊邊的那一格。"""
    for (x1, y1), (x2, y2) in zip(pts, pts[1:]):
        dx = (x2 > x1) - (x2 < x1)
        dy = (y2 > y1) - (y2 < y1)
        assert dx == 0 or dy == 0
        x, y = x1, y1
        while (x, y) != (x2, y2):
            a = 'R' if dx > 0 else 'L' if dx < 0 else 'D' if dy > 0 else 'U'
            b = {'R': 'L', 'L': 'R', 'D': 'U', 'U': 'D'}[a]
            LINK.setdefault((x, y), set()).add(a)
            x, y = x + dx, y + dy
            LINK.setdefault((x, y), set()).add(b)
    # 首尾接到方塊：補上朝方塊那一側的方向
    for (x, y) in (pts[0], pts[-1]):
        for d, (ax, ay) in {'L': (-1, 0), 'R': (1, 0), 'U': (0, -1), 'D': (0, 1)}.items():
            if cv[y + ay][x + ax] in ('│', '─', '╭', '╮', '╰', '╯') or cv[y + ay][x + ax] == '' or \
               (cv[y + ay][x + ax] not in ('  ',) and (x + ax, y + ay) not in LINK and len(cv[y + ay][x + ax]) > 1):
                LINK.setdefault((x, y), set()).add(d)


def v(a, b, x=None):
    """a 在上、b 在下，直線（可拉長）。"""
    x = center(a) if x is None else x
    path((x, B[a]['b'] + 1), (x, B[b]['t'] - 1))


def h(a, b):
    """a 在左、b 在右，橫線接在方塊中間那一行。"""
    y = mid(a)
    path((B[a]['r'] + 1, y), (B[b]['l'] - 1, y))


def text(x, y, s):
    put(x, y, s)
    n = sum(2 if ord(ch) > 127 else 1 for ch in s)
    for k in range(1, (n + 1) // 2):
        put(x + k, y, '')

# ---------- 羿水北岸 ----------
box('孟家莊', 1, -4, '孟家莊')
box('青邪宮', -1, -3, '青邪宮')
box('風城', 1, -3, '風城')
box('天山', 2, -3, '天山')
box('太乙觀', -2, -2, '太乙觀')
box('野羊山', 0, -2, '野羊山')
box('水月村', 1, -2, '水月村')
box('亂葬崗', -1, -1, '亂葬崗')
box('李家村', 2, -1, '李家村')
box('雪亭鎮', 0, 0, '雪亭鎮', span=2)
box('雪吟莊', 2, 0, '雪吟莊')
box('振武軍營', -1, 1, '振武軍營', grow=-1)
box('老松林', 1, 1, '老松林')
box('康平村', 2, 1, '康平村')
box('五堂鎮', -1, 2, '五堂鎮')
box('百花村', 2, 2, '百花村')
box('黑風山寨', 3, 2, '黑風山寨', grow=1)
box('喬陰東郊', 2, 3, '喬陰東郊', grow=1)
box('喬陰縣', 1, 4, '喬陰縣')

v('孟家莊', '風城')
h('風城', '天山')
v('風城', '水月村')
v('野羊山', '雪亭鎮')
v('水月村', '雪亭鎮')
h('雪亭鎮', '雪吟莊')
h('老松林', '康平村')
v('振武軍營', '五堂鎮', x=center('五堂鎮'))
v('老松林', '喬陰縣')

# 太乙觀往東北是青邪宮：往上再往右
x = center('太乙觀')
path((x, B['太乙觀']['t'] - 1), (x, mid('青邪宮')), (B['青邪宮']['l'] - 1, mid('青邪宮')))
# 太乙觀往東南是亂葬崗：往右再往下
x = center('亂葬崗')
path((B['太乙觀']['r'] + 1, mid('太乙觀')), (x, mid('太乙觀')), (x, B['亂葬崗']['t'] - 1))
# 亂葬崗往東南是雪亭鎮：往下再往右
x = center('亂葬崗')
path((x, B['亂葬崗']['b'] + 1), (x, mid('雪亭鎮')), (B['雪亭鎮']['l'] - 1, mid('雪亭鎮')))
# 雪亭鎮往東北是李家村：從往雪吟莊的線分岔往上
x = B['雪吟莊']['l'] - 1
path((x, mid('雪亭鎮')), (x, mid('李家村')), (B['李家村']['l'] - 1, mid('李家村')))
# 雪亭鎮往西南是振武軍營：往下再往左
x = B['雪亭鎮']['l'] + 1
path((x, B['雪亭鎮']['b'] + 1), (x, mid('振武軍營')), (B['振武軍營']['r'] + 1, mid('振武軍營')))
# 雪亭鎮往東南是老松林
path((center('老松林'), B['雪亭鎮']['b'] + 1), (center('老松林'), B['老松林']['t'] - 1))
# 老松林往東南是百花村：從往康平村的線分岔往下
x = B['康平村']['l'] - 1
path((x, mid('老松林')), (x, mid('百花村')), (B['百花村']['l'] - 1, mid('百花村')))
# 五堂鎮往東南是喬陰縣：往右、往下、再往右
x = B['五堂鎮']['r'] + 3
path((B['五堂鎮']['r'] + 1, mid('五堂鎮')), (x, mid('五堂鎮')), (x, mid('喬陰縣')), (B['喬陰縣']['l'] - 1, mid('喬陰縣')))
# 喬陰縣往東北是喬陰東郊、再往東北是黑風山寨：往右再往上
x = center(None, 2)
path((B['喬陰縣']['r'] + 1, mid('喬陰縣')), (x, mid('喬陰縣')), (x, B['喬陰東郊']['b'] + 1))
x = center(None, 3)
path((B['喬陰東郊']['r'] + 1, mid('喬陰東郊')), (x, mid('喬陰東郊')), (x, B['黑風山寨']['b'] + 1))

# ---------- 羿水與渡船 ----------
RIV = ry(5) + 2
for x in range(0, 35):
    put(x, RIV, '～')
text(cx(-1) - 4, RIV, ' 羿  水 ')

# ---------- 羿水南岸 ----------
box('冷梅莊', 0, 6, '冷梅莊')
box('寶蓮寺', 2, 6, '寶蓮寺')
box('密林', 3, 6, '密林')
box('紫煙鎮', -1, 7, '紫煙鎮')
box('水嵐縣', 0, 7, '水嵐縣', span=3)
box('武威軍營', 1, 8, '武威軍營', grow=1)
box('步玄派', 3, 8, '步玄派')

v('冷梅莊', '水嵐縣', x=center('冷梅莊'))
v('寶蓮寺', '水嵐縣', x=center('寶蓮寺'))
h('紫煙鎮', '水嵐縣')
v('水嵐縣', '武威軍營', x=center(None, 1))
# 水嵐縣往東北是密林、往東南是步玄派：往右再分上下
x = center('密林')
path((B['水嵐縣']['r'] + 1, mid('水嵐縣')), (x, mid('水嵐縣')), (x, B['密林']['b'] + 1))
path((x, mid('水嵐縣')), (x, B['步玄派']['t'] - 1))

# 渡船：五堂鎮 ～ 紫煙鎮（虛線）
fx = center('五堂鎮')
for y in range(B['五堂鎮']['b'] + 1, B['紫煙鎮']['t']):
    if y != RIV:
        put(fx, y, '：')
text(fx + 1, RIV - 1, '渡船')

for (x, y), ds in LINK.items():
    if cv[y][x] in ('  ',):
        cv[y][x] = GLYPH[frozenset(ds)]

MAP = [''.join(row).rstrip() for row in cv[:B['步玄派']['b'] + 1]]

HEAD = """【區域相對位置圖】

  這張圖只標出各區域大致的相對位置與往來方向，不代表實際距離；有些線拉長了，
  只是為了排得下。圖上的線照出口的方向畫，例如雪亭鎮往西北走就到亂葬崗。
  區域裡的路，還得靠你自己走一趟。
"""

TAIL = """
  ─ │        走路可以到的相鄰區域
  ：           搭船往來

◎ 交通
  五堂鎮河邊有渡船過羿水，往返紫煙鎮的渡口。
  五堂鎮口有人力車，往返青邪宮的青邪廣場。

◎ 區域裡的地方
  老松林：往深處走是迷霧森林。
  風城：將軍府內院的北邊是八寶樓。
  喬陰東郊：白雲觀在這一帶。
  黑風山寨：包括黑森林、黑風山、黑風寨。
  密林：水嵐縣東郊的密林深處，有賊人盤據。

相關：help movement、help world
"""

if __name__ == '__main__':
    import os, sys
    out = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                       'source', 'upstream', 'mudlib', 'docs', 'help', 'map.txt')
    body = HEAD + '\n' + '\n'.join(MAP) + '\n' + TAIL
    if '--print' in sys.argv:
        print(body, end='')
    else:
        open(out, 'w', encoding='utf-8').write(body)
        print('寫入', out)
