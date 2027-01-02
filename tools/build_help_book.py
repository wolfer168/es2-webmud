#!/usr/bin/env python3
"""把說明排版 PDF 轉成網頁「說明」書本的內頁（設計文件：docs/WEB_HELP_BOOK.md）。

用法：python3 tools/build_help_book.py <排版.pdf> <插圖資料夾> [排版.html]
需要：pip install pymupdf fonttools brotli pillow，系統要有 PDF 用到的字型（文泉驛正黑、DejaVu Sans Mono）。
PDF 第一頁是封面，不收；其餘每一頁就是書裡的一頁，文字、位置、頁碼、連結完全照 PDF。
輸出 web/help_book/：pages.json（每頁的文字與位置）、*.woff2（只含用到的字）、*.webp（種族插圖）。
"""
import json, re, sys
from pathlib import Path
import pymupdf
from fontTools import subset
from fontTools.ttLib import TTCollection, TTFont
from PIL import Image

OUT = Path(__file__).resolve().parents[1] / 'web' / 'help_book'
WQY = '/usr/share/fonts/truetype/wqy/wqy-zenhei.ttc'
FONTS = {  # PDF 裡的字型名稱 → (代號, 來源檔, 字型集裡的名稱)
    'WenQuanYiZenHei': ('zh', WQY, 'WenQuanYi Zen Hei'),
    'WenQuanYiZenHeiMono': ('mono', WQY, 'WenQuanYi Zen Hei Mono'),
    'DejaVuSansMono': ('line', '/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf', None),
    'LiberationSerif': ('serif', '/usr/share/fonts/truetype/liberation/LiberationSerif-Regular.ttf', None),
}
FOOT = 515          # 這條線以下是頁碼
r1 = lambda v: round(v, 1)
r2 = lambda v: round(v, 2)


def load(path, name):
    if name is None:
        return TTFont(path)
    for f in TTCollection(path).fonts:
        if f['name'].getDebugName(1) == name or f['name'].getBestFamilyName() == name:
            return f
    raise SystemExit(f'找不到字型 {name}')


def main(pdf, img_dir, page_html):
    doc = pymupdf.open(pdf)
    fonts = {k: load(p, n) for k, (_, p, n) in FONTS.items()}
    adv = {k: (f.getBestCmap(), f['hmtx'], f['head'].unitsPerEm) for k, f in fonts.items()}
    used = {k: set() for k in FONTS}
    colors, pages, images = [], [], []
    names = re.findall(r'<img src="img/([^"]+)\.png"', Path(page_html).read_text(encoding='utf8'))
    hexc = lambda n: '#%06x' % n

    def color(c):
        if c not in colors:
            colors.append(c)
        return colors.index(c)

    for no in range(1, len(doc)):
        p = doc[no]
        page = {'r': [], 'l': [], 'd': [], 'b': [], 'i': []}
        heads = []
        for bl in p.get_text('rawdict', flags=pymupdf.TEXT_PRESERVE_WHITESPACE)['blocks']:
            for s in (s for l in bl.get('lines', ()) for s in l['spans']):
                cmap, hmtx, upm = adv[s['font']]
                run, x0, pen = '', 0, 0
                def flush():
                    nonlocal run
                    t = run.rstrip()
                    if t:
                        page['r'].append([FONTS[s['font']][0], r2(s['size']), color(hexc(s['color'])), r2(x0), r2(y), t])
                        used[s['font']].update(t)
                    run = ''
                for c in s['chars']:
                    (x, y), ch = c['origin'], c['c']
                    if y > FOOT:
                        assert ch in '0123456789', (no, ch)
                        continue
                    if not run and ch.isspace():
                        continue
                    if run and abs(x - pen) > .12:      # 位置接不上就另起一段，每段開頭都照 PDF 的位置
                        flush()
                        if ch.isspace():
                            continue
                    if not run:
                        x0 = pen = x
                    run += ch
                    pen += hmtx[cmap[ord(ch)]][0] / upm * s['size']
                if run:
                    flush()
                if s['size'] > 14 and s['bbox'][1] < 120:
                    heads.append(''.join(c['c'] for c in s['chars']).strip())
        title = heads[0] if heads and len(heads[0]) > 1 else ''.join(heads)
        title = title or next((m[1] for r in page['r'][:3] if (m := re.match(r'【(.+?)】', r[5]))), '')
        page['t'] = re.sub(r'[□　]|業力.*', '', title).strip() or pages[-1]['t']    # 給報讀軟體聽的頁名
        dots = []
        for d in p.get_drawings():
            q, fill = d['rect'], hexc(int(''.join('%02x' % round(v * 255) for v in d['fill']), 16))
            if q.width > 400:                           # 底色，書頁自己有紙色
                continue
            if fill == '#b39a74' and q.width < 2:       # 目錄的點線：併成一條
                if dots and abs(dots[-1][2] - q.y0) < .2 and 0 < q.x0 - dots[-1][1] < 2:
                    dots[-1][1] = q.x1
                else:
                    dots.append([q.x0, q.x1, q.y0])
            else:
                page['b'].append([color(fill), r2(q.x0), r2(q.y0), r2(q.width), r2(q.height)])
        page['d'] = [[r1(a), r1(b), r1(y)] for a, b, y in dots]
        links = []
        for l in p.get_links():
            to, q = l.get('page', -1), l['from']
            assert to and to > 0, (no, l)
            if links and links[-1][4] == to - 1 and abs(links[-1][1] - q.y0) < 6:   # 同一列的名稱、點線、頁碼合成一塊
                k = links[-1]
                a = pymupdf.Rect(k[0], k[1], k[0] + k[2], k[1] + k[3]) | q
                links[-1] = [a.x0, a.y0, a.width, a.height, to - 1]
            else:
                links.append([q.x0, q.y0, q.width, q.height, to - 1])
        page['l'] = [[r1(v) for v in k[:4]] + [k[4]] for k in links]
        for im in p.get_image_info():
            name, b = names[len(images)], im['bbox']
            images.append(name)
            page['i'].append([name, r1(b[0]), r1(b[1]), r1(b[2] - b[0]), r1(b[3] - b[1])])
        pages.append({k: v for k, v in page.items() if v})
    assert images == names, (images, names)

    OUT.mkdir(exist_ok=True)
    for f in OUT.iterdir():
        f.unlink()
    for key, (code, _, _) in FONTS.items():
        if not used[key]:
            continue
        opt = subset.Options(flavor='woff2', hinting=False, layout_features=[], name_IDs=['*'])
        s = subset.Subsetter(opt)
        s.populate(unicodes=[ord(c) for c in used[key]])
        s.subset(fonts[key])
        subset.save_font(fonts[key], OUT / f'{code}.woff2', opt)
    for n in images:
        im = Image.open(Path(img_dir) / f'{n}.png')
        im.thumbnail((1000, 1000))
        im.save(OUT / f'{n}.webp', quality=82, method=6)
    w, h = doc[1].rect.width, doc[1].rect.height
    data = {'w': r2(w), 'h': r2(h), 'first': 2, 'colors': colors, 'pages': pages}
    (OUT / 'pages.json').write_text(json.dumps(data, ensure_ascii=False, separators=(',', ':')), encoding='utf8')
    print(len(pages), '頁', sum(len(p.get('l', ())) for p in pages), '個連結',
          {k: ''.join(sorted(v))[:60] for k, v in used.items() if len(v) < 60})


if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2], sys.argv[3])
