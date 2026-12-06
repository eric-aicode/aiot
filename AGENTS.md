# AGENTS.md — ArenaPod / Project_10SecChallenge AI 協作與開發鐵律

> 本檔案供所有 AI 開發代理（Antigravity / Gemini / Claude / Cursor / Codex）在開啟本專案時自動載入，確保換電腦或開新對話後仍完全遵守硬體禁忌、架構慣例與編譯燒錄流程。

---

## 1. 專案定位與核心檔案

目前主力維護專案為 **`Project_10SecChallenge/`**（九合一單鍵競技場，ESP8266 Wemos D1 Mini）：

- `Project_10SecChallenge/Project_10SecChallenge.ino`：ESP8266 韌體主程式（按鍵狀態機、SSE 推送、Gzip 極速首頁與 `/api/vocab` 單字串流、雙模 AP+STA Wi-Fi、4 碼 mDNS、長按 8 秒雲端 OTA、不拆盒診斷 API）
- `Project_10SecChallenge/webpage_src.html`：前端 HTML/CSS/JS **可編輯原始碼**（九種遊戲模式 + 9 模式快選面板 + 跨載具 60Hz 固定物理步長 + 觀戰鎖定 + 雲端/本機 OTA UI）
- `Project_10SecChallenge/webpage.h`：由 `node tools/pack_assets.js` 自動壓縮產生之 **Gzip 二進位 `PROGMEM` 標頭檔**（約 40KB，載入快 4~5 倍，**修改前端請一律改 `webpage_src.html` 後執行打包**）
- `Project_10SecChallenge/vocab_2000.h` / `vocab_2000_gz.h`：108 課綱國中英文 2,000 分級單字庫原始檔與 Gzip 壓縮檔（約 15KB，存於 Flash `PROGMEM`，0 byte 動態 RAM）
- `Project_10SecChallenge/firmware_10SecChallenge.bin`：給裝置 GitHub 雲端一鍵 OTA 下載的已編譯韌體檔案（**每次正式改版都必須同步更新此檔案並推上 `main`**）
- **五合一穩定備份版**：`history/Project_10SecChallenge_v5_backup/`（2026-12-06 升級七合一前留存之 Commit `b035672` 完整原始碼與已編譯 `.bin`，詳見內附 `BACKUP_INFO.md`）
- GitHub 倉庫：`https://github.com/eric-aicode/aiot.git`（預設分支 `main`）
- 雲端 OTA 直連 URL：`https://raw.githubusercontent.com/eric-aicode/aiot/main/Project_10SecChallenge/firmware_10SecChallenge.bin`

---

## 2. ⛔ 絕對禁止事項（硬體與韌體紅線）

1. **嚴禁變更 MMU 設定（絕不可使用 `mmu=4816H`！）**
   - 編譯 FQBN **必須永遠使用標準預設**：`esp8266:esp8266:d1_mini`（即預設 `mmu=3232`，32KB ICACHE + 32KB IRAM）。
   - **血淚原因**：現場已封盒的板子透過 USB 燒入的是預設 32KB ICACHE 的 `eboot`。若 OTA 寫入 `mmu=4816H`（16KB ICACHE），重開機會在 `pm_sleep_opt` 觸發 `Fatal exception 0 (IllegalInstructionCause)` 造成無法開機變磚，必須拆盒插 USB 救回。
2. **嚴禁在 `loop()` 使用阻塞式 `delay()`**
   - 除了一次性 OTA 下載流程（`performCloudOTA()`）外，遊戲與按鍵偵測一律保持非阻塞（`millis()`），確保 0ms 瞬發響應與 40+ CPS 手速狂拍不卡頓。
