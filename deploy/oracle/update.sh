#!/bin/bash
# 雲端主機更新到最新版本：備份玩家資料 → 拉最新程式 → 需要時重新編譯 → 清快取 → 重開。
# 用法：bash ~/es2-webmud/deploy/oracle/update.sh        （一般更新，會重開遊戲服務）
#       bash ~/es2-webmud/deploy/oracle/update.sh hot    （免重開模式：只備份、拉程式、重產圖鑑，
#                                                         並依 docs/UPDATE_RESTART_GUIDE.md 列出該做的事，不重開）
set -euo pipefail

HOT=0
case "${1:-}" in
    "") ;;
    hot) HOT=1 ;;
    *) echo "用法：bash update.sh [hot]"; exit 1 ;;
esac

BRANCH="${BRANCH:-main}"
APP_DIR="${APP_DIR:-$HOME/es2-webmud}"
MUD="$APP_DIR/source/upstream/mudlib"
BACKUP_DIR="${BACKUP_DIR:-$HOME/es2-backups}"
# hot 模式拉了程式卻沒編譯時留下記號，之後跑一般的 update.sh 才會補編譯。
PENDING="$APP_DIR/.git/es2-hot-pending-build"

# 免重開模式的報告：把這次改到的檔案依 docs/UPDATE_RESTART_GUIDE.md 分成三類。
hot_report() {
    local RESTART="" WIZ="" WEB=0 CODEX=0 SERVER=0 f p
    while IFS= read -r f; do
        [ -n "$f" ] || continue
        case "$f" in
            source/upstream/neolith/*|source/upstream/neolith.conf) RESTART+="$f"$'\n' ;;
            source/upstream/mudlib/adm/*|source/upstream/mudlib/include/*|source/upstream/mudlib/feature/*|source/upstream/mudlib/std/*) RESTART+="$f"$'\n' ;;
            source/upstream/mudlib/obj/user.c|source/upstream/mudlib/obj/login.c) RESTART+="$f"$'\n' ;;
            source/upstream/mudlib/daemon/misc/npc_power.c|source/upstream/mudlib/daemon/misc/npc_skill.c) RESTART+="$f"$'\n' ;;
            server/*) RESTART+="$f"$'\n'; SERVER=1 ;;
            source/upstream/mudlib/*.c) p="${f#source/upstream/mudlib}"; WIZ+="update $p"$'\n' ;;
            web/*) WEB=1 ;;
            tools/build_player_codex.py|tools/codex_player_template.html|docs/catalog/玩家圖鑑_*) CODEX=1 ;;
        esac
    done <<< "$1"

    echo
    echo "==== 這次更新要做的事（免重開模式）===="
    if [ -n "$CHINESE_CMDS" ]; then
        echo
        echo "【中文字典】遊戲還在用舊字典，巫師登入後先貼上這些指令（不要用 update 重載字典）："
        echo "$CHINESE_CMDS" | sed '/^$/d; s/^/  /'
    fi
    if [ -z "$RESTART$WIZ$CHINESE_CMDS" ] && [ "$WEB$CODEX$SERVER" = "000" ]; then
        echo "沒有需要處理的變動。"
        return
    fi
    if [ -n "$RESTART" ]; then
        echo
        echo "【需要重開遊戲】以下檔案要重開才會生效，hot 模式不會重開："
        echo "$RESTART" | sed '/^$/d; s/^/  /'
        echo "→ 請選好時間改跑一般更新：bash ~/es2-webmud/deploy/oracle/update.sh"
    fi
    if [ -n "$WIZ" ]; then
        echo
        echo "【可在遊戲裡 update】巫師登入後貼上這些指令（房間、NPC、物品記得依需要重置或清掉重生）："
        echo "$WIZ" | sed '/^$/d; s/^/  /'
    fi
    if [ "$WEB" = 1 ] || [ "$CODEX" = 1 ] || [ "$SERVER" = 1 ]; then
        echo
        echo "【網頁檔案】"
        if [ "$WEB$CODEX" != "00" ]; then
            echo "  已更新，請玩家按 F5 重新整理（圖鑑已重新產生）。"
        fi
        if [ "$SERVER" = 1 ]; then
            echo "  改到 server/：網頁橋接程式要重開才生效：sudo systemctl restart es2-web（玩家會短暫斷線）"
        fi
    fi
}

echo "==== 1/4 備份玩家資料到 $BACKUP_DIR ===="
mkdir -p "$BACKUP_DIR"
STAMP=$(date +%Y%m%d-%H%M%S)
tar -czf "$BACKUP_DIR/data-$STAMP.tar.gz" -C "$MUD" data
ls -1t "$BACKUP_DIR"/data-*.tar.gz | tail -n +15 | xargs -r rm -f   # 只留最近 14 份
echo "已備份：data-$STAMP.tar.gz"

echo "==== 2/4 拉最新程式（分支 $BRANCH）===="
OLD=$(git -C "$APP_DIR" rev-parse HEAD)
git -C "$APP_DIR" fetch origin "$BRANCH"
# 主機上改過的 git 檔案會擋住更新（例如遊戲裡 chinese 指令寫過的中文字典 data/chinese.o）。
# 先把它們連同改動備份到 $BACKUP_DIR/local-時間/，還原成 git 版本再更新；
# 遊戲會寫的存檔（字典、表情）更新後再和新版合併回去，兩邊的詞都留著。
LOCAL_DIR="$BACKUP_DIR/local-$STAMP"
# 工作目錄和暫存區（git add 過）的改動都要算，例如加進暫存區後又被刪掉的檔案。
DIRTY=()
while IFS= read -r -d '' f; do
    case " ${DIRTY[*]-} " in *" $f "*) ;; *) DIRTY+=("$f") ;; esac
done < <(git -C "$APP_DIR" diff -z --name-only HEAD; git -C "$APP_DIR" diff -z --cached --name-only HEAD)
if [ "${#DIRTY[@]}" -gt 0 ]; then
    mkdir -p "$LOCAL_DIR"
    git -C "$APP_DIR" status --short --untracked-files=no > "$LOCAL_DIR/status.txt"
    git -C "$APP_DIR" diff HEAD > "$LOCAL_DIR/local-changes.patch"
    git -C "$APP_DIR" diff --cached HEAD > "$LOCAL_DIR/staged-changes.patch"
    for f in "${DIRTY[@]}"; do
        mkdir -p "$LOCAL_DIR/$(dirname "$f")"
        [ -f "$APP_DIR/$f" ] && cp -p "$APP_DIR/$f" "$LOCAL_DIR/$f"
        git -C "$APP_DIR" show ":$f" > "$LOCAL_DIR/$f.staged" 2>/dev/null || rm -f "$LOCAL_DIR/$f.staged"
    done
    # 暫存區和工作目錄都還原成目前版本；git 裡沒有的檔案（主機上自己加的）已備份，從工作目錄移走。
    git -C "$APP_DIR" reset -q -- "${DIRTY[@]}"
    for f in "${DIRTY[@]}"; do
        if git -C "$APP_DIR" cat-file -e "HEAD:$f" 2>/dev/null; then
            git -C "$APP_DIR" checkout -- "$f"
        else
            rm -f "$APP_DIR/$f"
        fi
    done
fi
if ! git -C "$APP_DIR" checkout -B "$BRANCH" "origin/$BRANCH"; then
    # 更新失敗：把主機原本的檔案放回去，遊戲照舊運作。
    for f in "${DIRTY[@]}"; do
        [ -f "$LOCAL_DIR/$f" ] && cp -p "$LOCAL_DIR/$f" "$APP_DIR/$f"
    done
    echo "！！拉程式失敗，主機上的檔案已放回原狀，沒有更新。請把上面的錯誤訊息貼給 Claude。"
    exit 1
fi
NEW=$(git -C "$APP_DIR" rev-parse HEAD)

# 遊戲會寫的存檔：和新版三方合併（主機加的詞保留、git 新加的詞補上）。
SAVE_FILES=(source/upstream/mudlib/data/chinese.o source/upstream/mudlib/data/emoted.o)
CHINESE_CMDS=""
OTHER_DIRTY=()
for f in "${DIRTY[@]}"; do
    case " ${SAVE_FILES[*]} " in
        *" $f "*) ;;
        *) OTHER_DIRTY+=("$f"); continue ;;
    esac
    [ -f "$LOCAL_DIR/$f" ] || continue
    git -C "$APP_DIR" show "$OLD:$f" > "$LOCAL_DIR/$f.base" 2>/dev/null || rm -f "$LOCAL_DIR/$f.base"
    if OUT=$(python3 "$APP_DIR/tools/merge_lpc_save.py" "$LOCAL_DIR/$f.base" "$LOCAL_DIR/$f" "$APP_DIR/$f" "$APP_DIR/$f" --chinese-commands); then
        echo "已合併主機上的 $f（原檔備份在 $LOCAL_DIR）"
        echo "$OUT" | grep -v $'^CMD\t' | sed '/^$/d' || true
        CHINESE_CMDS+=$(echo "$OUT" | grep $'^CMD\t' | cut -f2- || true)
    else
        cp -p "$LOCAL_DIR/$f" "$APP_DIR/$f"
        echo "！！$f 合併失敗，先放回主機原本的檔案（git 新增的內容這次沒有補上）。"
    fi
done
if [ "${#OTHER_DIRTY[@]}" -gt 0 ]; then
    echo "！！以下檔案在主機上被改過，已還原成 git 版本後更新："
    printf '  %s\n' "${OTHER_DIRTY[@]}"
    echo "  主機上的改動備份在：$LOCAL_DIR（local-changes.patch、staged-changes.patch、status.txt）"
fi

if [ "$HOT" = 1 ]; then
    CHANGED=$(git -C "$APP_DIR" diff --name-only "$OLD" "$NEW")
    # 有要編譯的東西就留記號，等一般的 update.sh 來補。
    if echo "$CHANGED" | grep -qE '^(source/upstream/neolith/|server/package)'; then
        touch "$PENDING"
    fi
    echo "==== 3/4 免重開模式：重新產生玩家版圖鑑 ===="
    python3 "$APP_DIR/tools/build_player_codex.py" || echo "（圖鑑產生失敗，沿用舊的圖鑑）"
    mkdir -p "$MUD/log/static"
    hot_report "$CHANGED"
    exit 0
fi

echo "==== 3/4 Neolith 原始碼有變動才重新編譯 ===="
if [ -f "$PENDING" ] || { [ "$OLD" != "$NEW" ] && git -C "$APP_DIR" diff --name-only "$OLD" "$NEW" | grep -q '^source/upstream/neolith/'; }; then
    # 記憶體不足 2GB 時一次只編譯一個檔案，避免記憶體用光而中斷。
    MEM_MB=$(awk '/MemTotal/ {print int($2/1024)}' /proc/meminfo)
    [ "$MEM_MB" -lt 2000 ] && export CMAKE_BUILD_PARALLEL_LEVEL="${CMAKE_BUILD_PARALLEL_LEVEL:-1}"
    cd "$APP_DIR/source/upstream/neolith"
    cmake --preset linux
    cmake --build --preset pr-linux --target neolith
else
    echo "沒有變動，略過。"
fi
if [ -f "$PENDING" ] || git -C "$APP_DIR" diff --name-only "$OLD" "$NEW" | grep -q '^server/package'; then
    (cd "$APP_DIR/server" && npm ci --omit=dev)
fi
rm -f "$PENDING"

# 玩家版天朝圖鑑（web/codex.html）依目前的遊戲內容重新產生；失敗也不影響更新。
python3 "$APP_DIR/tools/build_player_codex.py" || echo "（圖鑑產生失敗，沿用舊的圖鑑）"
mkdir -p "$MUD/log/static"   # 自殺、複製物品等事件紀錄要寫在這裡（舊主機可能沒有這個資料夾）
# 自動安全更新（unattended-upgrades）裝完後，needrestart 會把用到更新程式庫的服務重開；
# 遊戲與網頁橋接程式不要自動重開（會讓線上玩家斷線），由管理者自己選時間重開。
if [ -d /etc/needrestart/conf.d ]; then
    sudo tee /etc/needrestart/conf.d/es2-webmud.conf >/dev/null <<'NREOF'
# 自動更新後不要自動重開遊戲與網頁橋接程式，由管理者自己選時間重開
$nrconf{override_rc}{qr(^es2-mud\.service$)} = 0;
$nrconf{override_rc}{qr(^es2-web\.service$)} = 0;
NREOF
fi
# zMUD（4000）與 Telnet（4003）直連入口：舊主機沒開過就補開主機防火牆（已開過不重複）。
# Oracle 網頁主控台的安全清單仍要手動開放，見 docs/DEPLOY_ORACLE.md。
for P in 4000 4003; do
    if command -v iptables >/dev/null && ! sudo iptables -C INPUT -p tcp --dport "$P" -m state --state NEW -j ACCEPT 2>/dev/null; then
        sudo iptables -I INPUT 1 -p tcp --dport "$P" -m state --state NEW -j ACCEPT && NEWFW=1
    fi
done
[ "${NEWFW:-0}" = 1 ] && command -v netfilter-persistent >/dev/null && sudo netfilter-persistent save
echo "==== 4/4 清除編譯快取並重開 ===="
rm -rf "$MUD/bin/"*
sudo systemctl restart es2-mud
sleep 4
sudo systemctl restart es2-web
sleep 2
systemctl is-active es2-mud es2-web
echo "已更新到 $(git -C "$APP_DIR" log --oneline -1)"
