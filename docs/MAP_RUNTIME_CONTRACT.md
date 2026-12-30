# Runtime Local Map Contract (CUSTOM UI extension)

Gameplay authority remains the LPC room. `webhud` only reports read-only room topology.

Optional room properties:
- `map/area`: display area name, e.g. `老松林`.
- `map/layer`: topology layer, e.g. `地面`, `洞穴`, `樹上`, `二樓`.
- `map/mode`: set to `maze` when unknown runtime destinations must not be revealed before exploration.

Rules:
1. Current player room is always centered.
2. Only rooms on the current layer are placed on the 7x7 plane.
3. `up`, `down`, non-compass and cross-layer exits are listed separately as ▲, ▼, ◇ transitions.
4. In `maze` mode, destinations not visited in the current exploration state render as `？？？`.
5. When a maze room's authoritative runtime exit signature changes, explored maze visibility is invalidated so an old reset topology is not presented as current truth.
6. Runtime `ROOM/EXIT/MAPMETA` data wins over seeded/static graph data.
7. Rooms without metadata remain ordinary ground-layer rooms for backward compatibility.

## 隱藏通道（使用者指示，2026-12-30）

要解謎或特殊動作才過得去的通道，地圖上畫成點狀虛線（金色），圖例寫「隱藏通道」：

- `web/world_static_map.json` 的出口帶 `"hidden": true` 就是隱藏通道，由 `tools/mark_hidden_map_exits.py` 產生：
  房間 `create()` 的 `set("exits", ...)` 沒寫的出口（add_action 的 climb、push、enter…，解謎後才打開的暗門）都算；
  出口寫在 exits 裡卻被程式藏起來的（例如覆寫 `query()`），列在工具裡的 `HIDDEN_BY_CODE`。
  房間用 add_action 送玩家到別間、地圖卻還沒收錄的路線，工具會一併補上。
- 兩間房之間任一個方向是隱藏通道，連線就畫成虛線；不論方向名稱，只要兩間在同一層、不在同一格就連線。
- 隱藏通道不做「先移動標記」，等伺服器回報所在房間才移動（動作不一定成功）。
- 玩家圖鑑（`tools/build_player_codex.py`）讀同一份標示，一樣畫虛線。
- 新區域有指令移動或暗門時，重跑 `python3 tools/mark_hidden_map_exits.py`；`tests/test_map_hidden_exits.py` 會檢查有沒有漏跑。