3. **硬體腳位不可更動（ArenaPod 標準接線，已封盒）**
   - `PIN_BUTTON = 0`（`D3 / GPIO0`，`INPUT_PULLUP`）— **注意：`GPIO0` 為 ESP8266 硬體燒錄啟動腳位，絕對不可設計「按著按鈕插電開機」的功能！**
   - `PIN_VIRTUAL_GND2 = 2`（`D4 / GPIO2`，按鈕 LED 負極虛擬接地）
   - `PIN_LED_EXT = 14`（`D5 / GPIO14`，按鈕 LED 正極）
   - `PIN_BUZZER = 12`（`D6 / GPIO12`，無源蜂鳴器正極）
   - `PIN_VIRTUAL_GND = 13`（`D7 / GPIO13`，蜂鳴器負極虛擬接地）
4. **不可破壞大螢幕／舊版 Android 瀏覽器相容性**
   - Canvas 繪圖使用 `roundRect` 時必須保留 `if (ctx.roundRect) ... else ctx.rect(...)` 降級保護。
   - Canvas 2D Context 的 `fillStyle` / `strokeStyle` **不支援 CSS 變數 `var(--xxx)`**，一律使用標準 HEX / RGBA 色碼。
5. **不可推翻已定案的 UX 與系統架構**
   - **字體**：已精簡為只保留「賽博科技 (`Orbitron` / `.font-sci-fi`)」，不要加回其他字體或字體切換按鈕。
   - **Captive Portal**：維持「防跳走模式」（Apple `/hotspot-detect.html` 回 `Success`、Android `/generate_204` 回 `204`），避免 iPadOS 認定無網路而自動跳回原本有網際網路的 SSID。
   - **mDNS 短網址**：維持晶片後 4 碼小寫（如 `http://a0c8.local/`），避免多顆按鈕同時連同一 Wi-Fi 時撞名。
   - **跨載具同步**：模式 3（小恐龍）與模式 4（極限煞車）維持 `FIXED_STEP_MS = 1000 / 60` 固定物理步長，且極限煞車維持後端 `BRAKE` 事件帶入權威 `elapsed` 毫秒進行確定性位置校正。
   - **雲端 OTA**：`performCloudOTA()` 內保留 `WiFi.setSleepMode(WIFI_NONE_SLEEP)`、`server.stop()`、25 秒逾時、依晶片 ID 隨機錯峰排隊與 5 次隨機指數退避重試，且**不可呼叫 `WiFi.mode(WIFI_STA)`**（會踢斷剛連上的外部 Wi-Fi）。

---

## 3. 九種遊戲模式與按鍵邏輯摘要

| 模式 ID | 名稱 | 核心特色 |
| :---: | :--- | :--- |
| `0` | 十秒節拍停秒 (Time Lord) | 硬體 `millis()` 真實 1ms 精度，開局 200ms 防連點 |
| `1` | 十秒狂拍手速王 (Speed Tapper) | 支援 40+ CPS，`currentHits` 於 START/RESET/切換模式嚴格歸零 |
| `2` | 閃電神經對決 (Lightning) | 隨機 2.5~6.0s 出信號，偷跑只鎖 400ms |
| `3` | 經典離線小恐龍 (Dino) | 支援**可變跳躍高度**（短按放開送 `DINO_RELEASE` 截斷 `vy` 小跳，長按大跳）+ 死亡 500ms 防誤觸 |
| `4` | 懸崖勒馬極限煞車 (Cliff) | 極簡夜空融合巨型距離版面 + 60Hz 固定步長 + ESP8266 權威毫秒同步 |
| `5` | 極限摩天疊疊樂 (Stacker) | 拍擊切齊堆疊（`STACK_DROP`）+ 裁切碎片物理 + 連擊 Perfect 回寬 + 60Hz 固定步長 |
| `6` | 噴射背包穿洞 (Jetpack) | 街機 Flappy 拍擊推進（`JETPACK_ON`）+ 柔和重力與寬敞霓虹洞穴 + 60Hz 固定步長 |
| `7` | 單字是非閃電戰 (Word Blitz) | 108 課綱 2,000 字庫（Lv.1→3 漸進）＋**老師自訂跨科題庫（Excel 貼上＋跨螢幕同步）** + 拍 1 下＝對✅／連拍 2 下＝錯❌（260ms 雙擊窗）+ **答對 +1／答錯 -1（0 分保底）＋連錯冷凍防刷分** + 錯題複習 |
| `8` | 單字雷達四選一 (Word Radar) | 108 課綱 2,000 字庫＋**老師自訂跨科題庫** + 0.75s 預讀＋A/B/C/D 洗牌袋 + `英➔中 / 中➔英 / 隨機` + **答對 +1／答錯 -1（0 分保底）＋連錯冷凍防刷分** + 英文智慧朗讀 |

