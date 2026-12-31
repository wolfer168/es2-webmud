/* 全區域相對位置圖：天朝圖鑑「全區域」與遊戲地圖視窗「全區」共用的畫圖程式。
 * 資料在 web/world_area_map.json；設計見 docs/AREA_OVERVIEW_MAP.md。
 * 用法：ES2AreaOverview.svg(data, { current: '雪亭鎮' }) 回傳 SVG 字串；顏色由外層 CSS 決定（.aov 開頭的 class）。
 * 這支檔案不用 import／export：圖鑑把它整段嵌進頁面，網頁版用 import './area_overview.js' 載入。
 */
(function (root) {
  const UX = 96, UY = 92, R = 9, TOWN = 66, TILE = 58, JUNC = 12;

  function esc(s) {
    return String(s).replace(/[&<>"']/g, c => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;' }[c]));
  }

  function layout(data) {
    const pts = [...data.areas, ...(data.junctions || [])];
    const minX = Math.min(...pts.map(p => p.x)), minY = Math.min(...pts.map(p => p.y));
    const maxX = Math.max(...pts.map(p => p.x)), maxY = Math.max(...pts.map(p => p.y));
    const OX = 40 + TOWN / 2 - minX * UX + 30, OY = 30 + TOWN / 2 - minY * UY;
    const B = {};
    const put = (p, size, extra) => {
      const cx = OX + p.x * UX, cy = OY + p.y * UY;
      B[p.name] = Object.assign({ cx, cy, w: size, h: size, l: cx - size / 2, r: cx + size / 2, t: cy - size / 2, b: cy + size / 2 }, p, extra);
    };
    data.areas.forEach(a => put(a, a.kind === 'town' ? TOWN : TILE, {}));
    (data.junctions || []).forEach(j => put(j, JUNC, { junction: true }));
    const W = OX + maxX * UX + TOWN / 2 + 40, H = OY + maxY * UY + TOWN / 2 + 30;
    return { B, OX, OY, W, H };
  }

  function route(B, a, b, mode, P) {
    a = B[a]; b = B[b];
    if (!a || !b) return null;
    if (Array.isArray(mode)) {   // 指定經過的格位點，避開別的方格與道路
      const v = mode.map(P), f = v[0], l = v[v.length - 1];
      const side = (box, p) => (p[0] > box.l && p[0] < box.r) ? [p[0], p[1] > box.cy ? box.b : box.t]
        : [p[0] > box.cx ? box.r : box.l, p[1]];
      return [side(a, f), ...v, side(b, l)];
    }
    const ox = [Math.max(a.l, b.l), Math.min(a.r, b.r)], oy = [Math.max(a.t, b.t), Math.min(a.b, b.b)];
    const need = Math.min(16, a.w, b.w) - 0.5;
    if (!mode && ox[1] - ox[0] >= need) {
      const x = (ox[0] + ox[1]) / 2;
      return a.cy < b.cy ? [[x, a.b], [x, b.t]] : [[x, a.t], [x, b.b]];
    }
    if (!mode && oy[1] - oy[0] >= need) {
      const y = (oy[0] + oy[1]) / 2;
      return a.cx < b.cx ? [[a.r, y], [b.l, y]] : [[a.l, y], [b.r, y]];
    }
    const sx = b.cx > a.cx ? 1 : -1, sy = b.cy > a.cy ? 1 : -1;
    mode = mode || 'hv';
    if (mode === 'hv') return [[sx > 0 ? a.r : a.l, a.cy], [b.cx, a.cy], [b.cx, sy > 0 ? b.t : b.b]];
    if (mode === 'vh') return [[a.cx, sy > 0 ? a.b : a.t], [a.cx, b.cy], [sx > 0 ? b.l : b.r, b.cy]];
    const x1 = sx > 0 ? a.r : a.l, x2 = sx > 0 ? b.l : b.r, mx = (x1 + x2) / 2;   // hvh
    return [[x1, a.cy], [mx, a.cy], [mx, b.cy], [x2, b.cy]];
  }

  // 折線轉成圓角路徑
  function rounded(pts) {
    let d = `M${pts[0][0]},${pts[0][1]}`;
    for (let i = 1; i < pts.length - 1; i++) {
      const [px, py] = pts[i - 1], [x, y] = pts[i], [nx, ny] = pts[i + 1];
      const d1 = Math.min(R, Math.hypot(x - px, y - py) / 2), d2 = Math.min(R, Math.hypot(nx - x, ny - y) / 2);
      const ax = x - Math.sign(x - px) * d1, ay = y - Math.sign(y - py) * d1;
      const bx = x + Math.sign(nx - x) * d2, by = y + Math.sign(ny - y) * d2;
      d += ` L${ax},${ay} Q${x},${y} ${bx},${by}`;
    }
    const l = pts[pts.length - 1];
    return d + ` L${l[0]},${l[1]}`;
  }

  function label(a) {
    const n = [...a.name];
    if (n.length <= 3) return `<text x="${a.cx}" y="${a.cy + 1}">${esc(a.name)}</text>`;
    const lines = [];
    for (let i = 0; i < n.length; i += 2) lines.push(n.slice(i, i + 2).join(''));
    return lines.map((l, i) => `<text x="${a.cx}" y="${a.cy + (i - (lines.length - 1) / 2) * 18 + 1}">${esc(l)}</text>`).join('');
  }

  // 圖上的方格涵蓋哪些遊戲區域（map/area）；找不到時回傳 null。
  function nodeOfArea(data, area) {
    const hit = data.areas.find(a => (a.areas || []).includes(area));
    return hit ? hit.name : null;
  }

  function svg(data, opts) {
    opts = opts || {};
    const { B, OX, OY, W, H } = layout(data);
    const P = p => [OX + p[0] * UX, OY + p[1] * UY];
    let s = `<svg class="aov" xmlns="http://www.w3.org/2000/svg" viewBox="0 0 ${W} ${H}" width="${W}" height="${H}" role="img" aria-label="各區域相對位置圖">`;
    s += `<rect class="aov-bg" width="${W}" height="${H}" rx="6"/>`;
    if (data.river) {
      const r = data.river.path.map(P);
      let d = `M${r[0][0]},${r[0][1]} C${r[1][0]},${r[1][1]} ${r[2][0]},${r[2][1]} ${r[3][0]},${r[3][1]}`;
      for (let i = 4; i + 1 < r.length; i += 2) d += ` S${r[i][0]},${r[i][1]} ${r[i + 1][0]},${r[i + 1][1]}`;
      const lp = P(data.river.label);
      s += `<path class="aov-river" d="${d}"/><text class="aov-rivt" x="${lp[0]}" y="${lp[1]}">${esc(data.river.name)}</text>`;
    }
    for (const [a, b, m] of data.edges) {
      const p = route(B, a, b, m, P);
      if (p) s += `<path class="aov-e" d="${rounded(p)}"/>`;
    }
    for (const [a, b, m, t] of data.dashed || []) {
      const p = route(B, a, b, m, P);
      if (!p) continue;
      s += `<path class="aov-d" d="${rounded(p)}"/>`;
      // 字放在最長的一段旁邊：橫段寫在上方，直段寫在右側
      let k = 0, best = -1;
      for (let i = 0; i + 1 < p.length; i++) {
        const len = Math.hypot(p[i + 1][0] - p[i][0], p[i + 1][1] - p[i][1]);
        if (len > best) { best = len; k = i; }
      }
      const q = p[k][1] === p[k + 1][1] ? [(p[k][0] + p[k + 1][0]) / 2 - 12, p[k][1] - 7]
        : [p[k][0] + 7, (p[k][1] + p[k + 1][1]) / 2 + 4];
      s += `<text class="aov-dl" x="${q[0]}" y="${q[1]}">${esc(t)}</text>`;
    }
    for (const j of data.junctions || []) {
      const a = B[j.name];
      s += `<circle class="aov-j" cx="${a.cx}" cy="${a.cy}" r="4"/><text class="aov-jl" x="${a.cx + 9}" y="${a.cy - 8}">${esc(j.name)}</text>`;
    }
    for (const n of data.areas) {
      const a = B[n.name], open = n.open || (n.areas || [])[0] || '';
      const cls = ['aov-area', 'aov-' + n.kind, n.name === opts.current ? 'aov-cur' : ''].join(' ');
      s += `<g class="${cls}" data-overview-area="${esc(open)}" data-name="${esc(n.name)}" tabindex="0" role="button">` +
        `<title>${esc(n.name)}${n.sub ? '：' + esc(n.sub) : ''}</title>` +
        `<rect x="${a.l}" y="${a.t}" width="${a.w}" height="${a.h}" rx="${n.kind === 'town' ? 9 : 7}"/>${label(a)}</g>`;
    }
    if (opts.current && B[opts.current]) {
      const a = B[opts.current];
      s += `<text class="aov-here" x="${a.cx}" y="${a.t - 7}">▼ 你在這裡</text>`;
    }
    return s + '</svg>';
  }

  // 每條連線的折線座標（測試用：檢查虛線不穿過、不貼著別的方格與道路）
  function paths(data) {
    const { B, OX, OY } = layout(data);
    const P = p => [OX + p[0] * UX, OY + p[1] * UY];
    const one = (e, dashed) => ({ a: e[0], b: e[1], dashed, pts: route(B, e[0], e[1], e[2], P) });
    return { boxes: B, edges: [...data.edges.map(e => one(e, false)), ...(data.dashed || []).map(e => one(e, true))] };
  }

  function position(data, name) {
    const { B } = layout(data);
    return B[name] ? { x: B[name].cx, y: B[name].cy } : null;
  }

  root.ES2AreaOverview = { svg, nodeOfArea, position, paths };
})(typeof globalThis !== 'undefined' ? globalThis : window);
