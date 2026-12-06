@echo off
chcp 65001 >nul
setlocal EnableDelayedExpansion
title ArenaPod 一鍵編譯並推送 GitHub (零 AI 額度)

pushd "%~dp0.."

echo ========================================================
echo   ⚡ ArenaPod 一鍵驗證 + 編譯 + 推送 GitHub (免 AI 額度)
echo ========================================================
echo   工作目錄: %CD%
echo.

:: 自動尋找 arduino-cli
set "ACLI="
where arduino-cli >nul 2>nul && set "ACLI=arduino-cli"
if not defined ACLI if exist "C:\Program Files\Arduino CLI\arduino-cli.exe" set "ACLI=C:\Program Files\Arduino CLI\arduino-cli.exe"
if not defined ACLI if exist "%LOCALAPPDATA%\Programs\Arduino CLI\arduino-cli.exe" set "ACLI=%LOCALAPPDATA%\Programs\Arduino CLI\arduino-cli.exe"

if not defined ACLI (
  echo ❌ 找不到 arduino-cli！請先執行 tools\1_一鍵安裝環境.bat
  pause
  exit /b 1
)

:: 1. 若有安裝 Node.js，自動驗證 JS 語法並 Gzip 打包 webpage_src.html -> webpage.h 與 vocab_2000_gz.h
where node >nul 2>nul
if %errorlevel% equ 0 (
  echo [1/4] 🔍 驗證 JS 語法並執行 Gzip 極速壓縮打包...
  node tools\pack_assets.js
  if %errorlevel% neq 0 (
    echo.
    echo ❌ JS 語法驗證或 Gzip 打包失敗！已中止編譯，請先修正後再試。
    pause
    exit /b 1
  )
) else (
  echo [1/4] ⏭️ 未安裝 Node.js，沿用現有已壓縮 webpage.h 與 vocab_2000_gz.h。
)

:: 2. 強制使用 100% 安全標準版 FQBN (mmu=3232) 編譯
echo.
echo [2/4] 🔨 正在編譯 ESP8266 韌體 (esp8266:esp8266:d1_mini)...
"%ACLI%" compile --fqbn "esp8266:esp8266:d1_mini" --export-binaries "Project_10SecChallenge"
if %errorlevel% neq 0 (
  echo.
  echo ❌ 編譯失敗！請檢查上方錯誤訊息。
  pause
  exit /b 1
)

:: 3. 複製最新 .bin 覆蓋 OTA 檔案
echo.
echo [3/4] 📦 更新雲端 OTA 韌體檔 (firmware_10SecChallenge.bin)...
copy /Y "Project_10SecChallenge\build\esp8266.esp8266.d1_mini\Project_10SecChallenge.ino.bin" "Project_10SecChallenge\firmware_10SecChallenge.bin" >nul
if %errorlevel% neq 0 (
  echo ❌ 複製 .bin 失敗！
  pause
  exit /b 1
)
for %%A in ("Project_10SecChallenge\firmware_10SecChallenge.bin") do echo   ✔ 已更新 firmware_10SecChallenge.bin (%%~zA bytes)

:: 4. 詢問是否推送 GitHub
echo.
echo [4/4] ☁️ 準備推送至 GitHub (origin main)
git status -s
echo.
set /p "DO_PUSH=是否立刻 commit 並 push 到 GitHub？(直接按 Enter = 是，輸入 N = 只編譯不推): "
if /I "%DO_PUSH%"=="N" (
  echo.
  echo ✔ 已完成本機編譯，未推送至 GitHub。
  pause
  exit /b 0
)

set "MSG="
set /p "MSG=請輸入更新說明 (直接按 Enter 使用預設時間說明): "
if "%MSG%"=="" (
  for /f "tokens=1-3 delims=/ " %%a in ("%date%") do set "D=%%a-%%b-%%c"
  set "MSG=chore: 編譯並更新最新版韌體 (!D! %time:~0,5%)"
)

git add "Project_10SecChallenge/Project_10SecChallenge.ino" "Project_10SecChallenge/webpage_src.html" "Project_10SecChallenge/webpage.h" "Project_10SecChallenge/vocab_2000.h" "Project_10SecChallenge/vocab_2000_gz.h" "Project_10SecChallenge/firmware_10SecChallenge.bin"
git commit -m "!MSG!"
git push origin main

if %errorlevel% equ 0 (
  echo.
  echo ========================================================
  echo   🎉 全部完成！按鈕盒現在可以透過雲端 OTA / 長按 8 秒更新了！
  echo ========================================================
) else (
  echo.
  echo ⚠️ Git push 發生問題（可能是無變更或網路未連線），請查看上方訊息。
)

popd
pause
