# Project_10SecChallenge 五合一穩定版備份（v5 Backup）

- **備份日期**：2026-12-06
- **備份來源**：`Project_10SecChallenge/`（對應 Git Commit `b035672`，升級為七合一競技場前之最後穩定版本）
- **編譯規格**：標準安全 FQBN `esp8266:esp8266:d1_mini`（預設 `mmu=3232`，完全相容已封盒板子 OTA）
- **包含檔案**：
  - `Project_10SecChallenge.ino`（ESP8266 五合一韌體主程式）
  - `webpage.h`（五合一單頁前端）
  - `firmware_10SecChallenge.bin`（已編譯完成之五合一穩定版韌體，584.9 KB）

## 包含的五種遊戲模式
0. ⏱️ 十秒節拍停秒 (Time Lord)
1. ⚡ 十秒手速狂拍 (Speed Tapper)
2. 🤠 閃電神經對決 (Lightning Reflex)
3. 🦖 經典單鍵小恐龍 (Chrome Dino，含短按小跳／長按大跳)
4. 🏎️ 懸崖勒馬極限煞車 (Cliff Brake，含 60Hz 固定步長與權威毫秒同步)

## 如何還原為五合一穩定版
1. **網頁直接還原（單顆按鈕）**：進入機台「🌐 網路與雲端」抽屜 → 方式 ② 選取本資料夾內的 `firmware_10SecChallenge.bin` 寫入即可。
2. **專案完整還原（含雲端 OTA）**：將本資料夾的三個檔案覆蓋回 `Project_10SecChallenge/` 並推送至 GitHub `main` 分支。