- **實體按鈕長按 1.8 秒**：高音嗶一聲，循環切換下一個遊戲模式並歸零。
- **實體按鈕長按 8.0 秒**：三連升調啟動音 → 錯峰排隊 → 從 GitHub 直接下載最新 `firmware_10SecChallenge.bin` 寫入並重啟（成功四音 `Do-Mi-Sol-高Do`；Wi-Fi 未連上 2 聲短低音；下載失敗長低音下滑）。

---

## 4. 編譯、驗證與發布標準 SOP

### 節省 AI 額度原則
- 當使用者只需修改程式碼、或已準備好由人類執行編譯／燒錄／推送時，**可直接提示使用者雙擊 `tools\` 內的批次檔**（零 AI 額度消耗）：
  - `tools\2_編譯並推送GitHub.bat`：自動 JS 驗證 + 編譯 + 更新 `.bin` + `git commit & push`
  - `tools\3_USB有線連續燒錄.bat`：自動偵測 COM 埠並連續燒錄多顆按鈕
- 只有在**使用者明確要求由 AI 編譯、燒錄或 `push`** 時，才由 AI 執行下列終端機指令。

### AI 執行編譯與檢查指令（Windows PowerShell）

1. **驗證前端 JavaScript 語法並執行 Gzip 打包（必做！）**：
   ```powershell
   node tools/pack_assets.js
   ```
2. **使用標準安全 FQBN 編譯並覆蓋 OTA `.bin`**：
   ```powershell
   # 若 arduino-cli 已在 PATH 可直接用 arduino-cli，否則用 "C:\Program Files\Arduino CLI\arduino-cli.exe"
   arduino-cli compile --fqbn "esp8266:esp8266:d1_mini" --export-binaries "Project_10SecChallenge"
   Copy-Item "Project_10SecChallenge\build\esp8266.esp8266.d1_mini\Project_10SecChallenge.ino.bin" "Project_10SecChallenge\firmware_10SecChallenge.bin" -Force
   ```
3. **USB 有線燒錄（自動偵測 COM 埠）**：
   ```powershell
   arduino-cli board list
   arduino-cli upload -p COM4 --fqbn "esp8266:esp8266:d1_mini" --input-dir "Project_10SecChallenge\build\esp8266.esp8266.d1_mini"
   ```
4. **推送至 GitHub（需經使用者同意或主動下達 `push` 指令）**：
   - 只加入必要檔案（勿提交 `build/` 資料夾）：
     ```powershell
     git add Project_10SecChallenge/Project_10SecChallenge.ino Project_10SecChallenge/webpage.h Project_10SecChallenge/firmware_10SecChallenge.bin
     git commit -m "<清楚的繁體中文提交訊息>"
     git push origin main
     ```

---

## 5. 環境依賴清單（新電腦檢查用）

- `arduino-cli` + 核心 `esp8266:esp8266`（3.1.2+），**無須額外第三方 Arduino Library**
- `git`（已設定 GitHub 憑證與 `user.name` / `user.email`）
- `node`（選配，強烈建議用於 `webpage.h` JS 語法檢查）
- CH340 / CH341 USB 驅動（僅有線燒錄需要）
- **提醒**：建議專案放本機磁碟（如 `D:\Aiot`）搭配 Git 同步，避免 Google 雲端硬碟快取撐爆 `C:` 槽造成寫檔失敗。
