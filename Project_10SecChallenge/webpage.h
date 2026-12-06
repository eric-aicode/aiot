#ifndef WEBPAGE_H
#define WEBPAGE_H

#include <Arduino.h>

const char PAGE_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="zh-TW">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
  <meta name="apple-mobile-web-app-capable" content="yes">
  <meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
  <meta name="apple-mobile-web-app-title" content="10秒競技場">
  <title>ArenaPod 九合一單鍵競技場</title>
  <link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=Orbitron:wght@700;900&display=swap" media="print" onload="this.media='all'">
  <noscript><link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=Orbitron:wght@700;900&display=swap"></noscript>
  <style>
    :root {
      --bg: #050811;
      --cyan: #00f2fe;
      --green: #00ff87;
      --gold: #ffb703;
      --red: #ff0055;
      --purple: #a855f7;
      --orange: #ff7b00;
      --text: #f0f4fc;
      --muted: #64748b;
      --panel-bg: #0b1324;
    }
    * { margin:0; padding:0; box-sizing:border-box; user-select:none; -webkit-tap-highlight-color: transparent; }
    html, body {
      width: 100%;
      height: 100%;
      overflow: hidden;
      background: radial-gradient(circle at 50% 30%, #0d172b 0%, #050811 100%);
      color: var(--text);
      font-family: system-ui, sans-serif;
      touch-action: manipulation;
      -webkit-touch-callout: none;
    }

    #fxCanvas {
      position: fixed;
      inset: 0;
      width: 100vw;
      height: 100vh;
      pointer-events: none;
      z-index: 80;
    }

    .screen-shake {
      animation: stopShake 0.35s cubic-bezier(.36,.07,.19,.97) both;
    }
    @keyframes stopShake {
      15%, 85% { transform: translate3d(-5px, 0, 0); }
      30%, 70% { transform: translate3d(6px, 0, 0); }
      45%, 60% { transform: translate3d(-7px, 0, 0); }
    }

    .celebration-halo {
      position: fixed;
      inset: 0;
      pointer-events: none;
      z-index: 70;
      opacity: 0;
    }
    .halo-perfect {
      background: radial-gradient(circle, rgba(0,255,135,0.5) 0%, rgba(255,183,3,0.3) 45%, transparent 70%);
      opacity: 1;
      animation: haloFade 1s ease-out forwards;
    }
    .halo-godlike {
      background: radial-gradient(circle, rgba(0,242,254,0.5) 0%, rgba(0,255,135,0.2) 50%, transparent 70%);
      opacity: 1;
      animation: haloFade 1s ease-out forwards;
    }
    .halo-master {
      background: radial-gradient(circle, rgba(255,183,3,0.4) 0%, transparent 60%);
      opacity: 1;
      animation: haloFade 1s ease-out forwards;
    }
    .halo-miss {
      background: radial-gradient(circle, rgba(255,0,85,0.45) 0%, transparent 60%);
      opacity: 1;
      animation: haloFade 1s ease-out forwards;
    }
    .halo-bang {
      background: rgba(0, 255, 135, 0.45);
      opacity: 1;
      animation: haloFlash 0.3s ease-out forwards;
    }
    @keyframes haloFade {
      0% { transform: scale(0.65); opacity: 0.95; }
      100% { transform: scale(1.4); opacity: 0; }
    }
    @keyframes haloFlash {
      0% { opacity: 1; }
      100% { opacity: 0; }
    }

    /* 頂部懸浮工具列 */
    .floating-toolbar {
      position: fixed;
      top: 10px;
      left: 10px;
      right: 10px;
      z-index: 90;
      display: flex;
      justify-content: space-between;
      align-items: center;
      transition: opacity 0.3s, transform 0.3s;
      pointer-events: none;
    }
    .toolbar-left, .toolbar-right {
      display: flex;
      gap: 6px;
      align-items: center;
      pointer-events: auto;
      flex-wrap: wrap;
    }
    .pill-btn {
      background: rgba(15, 23, 42, 0.85);
      backdrop-filter: blur(10px);
      -webkit-backdrop-filter: blur(10px);
      border: 1px solid rgba(255, 255, 255, 0.15);
      color: #e2e8f0;
      padding: 6px 12px;
      border-radius: 30px;
      font-size: 0.82rem;
      font-weight: 700;
      cursor: pointer;
      display: inline-flex;
      align-items: center;
      gap: 5px;
      text-decoration: none;
      box-shadow: 0 4px 15px rgba(0,0,0,0.4);
      transition: all 0.2s;
    }
    .pill-btn:hover {
      background: rgba(0, 242, 254, 0.2);
      border-color: var(--cyan);
      color: var(--cyan);
      transform: translateY(-1px);
    }
    .pill-btn:active { transform: scale(0.95); }

    .btn-mode {
      background: linear-gradient(135deg, rgba(168,85,247,0.4) 0%, rgba(0,242,254,0.4) 100%);
      border-color: var(--cyan);
      color: #fff;
    }
    .btn-lock {
      background: rgba(239, 68, 68, 0.2);
      border-color: var(--red);
      color: #fca5a5;
    }
    .btn-lock.unlocked {
      background: rgba(0, 255, 135, 0.15);
      border-color: var(--green);
      color: var(--green);
    }
    .spectator-toast {
      position: fixed;
      bottom: 24px;
      left: 50%;
      transform: translateX(-50%) translateY(30px);
      background: rgba(15, 23, 42, 0.95);
      border: 1px solid var(--gold);
      color: var(--text);
      padding: 10px 22px;
      border-radius: 30px;
      font-size: 0.88rem;
      font-weight: 700;
      box-shadow: 0 8px 30px rgba(0,0,0,0.8);
      z-index: 1000;
      pointer-events: none;
      opacity: 0;
      transition: all 0.25s cubic-bezier(0.16, 1, 0.3, 1);
    }
    .spectator-toast.show {
      opacity: 1;
      transform: translateX(-50%) translateY(0);
    }
    .btn-fs {
      background: linear-gradient(135deg, rgba(255,183,3,0.35) 0%, rgba(251,133,0,0.35) 100%);
      border-color: var(--gold);
      color: var(--gold);
    }
    .btn-wifi.online {
      border-color: var(--green);
      color: var(--green);
      background: rgba(0, 255, 135, 0.15);
    }

    .btn-collapse {
      position: fixed;
      bottom: 12px;
      right: 12px;
      z-index: 95;
      background: rgba(15, 23, 42, 0.65);
      backdrop-filter: blur(8px);
      border: 1px solid rgba(255,255,255,0.12);
      color: var(--muted);
      width: 38px;
      height: 38px;
      border-radius: 50%;
      display: flex;
      justify-content: center;
      align-items: center;
      cursor: pointer;
      font-size: 1.1rem;
      transition: all 0.2s;
    }

    /* 中央全螢幕極限舞台 */
    .giant-arena {
      width: 100vw;
      height: 100vh;
      display: flex;
      flex-direction: column;
      justify-content: center;
      align-items: center;
      padding: 16px;
      position: relative;
    }

    .target-banner {
      font-family: 'Orbitron', sans-serif;
      font-size: clamp(0.95rem, 2.3vw, 1.6rem);
      letter-spacing: 2px;
      color: var(--muted);
      margin-bottom: -1vh;
      display: flex;
      align-items: center;
      gap: 8px;
      transition: opacity 0.3s;
      text-align: center;
    }
    .target-banner strong {
      color: var(--gold);
      font-family: 'Orbitron', monospace;
      font-size: 1.25em;
    }

    /* 👑 超極限巨幕數字 (全螢幕最大化，加大字距防黏字) */
    .giant-digits {
      font-size: min(25vw, 32vh);
      font-weight: 900;
      line-height: 1;
      color: var(--gold);
      text-shadow: 0 0 45px rgba(255, 183, 3, 0.6), 0 0 90px rgba(255, 183, 3, 0.25);
      cursor: pointer;
      display: inline-flex;
      justify-content: center;
      align-items: center;
      gap: 0.04em;
      font-variant-numeric: tabular-nums;
      font-feature-settings: "tnum";
      white-space: nowrap;
      transform: translateZ(0);
      will-change: contents;
    }

    .d-slot {
      display: inline-block;
      width: 0.70em;
      text-align: center;
      flex-shrink: 0;
      margin: 0 0.02em;
    }
    .d-dot {
      display: inline-block;
      width: 0.32em;
      text-align: center;
      flex-shrink: 0;
      margin: 0 0.04em;
    }

    /* 單一超巨大字體 (手速次數 / 閃電反應時間 / 炸彈分數) */
    .single-huge-digits {
      font-size: min(34vw, 38vh);
      font-weight: 900;
      line-height: 0.95;
      color: var(--cyan);
      text-shadow: 0 0 55px rgba(0, 242, 254, 0.75), 0 0 110px rgba(0, 242, 254, 0.35);
      cursor: pointer;
      font-family: 'Orbitron', 'Impact', sans-serif;
      text-align: center;
      transition: transform 0.04s ease-out;
      will-change: transform;
    }
    .single-huge-digits.hit-pulse {
      transform: scale(1.06) translateZ(0);
    }

    /* 賽博科技單一字體樣式 */
    .font-sci-fi { font-family: 'Orbitron', 'Trebuchet MS', sans-serif; letter-spacing: 0.02em; }

    .idle { color: #64748b !important; text-shadow: none !important; }
    .running { color: var(--cyan); text-shadow: 0 0 50px rgba(0, 242, 254, 0.7); }
    .perfect { color: var(--green) !important; text-shadow: 0 0 65px rgba(0, 255, 135, 0.95) !important; }
    .warning { color: var(--gold) !important; text-shadow: 0 0 50px rgba(255, 183, 3, 0.8) !important; }
    .danger  { color: var(--red) !important; text-shadow: 0 0 60px rgba(255, 0, 85, 0.9) !important; }

    /* 懸浮結算成績卡 */
    .result-overlay {
      display: flex;
      flex-direction: column;
      align-items: center;
      gap: 6px;
      margin-top: 1.5vh;
      min-height: 85px;
    }
    .delta-display {
      font-family: 'Orbitron', monospace;
      font-size: clamp(2rem, 5.5vw, 4rem);
      font-weight: 900;
      letter-spacing: 1px;
    }
    .delta-fast { color: var(--cyan); text-shadow: 0 0 20px rgba(0,242,254,0.6); }
    .delta-slow { color: var(--red); text-shadow: 0 0 20px rgba(255,0,85,0.6); }
    .delta-zero { color: var(--green); text-shadow: 0 0 35px rgba(0,255,135,0.9); }

    .rank-tag {
      font-size: clamp(1.1rem, 2.5vw, 1.8rem);
      font-weight: 900;
      padding: 6px 20px;
      border-radius: 30px;
      background: rgba(255, 255, 255, 0.08);
      border: 1px solid rgba(255, 255, 255, 0.2);
      transition: all 0.3s;
    }
    .rank-tag.perfect {
      background: rgba(0, 255, 135, 0.25);
      border-color: var(--green);
      color: var(--green);
      box-shadow: 0 0 25px rgba(0, 255, 135, 0.5);
    }
    .rank-tag.danger {
      background: rgba(255, 0, 85, 0.25);
      border-color: var(--red);
      color: var(--red);
      box-shadow: 0 0 25px rgba(255, 0, 85, 0.5);
    }

    /* 底部狀態提示浮條 */
    .bottom-hint {
      position: fixed;
      bottom: 24px;
      left: 50%;
      transform: translateX(-50%);
      font-size: clamp(0.9rem, 2vw, 1.25rem);
      font-weight: 700;
      color: var(--cyan);
      background: rgba(15, 23, 42, 0.85);
      backdrop-filter: blur(10px);
      border: 1px solid rgba(0, 242, 254, 0.3);
      padding: 8px 24px;
      border-radius: 30px;
      display: flex;
      align-items: center;
      gap: 10px;
      white-space: nowrap;
      box-shadow: 0 4px 20px rgba(0,0,0,0.5);
      transition: all 0.25s;
    }
    .bottom-hint.locked {
      border-color: var(--gold);
      color: var(--gold);
      background: rgba(45, 28, 5, 0.9);
      box-shadow: 0 0 25px rgba(255, 183, 3, 0.6);
      transform: translateX(-50%) scale(1.05);
    }
    .bottom-hint.wait-reset {
      border-color: var(--purple);
      color: #e9d5ff;
      background: rgba(59, 7, 100, 0.9);
      box-shadow: 0 0 25px rgba(168, 85, 247, 0.6);
      transform: translateX(-50%) scale(1.03);
    }

    /* 抽屜通用 (Drawer) */
    .drawer-overlay {
      position: fixed;
      inset: 0;
      background: rgba(0,0,0,0.7);
      backdrop-filter: blur(5px);
      z-index: 150;
      opacity: 0;
      pointer-events: none;
      transition: opacity 0.3s;
    }
    .drawer-overlay.open { opacity: 1; pointer-events: auto; }
    .drawer-content {
      position: fixed;
      top: 0;
      right: 0;
      bottom: 0;
      width: 100%;
      max-width: 400px;
      background: var(--panel-bg);
      border-left: 1px solid rgba(0,242,254,0.3);
      box-shadow: -10px 0 30px rgba(0,0,0,0.8);
      z-index: 160;
      transform: translateX(100%);
      transition: transform 0.3s cubic-bezier(0.16, 1, 0.3, 1);
      display: flex;
      flex-direction: column;
      padding: 20px;
      gap: 16px;
      overflow-y: auto;
    }
    .drawer-overlay.open .drawer-content { transform: translateX(0); }
    .drawer-header {
      display: flex;
      justify-content: space-between;
      align-items: center;
      border-bottom: 1px solid rgba(255,255,255,0.1);
      padding-bottom: 12px;
    }
    .drawer-title { font-size: 1.15rem; font-weight: 800; color: var(--gold); }

    .form-group { display: flex; flex-direction: column; gap: 6px; }
    .form-label { font-size: 0.82rem; font-weight: 700; color: var(--muted); }
    .form-input, .form-select {
      background: rgba(0,0,0,0.5);
      border: 1px solid rgba(255,255,255,0.15);
      color: #fff;
      padding: 10px 12px;
      border-radius: 8px;
      font-size: 0.9rem;
      outline: none;
    }
    .form-input:focus, .form-select:focus { border-color: var(--cyan); }
    .box-info {
      background: rgba(0, 242, 254, 0.08);
      border: 1px solid rgba(0, 242, 254, 0.25);
      border-radius: 10px;
      padding: 12px;
      font-size: 0.82rem;
      line-height: 1.5;
    }
    .record-item {
      display: flex;
      justify-content: space-between;
      align-items: center;
      padding: 10px 14px;
      border-radius: 10px;
      background: rgba(255,255,255,0.04);
      border: 1px solid rgba(255,255,255,0.06);
    }
    .mode-card {
      width: 100%;
      display: flex;
      justify-content: space-between;
      align-items: center;
      gap: 10px;
      padding: 12px 14px;
      border-radius: 12px;
      background: rgba(255,255,255,0.05);
      border: 1px solid rgba(255,255,255,0.12);
      color: var(--text);
      text-align: left;
      cursor: pointer;
      transition: all 0.18s ease;
    }
    .mode-card:hover {
      background: rgba(0, 242, 254, 0.14);
      border-color: var(--cyan);
      transform: translateX(-2px);
    }
    .mode-card.active {
      background: linear-gradient(135deg, rgba(0,242,254,0.22) 0%, rgba(0,255,135,0.16) 100%);
      border-color: var(--green);
      box-shadow: 0 0 18px rgba(0,255,135,0.28);
    }

    /* 📚 108 課綱 2,000 單字雙競技舞台樣式 */
    .vocab-stage {
      display: none;
      width: 100%;
      max-width: min(1040px, 96vw);
      flex-direction: column;
      align-items: center;
      gap: 12px;
    }
    .vocab-ctrl-bar {
      width: 100%;
      display: flex;
      flex-wrap: wrap;
      justify-content: center;
      gap: 8px;
    }
    .vocab-pill {
      background: rgba(15, 23, 42, 0.85);
      border: 1px solid rgba(0, 242, 254, 0.35);
      color: #e2e8f0;
      padding: 6px 14px;
      border-radius: 24px;
      font-size: clamp(0.78rem, 1.5vw, 0.95rem);
      font-weight: 800;
      cursor: pointer;
      transition: all 0.18s ease;
    }
    .vocab-pill:hover {
      background: rgba(0, 242, 254, 0.18);
      border-color: var(--cyan);
      color: var(--cyan);
    }
    .vocab-pill.endless-on {
      border-color: var(--purple);
      color: #e9d5ff;
      background: rgba(168, 85, 247, 0.25);
    }
    .vocab-hud {
      width: 100%;
      display: grid;
      grid-template-columns: 1fr auto 1fr;
      align-items: center;
      padding: 8px 16px;
      border-radius: 14px;
      background: rgba(11, 19, 36, 0.88);
      border: 1px solid rgba(255,255,255,0.12);
      font-family: 'Orbitron', system-ui, sans-serif;
    }
    .vocab-timer {
      font-size: clamp(1.3rem, 3.2vw, 2.2rem);
      font-weight: 900;
      color: var(--cyan);
      font-variant-numeric: tabular-nums;
    }
    .vocab-timer.warn { color: var(--gold); }
    .vocab-timer.crit { color: var(--red); }
    .vocab-level-tag {
      font-size: clamp(0.85rem, 1.8vw, 1.15rem);
      font-weight: 800;
      padding: 4px 14px;
      border-radius: 20px;
      background: rgba(255, 183, 3, 0.16);
      border: 1px solid rgba(255, 183, 3, 0.45);
      color: var(--gold);
      white-space: nowrap;
    }
    .vocab-score-wrap {
      text-align: right;
      font-size: clamp(1.1rem, 2.5vw, 1.8rem);
      font-weight: 900;
      color: var(--green);
    }
    .vocab-card {
      width: 100%;
      min-height: clamp(190px, 32vh, 280px);
      padding: clamp(18px, 3vw, 32px);
      border-radius: 20px;
      background: linear-gradient(145deg, rgba(15,23,42,0.95), rgba(8,13,26,0.98));
      border: 2px solid rgba(0, 242, 254, 0.35);
      box-shadow: 0 14px 40px rgba(0,0,0,0.75);
      display: flex;
      flex-direction: column;
      justify-content: center;
      align-items: center;
      gap: 10px;
      text-align: center;
      transition: border-color 0.15s, box-shadow 0.15s, background 0.15s;
    }
    .vocab-card.flash-ok {
      border-color: var(--green);
      box-shadow: 0 0 36px rgba(0, 255, 135, 0.45);
      background: linear-gradient(145deg, rgba(6, 46, 30, 0.95), rgba(8, 22, 18, 0.98));
    }
    .vocab-card.flash-bad {
      border-color: var(--red);
      box-shadow: 0 0 36px rgba(255, 0, 85, 0.48);
      background: linear-gradient(145deg, rgba(55, 10, 25, 0.95), rgba(24, 8, 16, 0.98));
    }
    .vocab-main-en {
      font-family: 'Orbitron', system-ui, sans-serif;
      font-size: clamp(2rem, 6.5vw, 4.6rem);
      font-weight: 900;
      color: #ffffff;
      letter-spacing: 1px;
      line-height: 1.1;
      word-break: break-word;
    }
    .vocab-main-zh {
      font-size: clamp(1.6rem, 4.8vw, 3.4rem);
      font-weight: 900;
      color: var(--gold);
      line-height: 1.2;
    }
    .vocab-feedback-line {
      font-size: clamp(0.95rem, 2vw, 1.35rem);
      font-weight: 800;
      min-height: 1.5em;
      color: var(--cyan);
    }
    .vocab-prog-track {
      width: 100%;
      height: 14px;
      background: rgba(255,255,255,0.1);
      border-radius: 10px;
      overflow: hidden;
    }
    .vocab-prog-fill {
      width: 100%;
      height: 100%;
      background: linear-gradient(90deg, #00ff87, #00f2fe);
      transform-origin: left center;
    }
    .radar-grid {
      width: 100%;
      display: grid;
      grid-template-columns: repeat(2, 1fr);
      gap: 12px;
    }
    .radar-opt {
      padding: clamp(14px, 2.5vw, 24px) 16px;
      border-radius: 16px;
      background: rgba(15, 23, 42, 0.9);
      border: 2px solid rgba(255,255,255,0.14);
      display: flex;
      align-items: center;
      gap: 12px;
      font-size: clamp(1.15rem, 3vw, 2.15rem);
      font-weight: 900;
      color: #cbd5e1;
      transition: transform 0.1s, border-color 0.1s, box-shadow 0.1s, background 0.1s;
    }
    .radar-opt .opt-key {
      font-family: 'Orbitron', monospace;
      font-size: 0.72em;
      padding: 4px 10px;
      border-radius: 8px;
      background: rgba(255,255,255,0.1);
      color: var(--muted);
      flex-shrink: 0;
    }
    .radar-opt.scan-active {
      border-color: var(--cyan);
      background: rgba(0, 242, 254, 0.22);
      color: #ffffff;
      transform: scale(1.03);
      box-shadow: 0 0 28px rgba(0, 242, 254, 0.55);
    }
    .radar-opt.scan-active .opt-key {
      background: var(--cyan);
      color: #050811;
    }
    .radar-opt.opt-correct {
      border-color: var(--green) !important;
      background: rgba(0, 255, 135, 0.28) !important;
      color: #ffffff !important;
      box-shadow: 0 0 30px rgba(0, 255, 135, 0.6) !important;
    }
    .radar-opt.opt-wrong {
      border-color: var(--red) !important;
      background: rgba(255, 0, 85, 0.28) !important;
      color: #fecdd3 !important;
      box-shadow: 0 0 26px rgba(255, 0, 85, 0.55) !important;
    }
    .vocab-review-box {
      width: 100%;
      display: flex;
      flex-wrap: wrap;
      justify-content: center;
      gap: 8px;
      margin-top: 8px;
    }
    .vocab-review-chip {
      padding: 6px 12px;
      border-radius: 10px;
      background: rgba(255, 0, 85, 0.15);
      border: 1px solid rgba(255, 0, 85, 0.4);
      color: #fecdd3;
      font-size: clamp(0.82rem, 1.6vw, 1.02rem);
      font-weight: 700;
    }

    .hide-ui .floating-toolbar,
    .hide-ui .target-banner {
      opacity: 0;
      transform: translateY(-20px);
      pointer-events: none;
    }
  </style>
</head>
<body>

  <canvas id="fxCanvas"></canvas>
  <div class="celebration-halo" id="haloLayer"></div>

  <!-- 頂部懸浮工具列 -->
  <header class="floating-toolbar" id="toolbar">
    <div class="toolbar-left">
      <button class="pill-btn btn-lock" id="btnLock" onclick="handleLockToggle()" title="點擊輸入密碼解鎖主控權限">
        🔒 觀戰模式
      </button>
      <button class="pill-btn btn-mode" id="btnMode" onclick="cycleGameMode()">
        🎮 模式: ⏱️ 十秒節拍停秒
      </button>
      <button class="pill-btn btn-fs" id="btnFullscreen" onclick="toggleFullscreen()">
        ⛶ 全螢幕
      </button>
    </div>
    <div class="toolbar-right">
      <button class="pill-btn btn-wifi" id="btnWifi" onclick="openWifiDrawer()">
        🌐 網路與雲端
      </button>
      <button class="pill-btn" id="btnSound" onclick="toggleSound()">🔊 音效開</button>
      <button class="pill-btn" onclick="openRecordsDrawer()">🏆 英雄榜</button>
    </div>
  </header>

  <div class="btn-collapse" id="btnCollapse" onclick="toggleUI()" title="切換精簡全螢幕">
    👁️
  </div>

  <!-- 中央巨幕舞台 (支援平板 pointerdown 0ms 極速觸發與防誤觸) -->
  <main class="giant-arena" id="arenaMain" onpointerdown="handleTapScreen(event)">
    <div class="target-banner" id="targetBanner">
      🎯 目標時間 <strong>10.000 秒</strong>
    </div>

    <!-- 視圖 0：十秒停秒挑戰 (Time Lord) -->
    <div class="giant-digits font-sci-fi idle" id="boxTimeLord">
      <span class="d-slot" id="d0">0</span><span class="d-slot" id="d1">0</span><span class="d-dot">.</span><span class="d-slot" id="d2">0</span><span class="d-slot" id="d3">0</span><span class="d-slot" id="d4">0</span>
    </div>

    <!-- 視圖 1 / 2：單一超巨大數字 (手速 / 閃電) -->
    <div class="single-huge-digits font-sci-fi idle" id="boxSingleDigits" style="display:none;">
      0
    </div>

    <!-- 視圖 3：🦖 經典單鍵離線小恐龍 (Chrome Dino Runner) -->
    <div id="boxDino" style="display:none; width:100%; max-width:min(1280px, 98vw); flex-direction:column; align-items:center; gap:8px;">
      <div style="width:100%; display:flex; justify-content:space-between; align-items:center; font-family:'Share Tech Mono', 'Courier New', monospace; font-size:clamp(1.1rem, 2.5vw, 1.8rem); font-weight:700; color:#535353; padding:0 12px; letter-spacing:2px;">
        <span style="color:#757575;">HI <strong id="dinoHighScore" style="color:#d1d5db;">00000</strong></span>
        <span id="dinoCurrentScore" style="color:#f3f4f6; font-weight:900;">00000</span>
      </div>
      <canvas id="dinoCanvas" width="800" height="240" style="width:100%; height:auto; background:#202124; border:1px solid #535353; border-radius:10px; box-shadow:0 8px 30px rgba(0,0,0,0.7);"></canvas>
    </div>

    <!-- 視圖 4：🏎️ 懸崖勒馬極限煞車 (Cliff Brake Challenge · 極簡巨幕融合版) -->
    <div id="boxCliff" style="display:none; width:100%; max-width:min(1280px, 98vw); position:relative; flex-direction:column; align-items:center;">
      <canvas id="cliffCanvas" width="1000" height="280" style="width:100%; max-height:70vh; height:auto; background:#0b0f19; border:2px solid var(--border); border-radius:14px; box-shadow:0 12px 36px rgba(0,0,0,0.85); touch-action:none; display:block;"></canvas>
      <!-- 巨型距離與稱號直接浮印在夜空正中央（貼近賽道、位置更低更聚焦，不遮擋跑車） -->
      <div style="position:absolute; top:14%; left:0; right:0; display:flex; flex-direction:column; align-items:center; justify-content:center; pointer-events:none;">
        <div id="cliffBigDist" class="font-sci-fi" style="font-size:clamp(2.2rem, 9.5vw, 7.8rem); font-weight:900; line-height:1; letter-spacing:2px; color:#64748b; font-variant-numeric:tabular-nums; text-align:center; transition:color 0.15s ease;">
          --.- <span style="font-size:0.4em; opacity:0.85;">cm</span>
        </div>
        <div id="cliffSubRank" style="font-size:clamp(0.85rem, 2.3vw, 1.85rem); font-weight:800; color:var(--gold); margin-top:4px; min-height:1.2em; letter-spacing:3px; text-align:center;"></div>
      </div>
      <!-- 左上角極簡最佳紀錄徽章（避開右上角收合眼按鈕） -->
      <div style="position:absolute; left:14px; top:10px; font-family:'Share Tech Mono', monospace; font-size:clamp(0.85rem, 1.7vw, 1.15rem); color:var(--muted); font-weight:700; pointer-events:none;">
        🏆 <strong id="cliffBestDisplay" style="color:var(--cyan);">--</strong>
      </div>
    </div>

    <!-- 視圖 5：🏗️ 極限摩天疊疊樂 (Tower Stacker) -->
    <div id="boxStacker" style="display:none; width:100%; max-width:min(960px, 96vw); flex-direction:column; align-items:center; gap:8px;">
      <div style="width:100%; display:flex; justify-content:space-between; align-items:center; font-family:'Orbitron', monospace; font-size:clamp(0.95rem, 2.2vw, 1.5rem); font-weight:700; color:#94a3b8; padding:0 12px; letter-spacing:1px;">
        <span>🏆 HI <strong id="stackerHighScore" style="color:#00f2fe;">00</strong></span>
        <span id="stackerComboBadge" style="color:#ffb703; font-size:0.9em; min-height:1.2em;"></span>
        <span>層數 <strong id="stackerCurrentScore" style="color:#00ff87; font-size:1.15em;">00</strong></span>
      </div>
      <canvas id="stackerCanvas" width="800" height="440" style="width:100%; max-height:66vh; height:auto; background:#070c18; border:2px solid #1e293b; border-radius:14px; box-shadow:0 12px 36px rgba(0,0,0,0.85); touch-action:none; display:block;"></canvas>
    </div>

    <!-- 視圖 6：🚀 噴射背包穿洞 (Jetpack Cave) -->
    <div id="boxJetpack" style="display:none; width:100%; max-width:min(1280px, 98vw); flex-direction:column; align-items:center; gap:8px;">
      <div style="width:100%; display:flex; justify-content:space-between; align-items:center; font-family:'Orbitron', monospace; font-size:clamp(0.95rem, 2.2vw, 1.5rem); font-weight:700; color:#94a3b8; padding:0 12px; letter-spacing:1px;">
        <span>🏆 HI <strong id="jetpackHighScore" style="color:#00f2fe;">00000</strong></span>
        <span id="jetpackStatusBadge" style="color:#ffb703; font-size:0.85em;">拍擊按鈕 = 🔥 向上噴射</span>
        <span>距離 <strong id="jetpackCurrentScore" style="color:#00ff87; font-size:1.15em;">00000</strong></span>
      </div>
      <canvas id="jetpackCanvas" width="800" height="300" style="width:100%; max-height:64vh; height:auto; background:#070c18; border:2px solid #1e293b; border-radius:14px; box-shadow:0 12px 36px rgba(0,0,0,0.85); touch-action:none; display:block;"></canvas>
    </div>

    <!-- 視圖 7：⚡ 108 課綱英文單字是非閃電戰 (Word True / False) -->
    <div id="boxVocabTF" class="vocab-stage">
      <div class="vocab-ctrl-bar">
        <button class="vocab-pill" id="btnTfTime" onclick="cycleVocabTime(7)">⏱️ 限時: 45s</button>
        <button class="vocab-pill" id="btnTfDiff" onclick="cycleVocabDiff()">📈 難度: 🔥 漸進 Lv1→3</button>
        <button class="vocab-pill" id="btnTfSpeech" onclick="toggleVocabSpeech()">🔊 英文發音: 開</button>
      </div>
      <div class="vocab-hud">
        <div class="vocab-timer" id="tfTimerEl">45.0s</div>
        <div class="vocab-level-tag" id="tfLevelBadge">📚 載入字庫中...</div>
        <div class="vocab-score-wrap">✅ <span id="tfScoreEl">0</span> 題 <span id="tfComboEl" style="color:var(--gold); font-size:0.75em;"></span></div>
      </div>
      <div class="vocab-card" id="tfCard">
        <div class="vocab-main-en" id="tfWordEn">WORD BLITZ</div>
        <div class="vocab-main-zh" id="tfWordZh">108 課綱 2,000 單字是非戰</div>
        <div class="vocab-feedback-line" id="tfFeedback">✓ 拍 1 下 ＝ 對 ✅  ｜  ✕ 連拍 2 下 ＝ 錯 ❌</div>
        <div class="vocab-review-box" id="tfReviewBox" style="display:none;"></div>
      </div>
      <div class="vocab-prog-track"><div class="vocab-prog-fill" id="tfProgFill"></div></div>
    </div>

    <!-- 視圖 8：🎰 108 課綱英文單字雷達四選一 (Word Radar 4-Choice) -->
    <div id="boxVocabRadar" class="vocab-stage">
      <div class="vocab-ctrl-bar">
        <button class="vocab-pill" id="btnRadarTime" onclick="cycleVocabTime(8)">⏱️ 限時: 60s</button>
        <button class="vocab-pill" id="btnRadarDir" onclick="cycleRadarDir()">🔤 題型: 英 ➔ 中</button>
        <button class="vocab-pill" id="btnRadarDiff" onclick="cycleVocabDiff()">📈 難度: 🔥 漸進 Lv1→3</button>
        <button class="vocab-pill" id="btnRadarSpeech" onclick="toggleVocabSpeech()">🔊 英文發音: 開</button>
      </div>
      <div class="vocab-hud">
        <div class="vocab-timer" id="radarTimerEl">60.0s</div>
        <div class="vocab-level-tag" id="radarLevelBadge">📚 載入字庫中...</div>
        <div class="vocab-score-wrap">✅ <span id="radarScoreEl">0</span> 題 <span id="radarComboEl" style="color:var(--gold); font-size:0.75em;"></span></div>
      </div>
      <div class="vocab-card" id="radarCard" style="min-height:clamp(110px, 18vh, 165px); padding:16px 24px;">
        <div class="vocab-main-en" id="radarPrompt" style="font-size:clamp(1.9rem, 5.5vw, 3.8rem);">WORD RADAR</div>
        <div class="vocab-feedback-line" id="radarFeedback">霓虹光框掃到正確答案的瞬間，猛拍實體大按鈕！</div>
        <div class="vocab-review-box" id="radarReviewBox" style="display:none;"></div>
      </div>
      <div class="radar-grid" id="radarGrid">
        <div class="radar-opt" id="radarOpt0"><span class="opt-key">A</span><span class="opt-txt">--</span></div>
        <div class="radar-opt" id="radarOpt1"><span class="opt-key">B</span><span class="opt-txt">--</span></div>
        <div class="radar-opt" id="radarOpt2"><span class="opt-key">C</span><span class="opt-txt">--</span></div>
        <div class="radar-opt" id="radarOpt3"><span class="opt-key">D</span><span class="opt-txt">--</span></div>
      </div>
    </div>

    <!-- 定格結算資訊 -->
    <div class="result-overlay">
      <div class="delta-display" id="deltaDisplay">--</div>
      <div class="rank-tag" id="rankTag">準備就緒</div>
    </div>
  </main>

  <!-- 底部即時狀態提示浮條 -->
  <div class="bottom-hint" id="bottomHint">
    <span>🔘 拍擊實體大按鈕（或點擊螢幕）開始！</span>
  </div>

  <!-- 浮動抽屜 1：英雄榜 -->
  <div class="drawer-overlay" id="recordsDrawer" onclick="closeAllDrawers(event)">
    <div class="drawer-content" onclick="event.stopPropagation()">
      <div class="drawer-header">
        <div class="drawer-title" id="drawerTitle">🏆 今日神手榜 (Top 5)</div>
        <button class="pill-btn" onclick="closeAllDrawers()">✕ 關閉</button>
      </div>
      <div id="drawerRecords" style="display:flex; flex-direction:column; gap:8px;">
        <div style="text-align:center; color:var(--muted); padding:20px;">尚無紀錄</div>
      </div>
      <button class="pill-btn" style="margin-top:auto; justify-content:center;" onclick="clearLeaderboard()">
        🗑️ 清除所有紀錄
      </button>
    </div>
  </div>

  <!-- 浮動抽屜 2：Wi-Fi 連線與雲端 OTA 更新 -->
  <div class="drawer-overlay" id="wifiDrawer" onclick="closeAllDrawers(event)">
    <div class="drawer-content" onclick="event.stopPropagation()">
      <div class="drawer-header">
        <div class="drawer-title">🌐 外部 Wi-Fi 與雲端更新</div>
        <button class="pill-btn" onclick="closeAllDrawers()">✕ 關閉</button>
      </div>

      <div class="box-info" id="wifiStatusBox">正在取得連線狀態...</div>

      <div style="font-weight:800; font-size:0.95rem; color:var(--cyan); margin-top:8px;">
        📡 連接教室 / 家用 Wi-Fi
      </div>
      <div class="form-group">
        <div style="display:flex; justify-content:space-between; align-items:center;">
          <span class="form-label">Wi-Fi 熱點名稱 (SSID)</span>
          <button class="pill-btn" style="padding:3px 8px; font-size:0.75rem;" onclick="scanWifi()">🔍 掃描</button>
        </div>
        <input type="text" class="form-input" id="wifiSsid" placeholder="輸入或下方選擇 Wi-Fi">
        <select class="form-select" id="wifiSelect" style="display:none;" onchange="selectSsid(this)">
          <option value="">-- 選擇掃描到的 Wi-Fi --</option>
        </select>
      </div>
      <div class="form-group">
        <span class="form-label">Wi-Fi 密碼</span>
        <input type="password" class="form-input" id="wifiPass" placeholder="若無密碼可留空">
      </div>
      <button class="pill-btn" style="justify-content:center; background:linear-gradient(135deg,#00f2fe,#4facfe); color:#000;" onclick="connectWifi()">
        🔗 儲存並連線 Wi-Fi
      </button>

      <div style="font-weight:800; font-size:0.95rem; color:var(--gold); margin-top:16px;">
        🚀 韌體無線升級中心 (OTA)
      </div>

      <!-- 即時雙向進度條容器 -->
      <div id="otaProgressContainer" style="display:none; flex-direction:column; gap:6px; background:rgba(0,0,0,0.6); border:1px solid var(--cyan); border-radius:10px; padding:12px; margin-top:4px;">
        <div style="display:flex; justify-content:space-between; font-size:0.82rem; font-weight:700;">
          <span id="otaStageText" style="color:var(--cyan);">正在下載韌體...</span>
          <span id="otaPercentText" style="color:var(--gold);">0%</span>
        </div>
        <div style="width:100%; height:12px; background:rgba(255,255,255,0.1); border-radius:6px; overflow:hidden;">
          <div id="otaProgressBar" style="width:0%; height:100%; background:linear-gradient(90deg, #00f2fe, #00ff87); transition:width 0.15s ease;"></div>
        </div>
        <div id="otaDetailText" style="font-size:0.75rem; color:var(--muted); text-align:center;">準備中...</div>
      </div>

      <!-- 方式一：GitHub 雲端一鍵升級 -->
      <div class="form-group" id="otaCloudSection" style="margin-top:6px;">
        <span class="form-label">方式 ①：GitHub 雲端一鍵下載寫入</span>
        <input type="hidden" id="cloudOtaUrl" value="https://raw.githubusercontent.com/eric-aicode/aiot/main/Project_10SecChallenge/firmware_10SecChallenge.bin">
        <button class="pill-btn" id="btnStartCloudOTA" style="width:100%; justify-content:center; background:linear-gradient(135deg,#ffb703,#fb8500); color:#000; font-weight:900; margin-top:4px;" onclick="startSmartCloudOTA()">
          ☁️ 從 GitHub 雲端一鍵升級 (即時進度條)
        </button>
      </div>

      <!-- 方式二：手動本機檔案上傳 -->
      <div class="form-group" id="otaLocalSection" style="margin-top:10px;">
        <span class="form-label">方式 ②：直接選取本機 .bin 檔案寫入</span>
        <div style="display:flex; gap:6px;">
          <input type="file" id="localBinFile" accept=".bin" style="display:none;" onchange="handleFileChosen(this)">
          <button class="pill-btn" style="flex:1; justify-content:center;" onclick="document.getElementById('localBinFile').click()">
            📁 <span id="localFileName">選擇電腦上的 .bin 檔案...</span>
          </button>
          <button class="pill-btn" id="btnUploadLocal" style="background:var(--green); color:#000; font-weight:900; display:none;" onclick="uploadLocalFile()">
            🚀 寫入
          </button>
        </div>
      </div>

      <a href="/update" class="pill-btn" style="margin-top:auto; justify-content:center; font-size:0.75rem; color:var(--muted);">
        ⚙️ 原生備用升級後台 (/update)
      </a>
    </div>
  </div>

  <!-- 浮動抽屜 3：主控解鎖彈窗 -->
  <div class="drawer-overlay" id="unlockModal" onclick="closeAllDrawers(event)">
    <div class="drawer-content" onclick="event.stopPropagation()" style="max-width:380px; max-height:85vh; padding:22px;">
      <div class="drawer-header">
        <div class="drawer-title" style="font-size:1.15rem;">🔒 解鎖主控操作權限</div>
        <button class="pill-btn" onclick="closeAllDrawers()">✕ 關閉</button>
      </div>
      <p style="font-size:0.88rem; color:var(--text); line-height:1.5; margin:12px 0 16px 0;">
        目前處於<strong>「🔒 觀賽模式」</strong>以防誤觸。若要進行觸控操作或切換遊戲模式，請輸入授權密碼：
      </p>
      <div class="form-group">
        <span class="form-label" style="text-align:center;">請輸入主控密碼</span>
        <input type="text" class="form-input" id="unlockPassInput" maxlength="8" autocomplete="off" autocorrect="off" autocapitalize="characters" spellcheck="false" placeholder="請輸入 4 碼密碼" style="text-align:center; font-family:'Orbitron', monospace; font-size:1.4rem; letter-spacing:4px; text-transform:uppercase;" onkeydown="if(event.key==='Enter')confirmUnlockHost()">
      </div>
      <div id="unlockErrorMsg" style="color:var(--red); font-size:0.82rem; font-weight:700; text-align:center; display:none; margin-bottom:8px;">
        ❌ 密碼錯誤，請重新輸入！
      </div>
      <div style="display:flex; gap:10px; margin-top:8px;">
        <button class="pill-btn" style="flex:1; justify-content:center;" onclick="closeAllDrawers()">取消</button>
        <button class="pill-btn" style="flex:1; justify-content:center; background:linear-gradient(135deg,#00f2fe,#4facfe); color:#000; font-weight:900;" onclick="confirmUnlockHost()">🔓 確認解鎖</button>
      </div>
    </div>
  </div>

  <!-- 浮動抽屜 4：九合一遊戲模式快選面板 -->
  <div class="drawer-overlay" id="modeDrawer" onclick="closeAllDrawers(event)">
    <div class="drawer-content" onclick="event.stopPropagation()" style="max-width:420px;">
      <div class="drawer-header">
        <div class="drawer-title">🎮 選擇競技遊戲模式 (9合1)</div>
        <button class="pill-btn" onclick="closeAllDrawers()">✕ 關閉</button>
      </div>
      <div id="modePickerList" style="display:flex; flex-direction:column; gap:10px;"></div>
      <div style="font-size:0.78rem; color:var(--muted); text-align:center; margin-top:auto; padding-top:8px;">
        💡 實體大按鈕長按 1.8 秒亦可依序循環切換模式
      </div>
    </div>
  </div>

  <div class="spectator-toast" id="spectatorToast"></div>

  <script>
    const STATE_READY = 0;
    const STATE_RUNNING = 1;
    const STATE_RESULT = 2;

    const MODES = [
      { id: 0, name: '⏱️ 十秒節拍停秒', desc: '第1拍起跑、第2拍精準停在 10.000 秒', hint: '🎯 目標時間 <strong>10.000 秒</strong>', lbKey: 'timer10s_lb', lbTitle: '🏆 今日停秒榜 (Top 5)' },
      { id: 1, name: '⚡ 十秒手速狂拍', desc: '10 秒極限連拍，挑戰最高手速 CPS', hint: '⚡ 倒數 <strong>10.0 秒</strong> 瘋狂狂拍！', lbKey: 'tapper10s_lb', lbTitle: '⚡ 今日手速榜 (Top 5)' },
      { id: 2, name: '🤠 閃電神經對決', desc: '等待綠光暴閃瞬間拔槍，比毫秒反應', hint: '⚠️ 屏息等待信號... <strong>見綠光暴閃瞬間拔槍！</strong>', lbKey: 'lightning10s_lb', lbTitle: '🤠 閃電牛仔榜 (Top 5)' },
      { id: 3, name: '🦖 經典單鍵小恐龍', desc: '短按小跳、長按大跳，閃避仙人掌與翼龍', hint: '🦖 拍擊實體按鈕 <strong>跳躍閃避障礙物！</strong>', lbKey: 'dino10s_lb', lbTitle: '🦖 恐龍跑酷榜 (Top 5)' },
      { id: 4, name: '🏎️ 懸崖勒馬極限煞車', desc: '第1拍衝刺、第2拍急煞，挑戰 0.0cm 封神', hint: '🏎️ 第 1 拍<strong>油門狂飆</strong>！第 2 拍<strong>死命極限踩煞車！</strong>', lbKey: 'cliff10s_lb', lbTitle: '🏎️ 懸崖車神榜 (Top 5)' },
      { id: 5, name: '🏗️ 極限摩天疊疊樂', desc: '抓準時機拍擊對齊，完美連擊回寬蓋大樓', hint: '🏗️ 精準拍擊落下 <strong>層層堆出最高摩天樓！</strong>', lbKey: 'stacker10s_lb', lbTitle: '🏗️ 摩天大樓榜 (Top 5)' },
      { id: 6, name: '🚀 噴射背包穿洞', desc: '拍一下往上噴射一小段，輕鬆滑翔穿過洞穴', hint: '🚀 <strong>拍擊按鈕向上噴射</strong> · 滑翔穿梭霓虹洞穴！', lbKey: 'jetpack10s_lb', lbTitle: '🚀 噴射飛俠榜 (Top 5)' },
      { id: 7, name: '⚡ 單字是非閃電戰', desc: '108課綱2000字！拍1下＝對✅、連拍2下＝錯❌，零等待飆題', hint: '⚡ <strong>拍 1 下 ＝ 對 ✅</strong> ｜ <strong>連拍 2 下 ＝ 錯 ❌</strong>', lbKey: 'vocab_tf_lb', lbTitle: '⚡ 單字是非榜 (Top 5)' },
      { id: 8, name: '🎰 單字雷達四選一', desc: '108課綱2000字！預讀後雷達開掃、4選項公平輪配', hint: '🎰 <strong>預讀看題 ➔ 光框掃到正解猛拍鎖定！</strong>', lbKey: 'vocab_radar_lb', lbTitle: '🎰 單字雷達榜 (Top 5)' }
    ];
    let currentGameMode = 0;

    let currentState = STATE_READY;
    let localStartTime = 0;
    let animFrameId = null;
    let soundEnabled = true;
    let uiVisible = true;
    let currentHits = 0;

    let deviceChipId = '';
    let isHostUnlocked = false;
    try { isHostUnlocked = sessionStorage.getItem('timer10s_unlocked') === 'true'; } catch(e) {}
    let toastTimer = null;

    function showToast(msg) {
      const t = document.getElementById('spectatorToast');
      if (!t) return;
      t.innerText = msg;
      t.classList.add('show');
      clearTimeout(toastTimer);
      toastTimer = setTimeout(() => {
        t.classList.remove('show');
      }, 2600);
    }

    function updateLockUI() {
      const btn = document.getElementById('btnLock');
      if (!btn) return;
      if (isHostUnlocked) {
        btn.innerHTML = '🔓 主控模式';
        btn.className = 'pill-btn btn-lock unlocked';
        btn.title = '點擊切換為 🔒 觀戰模式（鎖定螢幕觸控）';
      } else {
        btn.innerHTML = '🔒 觀戰模式';
        btn.className = 'pill-btn btn-lock';
        btn.title = '點擊輸入密碼解鎖 🔓 主控操作權限';
      }
    }

    function handleLockToggle() {
      if (isHostUnlocked) {
        if (confirm('確定要切換回【🔒 觀戰模式】嗎？\n切換後此螢幕觸控將被鎖定，可防止觀看時誤觸。')) {
          isHostUnlocked = false;
          try { sessionStorage.removeItem('timer10s_unlocked'); } catch(e) {}
          updateLockUI();
          showToast('已切換為 🔒 觀戰模式（螢幕已防誤觸鎖定）');
        }
      } else {
        openUnlockModal();
      }
    }

    function openUnlockModal() {
      closeAllDrawers();
      if (!deviceChipId) checkWifiStatus();
      const modal = document.getElementById('unlockModal');
      const input = document.getElementById('unlockPassInput');
      const err = document.getElementById('unlockErrorMsg');
      if (err) {
        err.innerText = '❌ 密碼錯誤，請重新輸入！';
        err.style.display = 'none';
      }
      if (input) {
        input.value = '';
        setTimeout(() => { try { input.focus(); } catch(e) {} }, 200);
      }
      if (modal) modal.classList.add('open');
    }

    function normalizeUnlockCode(raw) {
      return String(raw || '')
        .replace(/[\uFF01-\uFF5E]/g, c => String.fromCharCode(c.charCodeAt(0) - 0xFEE0))
        .replace(/\s+/g, '')
        .toUpperCase();
    }

    function verifyAndUnlock(entered) {
      const err = document.getElementById('unlockErrorMsg');
      if (deviceChipId && entered === deviceChipId.toUpperCase()) {
        isHostUnlocked = true;
        try { sessionStorage.setItem('timer10s_unlocked', 'true'); } catch(e) {}
        closeAllDrawers();
        updateLockUI();
        if (audioCtx.state === 'suspended') audioCtx.resume();
        playTone(1200, 'sine', 0.1, 0.4);
        setTimeout(() => playTone(1800, 'sine', 0.2, 0.5), 90);
        showToast('🎉 解鎖成功！已取得主控操作權限！');
      } else {
        if (err) {
          err.innerText = '❌ 密碼錯誤，請重新輸入！';
          err.style.display = 'block';
        }
        playTone(200, 'sawtooth', 0.25, 0.6);
      }
    }

    function confirmUnlockHost() {
      const input = document.getElementById('unlockPassInput');
      const err = document.getElementById('unlockErrorMsg');
      const entered = normalizeUnlockCode(input ? input.value : '');
      if (!entered) {
        if (err) { err.innerText = '❌ 請輸入 4 碼密碼！'; err.style.display = 'block'; }
        return;
      }

      // 若 iPad 尚未取回晶片驗證碼，即時向按鈕補抓後立刻比對！
      if (!deviceChipId) {
        if (err) { err.innerText = '⏳ 正在向裝置驗證中...'; err.style.display = 'block'; }
        fetch('/api/wifi/status')
          .then(r => r.json())
          .then(d => {
            if (d && d.chip_id) deviceChipId = d.chip_id.toUpperCase();
            verifyAndUnlock(entered);
          })
          .catch(() => {
            if (err) {
              err.innerText = '⚠️ 無法連線到按鈕，請確認 iPad 已連上正確 Wi-Fi！';
              err.style.display = 'block';
            }
          });
        return;
      }
      verifyAndUnlock(entered);
    }

    const btnMode = document.getElementById('btnMode');
    const targetBanner = document.getElementById('targetBanner');
    const boxTimeLord = document.getElementById('boxTimeLord');
    const boxSingleDigits = document.getElementById('boxSingleDigits');

    const d0 = document.getElementById('d0');
    const d1 = document.getElementById('d1');
    const d2 = document.getElementById('d2');
    const d3 = document.getElementById('d3');
    const d4 = document.getElementById('d4');

    const deltaDisplay = document.getElementById('deltaDisplay');
    const rankTag = document.getElementById('rankTag');
    const bottomHint = document.getElementById('bottomHint');
    const btnFullscreen = document.getElementById('btnFullscreen');
    const btnWifi = document.getElementById('btnWifi');
    const haloLayer = document.getElementById('haloLayer');
    const recordsDrawer = document.getElementById('recordsDrawer');
    const wifiDrawer = document.getElementById('wifiDrawer');
    const drawerRecords = document.getElementById('drawerRecords');
    const drawerTitle = document.getElementById('drawerTitle');
    const fxCanvas = document.getElementById('fxCanvas');
    const fxCtx = fxCanvas.getContext('2d');

    function resizeCanvas() {
      fxCanvas.width = window.innerWidth;
      fxCanvas.height = window.innerHeight;
    }
    window.addEventListener('resize', resizeCanvas);
    resizeCanvas();

    // 開啟 7 模式一鍵快選面板 (需主控權限)
    function cycleGameMode() {
      openModeDrawer();
    }

    function openModeDrawer() {
      if (!isHostUnlocked) {
        showToast('🔒 觀賽模式已鎖定模式切換，請先輸入密碼解鎖！');
        openUnlockModal();
        return;
      }
      closeAllDrawers();
      const listEl = document.getElementById('modePickerList');
      if (listEl) {
        let html = '';
        MODES.forEach(m => {
          const isCur = (m.id === currentGameMode);
          html += `
            <button class="mode-card ${isCur ? 'active' : ''}" onclick="selectGameMode(${m.id})">
              <div style="display:flex; flex-direction:column; gap:3px;">
                <div style="font-size:1rem; font-weight:800;">${m.name}</div>
                <div style="font-size:0.78rem; color:var(--muted);">${m.desc || ''}</div>
              </div>
              <span style="font-size:0.76rem; font-weight:800; white-space:nowrap; color:${isCur ? 'var(--green)' : 'var(--cyan)'};">
                ${isCur ? '✅ 目前' : '切換 ➔'}
              </span>
            </button>`;
        });
        listEl.innerHTML = html;
      }
      const drawer = document.getElementById('modeDrawer');
      if (drawer) drawer.classList.add('open');
    }

    function selectGameMode(targetMode) {
      closeAllDrawers();
      fetch('/api/mode?set=' + targetMode, { method: 'POST' })
        .then(() => switchUIMode(targetMode))
        .catch(() => switchUIMode(targetMode));
    }

    function switchUIMode(mode) {
      if (mode < 0 || mode >= MODES.length) mode = 0;
      currentGameMode = mode;
      currentState = STATE_READY;
      currentHits = 0;
      if (animFrameId) cancelAnimationFrame(animFrameId);
      if (dinoLoopId) cancelAnimationFrame(dinoLoopId);
      if (cliffLoopId) cancelAnimationFrame(cliffLoopId);
      if (stackerLoopId) cancelAnimationFrame(stackerLoopId);
      if (jetpackLoopId) cancelAnimationFrame(jetpackLoopId);
      stopVocabLoops();
      jetpackThrust = false;

      const m = MODES[mode];
      btnMode.innerHTML = '🎮 模式: ' + m.name;
      targetBanner.innerHTML = m.hint;
      targetBanner.style.display = (mode === 4 || mode === 7 || mode === 8) ? 'none' : '';
      drawerTitle.innerText = m.lbTitle;

      const resultOverlay = document.querySelector('.result-overlay');
      const boxCliff = document.getElementById('boxCliff');
      const boxStacker = document.getElementById('boxStacker');
      const boxJetpack = document.getElementById('boxJetpack');
      const boxVocabTF = document.getElementById('boxVocabTF');
      const boxVocabRadar = document.getElementById('boxVocabRadar');

      boxTimeLord.style.display = 'none';
      boxSingleDigits.style.display = 'none';
      boxDino.style.display = 'none';
      if (boxCliff) boxCliff.style.display = 'none';
      if (boxStacker) boxStacker.style.display = 'none';
      if (boxJetpack) boxJetpack.style.display = 'none';
      if (boxVocabTF) boxVocabTF.style.display = 'none';
      if (boxVocabRadar) boxVocabRadar.style.display = 'none';

      if (mode === 0) {
        // 模式 0：十秒停秒 (Time Lord)
        boxTimeLord.style.display = 'inline-flex';
        resultOverlay.style.display = 'flex';
        updateDigitSlots(0);
        boxTimeLord.className = 'giant-digits font-sci-fi idle';
      } else if (mode === 1 || mode === 2) {
        // 模式 1 / 2：單一超巨大字體
        boxSingleDigits.style.display = 'block';
        resultOverlay.style.display = 'flex';
        boxSingleDigits.className = 'single-huge-digits font-sci-fi idle';

        if (mode === 1) boxSingleDigits.innerText = '0';
        else if (mode === 2) boxSingleDigits.innerText = '--.---';
      } else if (mode === 3) {
        // 模式 3：🦖 經典單鍵離線小恐龍
        boxDino.style.display = 'flex';
        resultOverlay.style.display = 'none';
        initDinoGame();
      } else if (mode === 4) {
        // 模式 4：🏎️ 懸崖勒馬極限煞車
        if (boxCliff) boxCliff.style.display = 'flex';
        resultOverlay.style.display = 'none';
        initCliffGame();
      } else if (mode === 5) {
        // 模式 5：🏗️ 極限摩天疊疊樂
        if (boxStacker) boxStacker.style.display = 'flex';
        resultOverlay.style.display = 'none';
        initStackerGame();
      } else if (mode === 6) {
        // 模式 6：🚀 噴射背包穿洞
        if (boxJetpack) boxJetpack.style.display = 'flex';
        resultOverlay.style.display = 'none';
        initJetpackGame();
      } else if (mode === 7) {
        // 模式 7：⚡ 108 課綱英文單字是非閃電戰
        if (boxVocabTF) boxVocabTF.style.display = 'flex';
        resultOverlay.style.display = 'none';
        initVocabMode(7);
      } else if (mode === 8) {
        // 模式 8：🎰 108 課綱英文單字雷達四選一
        if (boxVocabRadar) boxVocabRadar.style.display = 'flex';
        resultOverlay.style.display = 'none';
        initVocabMode(8);
      }

      deltaDisplay.innerText = '--';
      deltaDisplay.className = 'delta-display';
      rankTag.innerText = '準備就緒';
      rankTag.className = 'rank-tag';
      bottomHint.className = 'bottom-hint';
      bottomHint.innerHTML = (mode === 3) ? '<span>🦖 拍擊實體大按鈕起跑跳躍！</span>' :
                             (mode === 4) ? '<span>🏎️ 第 1 拍起跑狂飆 · 第 2 拍急煞！</span>' :
                             (mode === 5) ? '<span>🏗️ 拍擊實體大按鈕 精準落下堆疊！</span>' :
                             (mode === 6) ? '<span>🚀 拍擊實體大按鈕 向上噴射穿洞！</span>' :
                             (mode === 7) ? '<span>⚡ 拍擊實體大按鈕 開始 108 課綱單字是非戰！</span>' :
                             (mode === 8) ? '<span>🎰 拍擊實體大按鈕 開始 108 課綱單字雷達四選一！</span>' :
                             '<span>🔘 拍擊實體大按鈕開始！</span>';
      playTone(700, 'sine', 0.08, 0.25);
    }

    function updateDigitSlots(ms) {
      const s = Math.floor(ms / 1000);
      const m = Math.floor(ms % 1000);
      const sStr = (s < 10 ? '0' : '') + s;
      const mStr = (m < 100 ? (m < 10 ? '00' : '0') : '') + m;

      d0.innerText = sStr[0];
      d1.innerText = sStr[1];
      d2.innerText = mStr[0];
      d3.innerText = mStr[1];
      d4.innerText = mStr[2];
    }

    // Web Audio
    const audioCtx = new (window.AudioContext || window.webkitAudioContext)();
    function playTone(freq, type = 'sine', duration = 0.08, vol = 0.3) {
      if (!soundEnabled || audioCtx.state === 'suspended') return;
      try {
        const osc = audioCtx.createOscillator();
        const gain = audioCtx.createGain();
        osc.type = type;
        osc.frequency.setValueAtTime(freq, audioCtx.currentTime);
        gain.gain.setValueAtTime(vol, audioCtx.currentTime);
        gain.gain.exponentialRampToValueAtTime(0.001, audioCtx.currentTime + duration);
        osc.connect(gain);
        gain.connect(audioCtx.destination);
        osc.start();
        osc.stop(audioCtx.currentTime + duration);
      } catch(e){}
    }

    function playFanfare() {
      if (!soundEnabled) return;
      [523, 659, 784, 1046, 1318].forEach((f, idx) => {
        setTimeout(() => playTone(f, 'triangle', 0.28, 0.45), idx * 90);
      });
    }

    function playExplosion() {
      if (!soundEnabled) return;
      playTone(150, 'sawtooth', 0.5, 0.6);
      setTimeout(() => playTone(80, 'square', 0.6, 0.7), 80);
    }

    // 1 秒慶祝粒子
    let particles = [];
    let particleAnimId = null;

    function triggerCelebrationFX(tier) {
      particles = [];
      const colors = tier === 'perfect' 
        ? ['#ffb703', '#00ff87', '#00f2fe', '#ffffff', '#ffd166']
        : tier === 'godlike' 
        ? ['#00ff87', '#00f2fe', '#ffffff']
        : tier === 'boom'
        ? ['#ff0055', '#ff7b00', '#ffd166', '#ffffff']
        : ['#ffb703', '#ffd166'];

      const count = tier === 'perfect' ? 80 : (tier === 'boom' ? 100 : 45);
      const centerX = window.innerWidth / 2;
      const centerY = window.innerHeight / 2;

      for (let i = 0; i < count; i++) {
        const angle = Math.random() * Math.PI * 2;
        const speed = Math.random() * (tier === 'boom' ? 16 : 12) + 4;
        particles.push({
          x: centerX,
          y: centerY,
          vx: Math.cos(angle) * speed,
          vy: Math.sin(angle) * speed - 2,
          size: Math.random() * 8 + 4,
          color: colors[Math.floor(Math.random() * colors.length)],
          rotation: Math.random() * 360,
          rotSpeed: (Math.random() - 0.5) * 15,
          alpha: 1
        });
      }

      if (particleAnimId) cancelAnimationFrame(particleAnimId);
      const fxStart = performance.now();

      function updateFX() {
        const elapsed = performance.now() - fxStart;
        fxCtx.clearRect(0, 0, fxCanvas.width, fxCanvas.height);

        if (elapsed > 1000) {
          fxCtx.clearRect(0, 0, fxCanvas.width, fxCanvas.height);
          particles = [];
          return;
        }

        const fade = 1 - (elapsed / 1000);
        particles.forEach(p => {
          p.x += p.vx;
          p.y += p.vy;
          p.vy += 0.35;
          p.rotation += p.rotSpeed;

          fxCtx.save();
          fxCtx.translate(p.x, p.y);
          fxCtx.rotate((p.rotation * Math.PI) / 180);
          fxCtx.fillStyle = p.color;
          fxCtx.globalAlpha = fade;
          fxCtx.fillRect(-p.size / 2, -p.size / 2, p.size, p.size);
          fxCtx.restore();
        });

        particleAnimId = requestAnimationFrame(updateFX);
      }
      particleAnimId = requestAnimationFrame(updateFX);
    }

    function toggleFullscreen() {
      if (!document.fullscreenElement) {
        document.documentElement.requestFullscreen().then(() => {
          btnFullscreen.innerHTML = '✖ 退出全螢幕';
        }).catch(() => {});
      } else {
        if (document.exitFullscreen) {
          document.exitFullscreen().then(() => {
            btnFullscreen.innerHTML = '⛶ 全螢幕';
          }).catch(() => {});
        }
      }
    }
    document.addEventListener('fullscreenchange', () => {
      btnFullscreen.innerHTML = document.fullscreenElement ? '✖ 退出全螢幕' : '⛶ 全螢幕';
    });

    function toggleUI() {
      uiVisible = !uiVisible;
      document.body.classList.toggle('hide-ui', !uiVisible);
      document.getElementById('btnCollapse').innerText = uiVisible ? '👁️' : '🕶️';
    }

    function toggleSound() {
      if (audioCtx.state === 'suspended') audioCtx.resume();
      soundEnabled = !soundEnabled;
      document.getElementById('btnSound').innerText = soundEnabled ? '🔊 音效開' : '🔇 靜音';
    }

    let lastTapTimestamp = 0;
    let pendingTapCount = 0;
    let isSendingButton = false;

    function triggerHitPulse() {
      boxSingleDigits.classList.remove('hit-pulse');
      void boxSingleDigits.offsetWidth;
      boxSingleDigits.classList.add('hit-pulse');
    }

    function sendButtonTrigger(count = 1) {
      if (currentGameMode !== 1) {
        fetch('/api/button', { method: 'POST' }).catch(()=>{});
        return;
      }
      // 手速狂拍模式：智慧佇列防堵塞批次同步！
      pendingTapCount += count;
      if (!isSendingButton) {
        flushButtonQueue();
      }
    }

    function flushButtonQueue() {
      if (pendingTapCount <= 0) {
        isSendingButton = false;
        return;
      }
      isSendingButton = true;
      const sendCount = pendingTapCount;
      pendingTapCount = 0;
      fetch('/api/button?count=' + sendCount, { method: 'POST' })
        .then(() => {
          isSendingButton = false;
          if (pendingTapCount > 0) flushButtonQueue();
        })
        .catch(() => {
          isSendingButton = false;
        });
    }

    function handleTapScreen(e) {
      if (e) {
        if (e.target && e.target.closest && e.target.closest('button, input, select, a, .drawer-content, .drawer-overlay, .btn-collapse')) return;
        if (e.type === 'pointerdown' && e.pointerType === 'mouse' && e.button !== 0) return;
        if (e.cancelable) e.preventDefault(); // 阻止平板合成二次 click 與手勢放大
      }
      const now = performance.now();
      // 手速狂拍 25ms；噴射背包 35ms；單字是非(支援快速雙擊) 55ms；其他遊戲 100ms 嚴格防抖
      const minInterval = (currentGameMode === 1) ? 25 : (currentGameMode === 6) ? 35 : (currentGameMode === 7) ? 55 : 100;
      if (now - lastTapTimestamp < minInterval) return;
      lastTapTimestamp = now;

      if (audioCtx.state === 'suspended') audioCtx.resume();
      if (!isHostUnlocked) {
        showToast('🔒 觀賽模式保護中，請點擊上方【🔒 觀戰模式】解鎖！');
        return;
      }

      if (currentGameMode === 0) {
        // ⏱️ 十秒停秒：起跑 200ms 內防雙擊誤定格
        if (currentState === STATE_RUNNING && (performance.now() - localStartTime < 200)) {
          return;
        }
      } else if (currentGameMode === 1) {
        // ⚡ 模式 1 手速狂拍：0ms 樂觀 UI 即刻計次 + 音效 + 視覺彈跳！
        if (currentState === STATE_READY) {
          currentState = STATE_RUNNING;
          localStartTime = performance.now();
          currentHits = 1;
          boxSingleDigits.innerText = currentHits;
          boxSingleDigits.className = 'single-huge-digits font-sci-fi running';
          bottomHint.className = 'bottom-hint';
          bottomHint.innerHTML = '<span>⚡ 倒數 10 秒！火速狂拍按鍵！！！</span>';
          runLocalClock();
          playTone(1000, 'sine', 0.04, 0.3);
          triggerHitPulse();
          sendButtonTrigger(1);
          return;
        } else if (currentState === STATE_RUNNING) {
          currentHits++;
          boxSingleDigits.innerText = currentHits;
          playTone(1000 + Math.min(currentHits * 12, 850), 'sine', 0.025, 0.2);
          triggerHitPulse();
          sendButtonTrigger(1);
          return;
        }
      } else if (currentGameMode === 3) {
        dinoJump();
        return;
      } else if (currentGameMode === 4) {
        // 🏎️ 懸崖勒馬：起跑 250ms 內防雙擊誤急煞
        if (cliffState === 'ACCEL' && (performance.now() - cliffStartTime < 250)) {
          return;
        }
        handleCliffTap();
      } else if (currentGameMode === 5) {
        stackerAction();
        return;
      } else if (currentGameMode === 6) {
        jetpackPress();
        return;
      } else if (currentGameMode === 7 || currentGameMode === 8) {
        vocabHandleAction();
        return;
      }
      sendButtonTrigger(1);
    }

    // 電腦端鍵盤支援：空白鍵或 Enter 鍵等同點擊大按鈕
    window.addEventListener('keydown', function(e) {
      if (e.code === 'Space' || e.key === ' ' || e.code === 'Enter') {
        const active = document.activeElement;
        if (active && (active.tagName === 'INPUT' || active.tagName === 'TEXTAREA' || active.tagName === 'SELECT')) return;
        e.preventDefault();
        if (e.repeat) return; // 防止按住空白鍵時 OS 自動連發干擾小恐龍/噴射背包
        handleTapScreen();
      }
    });

    // 🦖 / 🚀 放開按鍵/螢幕監聽：支援小恐龍跳低與跳高、噴射背包放開關閉噴射
    function handlePointerRelease() {
      if (currentGameMode === 3) {
        dinoRelease();
      } else if (currentGameMode === 6) {
        jetpackRelease();
      }
    }
    window.addEventListener('pointerup', handlePointerRelease);
    window.addEventListener('pointercancel', handlePointerRelease);
    window.addEventListener('blur', handlePointerRelease);
    window.addEventListener('keyup', function(e) {
      if (e.code === 'Space' || e.key === ' ' || e.code === 'Enter') {
        handlePointerRelease();
      }
    });

    // 本地平滑渲染
    function runLocalClock() {
      if (animFrameId) cancelAnimationFrame(animFrameId);
      function frame() {
        if (currentState === STATE_RUNNING) {
          const elapsed = performance.now() - localStartTime;

          if (currentGameMode === 0) {
            // 模式 0：十秒停秒
            updateDigitSlots(elapsed);
          } else if (currentGameMode === 1) {
            // 模式 1：手速倒數
            const remainMs = Math.max(0, 10000 - elapsed);
            targetBanner.innerHTML = `⚡ 剩餘時間 <strong>${(remainMs/1000).toFixed(1)}s</strong> 瘋狂狂拍！`;
          } else if (currentGameMode === 2) {
            // 模式 2：閃電對決 (等待信號時不動，信號響起時急速狂跳)
            if (boxSingleDigits.classList.contains('signaled')) {
              const reactTime = (performance.now() - signalStartTime) / 1000;
              boxSingleDigits.innerText = reactTime.toFixed(3) + 's';
            }
          }
          animFrameId = requestAnimationFrame(frame);
        }
      }
      animFrameId = requestAnimationFrame(frame);
    }

    let signalStartTime = 0;

    // 狀態機處理：由後端事件驅動
    function applyState(data) {
      if (!data || data.type === 'PING') return;
      if (audioCtx.state === 'suspended') audioCtx.resume();

      if (data.mode !== undefined && data.mode !== currentGameMode) {
        switchUIMode(data.mode);
      }

      if (data.type === 'START') {
        currentState = STATE_RUNNING;
        localStartTime = performance.now();

        if (currentGameMode === 0) {
          boxTimeLord.className = 'giant-digits font-sci-fi running';
          bottomHint.className = 'bottom-hint';
          bottomHint.innerHTML = '<span>⚡ 計時狂飆中！第 2 下拍擊定格！</span>';
        } else if (currentGameMode === 1) {
          currentHits = (data.h !== undefined) ? data.h : 1;
          boxSingleDigits.innerText = currentHits;
          boxSingleDigits.className = 'single-huge-digits font-sci-fi running';
          bottomHint.className = 'bottom-hint';
          bottomHint.innerHTML = '<span>⚡ 倒數 10 秒！火速狂拍按鍵！！！</span>';
        } else if (currentGameMode === 2) {
          // 閃電對決進入屏息等待
          boxSingleDigits.innerText = 'WAIT...';
          boxSingleDigits.className = 'single-huge-digits font-sci-fi warning';
          targetBanner.innerHTML = '⚠️ 屏息凝神... <strong>搶拍偷跑直接出局！</strong>';
          bottomHint.className = 'bottom-hint locked';
          bottomHint.innerHTML = '<span>⚠️ 等待綠光信號，千萬別搶拍！</span>';
        } else if (currentGameMode === 3) {
          // 小恐龍起跑
          startDinoGame();
        } else if (currentGameMode === 4) {
          // 懸崖勒馬起跑狂飆
          startCliffGame();
        }

        deltaDisplay.innerText = '--';
        deltaDisplay.className = 'delta-display';
        rankTag.innerText = '挑戰進行中...';
        rankTag.className = 'rank-tag';
        playTone(950, 'sine', 0.1, 0.4);
        runLocalClock();
      }
      else if (data.type === 'LIGHTNING_SIGNAL') {
        // 模式 2 綠光信號暴閃！BANG!
        signalStartTime = performance.now();
        boxSingleDigits.classList.add('signaled');
        boxSingleDigits.className = 'single-huge-digits font-sci-fi perfect';
        targetBanner.innerHTML = '⚡⚡ <strong>拔槍！BANG！火速拍擊！</strong> ⚡⚡';
        haloLayer.className = 'celebration-halo halo-bang';
        playTone(1800, 'square', 0.15, 0.6);
      }
      else if (data.type === 'HIT') {
        const h = (data.h !== undefined) ? data.h : data.hits;
        currentHits = Math.max(currentHits, h);
        boxSingleDigits.innerText = currentHits;
        playTone(1000 + Math.min(currentHits * 12, 850), 'sine', 0.025, 0.2);
        triggerHitPulse();
      }
      else if (data.type === 'STOP') {
        currentState = STATE_RESULT;
        if (animFrameId) cancelAnimationFrame(animFrameId);
        boxSingleDigits.classList.remove('signaled');

        haloLayer.className = 'celebration-halo';
        void haloLayer.offsetWidth;

        if (currentGameMode === 0) {
          // 模式 0 停秒結算
          const elapsed = data.elapsed;
          const delta = data.delta;
          const rank = data.rank;
          const absDelta = Math.abs(delta);
          updateDigitSlots(elapsed);

          if (delta === 0) {
            deltaDisplay.innerText = '±0.000s 完美命中！';
            deltaDisplay.className = 'delta-display delta-zero';
            boxTimeLord.className = 'giant-digits font-sci-fi perfect';
            rankTag.className = 'rank-tag perfect';
            haloLayer.classList.add('halo-perfect');
            document.body.classList.add('screen-shake');
            setTimeout(() => document.body.classList.remove('screen-shake'), 350);
            triggerCelebrationFX('perfect');
            playFanfare();
          } else {
            const deltaSec = (absDelta / 1000).toFixed(3);
            const sign = delta < 0 ? '-' : '+';
            deltaDisplay.innerText = `${sign}${deltaSec}s (${delta < 0 ? '快了' : '慢了'})`;
            deltaDisplay.className = absDelta <= 50 ? 'delta-display delta-zero' : (delta < 0 ? 'delta-display delta-fast' : 'delta-display delta-slow');
            boxTimeLord.className = 'giant-digits font-sci-fi';
            rankTag.className = 'rank-tag';
            haloLayer.classList.add(absDelta <= 50 ? 'halo-godlike' : 'halo-master');
            triggerCelebrationFX(absDelta <= 50 ? 'godlike' : 'master');
            playTone(550, 'triangle', 0.2, 0.35);
          }
          rankTag.innerText = rank;
          addRecord(0, elapsed, delta, rank);
        }
        else if (currentGameMode === 1) {
          // 模式 1 手速結算
          const hits = (data.hits !== undefined) ? Math.max(currentHits, data.hits) : ((data.h !== undefined) ? Math.max(currentHits, data.h) : currentHits);
          const cps = (data.cps || (hits / 10.0)).toFixed(1);
          const rank = data.rank;
          boxSingleDigits.innerText = hits;
          targetBanner.innerHTML = '⚡ 時間到！<strong>手速挑戰完成</strong>';
          deltaDisplay.innerText = `${hits} 下 (平均 ${cps} 次/秒)`;
          deltaDisplay.className = 'delta-display delta-zero';
          rankTag.innerText = rank;

          if (hits >= 75) {
            boxSingleDigits.className = 'single-huge-digits font-sci-fi perfect';
            rankTag.className = 'rank-tag perfect';
            haloLayer.classList.add('halo-perfect');
            document.body.classList.add('screen-shake');
            setTimeout(() => document.body.classList.remove('screen-shake'), 350);
            triggerCelebrationFX('perfect');
            playFanfare();
          } else {
            boxSingleDigits.className = 'single-huge-digits font-sci-fi';
            haloLayer.classList.add('halo-godlike');
            triggerCelebrationFX('godlike');
            playTone(660, 'triangle', 0.25, 0.4);
          }
          addRecord(1, hits, cps, rank);
        }
        else if (currentGameMode === 2) {
          // 模式 2 閃電對決結算
          if (data.fault) {
            boxSingleDigits.innerText = 'FOUL!';
            boxSingleDigits.className = 'single-huge-digits font-sci-fi danger';
            targetBanner.innerHTML = '❌ <strong>搶拍違規！信號未響即出手！</strong>';
            deltaDisplay.innerText = '偷跑出局 (0 分)';
            deltaDisplay.className = 'delta-display delta-slow';
            rankTag.innerText = '走火出局 (FAULT)';
            rankTag.className = 'rank-tag danger';
            haloLayer.classList.add('halo-miss');
            playTone(200, 'sawtooth', 0.25, 0.5);

            bottomHint.className = 'bottom-hint wait-reset';
            bottomHint.innerHTML = '<span>❌ 搶拍偷跑！拍擊按鈕立即重來！</span>';
            return; // 立即返回，不鎖定 1 秒！
          } else {
            const reactionMs = data.time;
            const reactSec = (reactionMs / 1000).toFixed(3);
            const rank = data.rank;
            boxSingleDigits.innerText = reactSec + 's';
            targetBanner.innerHTML = '🤠 <strong>拔槍成功！神經極限！</strong>';
            deltaDisplay.innerText = `反應時間: ${reactionMs} 毫秒`;
            deltaDisplay.className = 'delta-display delta-zero';
            rankTag.innerText = rank;

            if (reactionMs <= 220) {
              boxSingleDigits.className = 'single-huge-digits font-sci-fi perfect';
              rankTag.className = 'rank-tag perfect';
              haloLayer.classList.add('halo-perfect');
              document.body.classList.add('screen-shake');
              setTimeout(() => document.body.classList.remove('screen-shake'), 350);
              triggerCelebrationFX('perfect');
              playFanfare();
            } else {
              boxSingleDigits.className = 'single-huge-digits font-sci-fi';
              haloLayer.classList.add('halo-godlike');
              triggerCelebrationFX('godlike');
              playTone(700, 'triangle', 0.2, 0.4);
            }
            addRecord(2, reactionMs, reactSec, rank);
          }
        }

        bottomHint.className = 'bottom-hint locked';
        bottomHint.innerHTML = '<span>⚡ 定格結算中... (1s)</span>';
      }
      else if (data.type === 'DINO_JUMP') {
        if (currentGameMode === 3) {
          dinoJump();
        }
      }
      else if (data.type === 'DINO_RELEASE') {
        if (currentGameMode === 3) {
          dinoRelease();
        }
      }
      else if (data.type === 'BRAKE') {
        if (currentGameMode === 4) {
          brakeCliffGame(data.elapsed);
        }
      }
      else if (data.type === 'CLIFF_TIMEOUT') {
        if (currentGameMode === 4) {
          cliffTimeout();
        }
      }
      else if (data.type === 'STACK_DROP') {
        if (currentGameMode === 5) {
          stackerAction();
        }
      }
      else if (data.type === 'JETPACK_ON') {
        if (currentGameMode === 6) {
          jetpackPress();
        }
      }
      else if (data.type === 'JETPACK_OFF') {
        if (currentGameMode === 6) {
          jetpackRelease();
        }
      }
      else if (data.type === 'VOCAB_BTN') {
        if (currentGameMode === 7 || currentGameMode === 8) {
          vocabHandleAction(data.seed);
        }
      }
      else if (data.type === 'WAIT_RESET') {
        bottomHint.className = 'bottom-hint wait-reset';
        bottomHint.innerHTML = '<span>🔄 拍擊按鈕 歸零準備</span>';
      }
      else if (data.type === 'RESET') {
        currentState = STATE_READY;
        currentHits = 0;
        if (animFrameId) cancelAnimationFrame(animFrameId);
        switchUIMode(currentGameMode);
      }
    }

    function openRecordsDrawer() {
      closeAllDrawers();
      renderDrawer();
      recordsDrawer.classList.add('open');
    }
    function openWifiDrawer() {
      if (!isHostUnlocked) {
        showToast('🔒 觀賽模式已鎖定設定，請先解鎖主控權限！');
        openUnlockModal();
        return;
      }
      closeAllDrawers();
      checkWifiStatus();
      wifiDrawer.classList.add('open');
    }
    function closeAllDrawers() {
      recordsDrawer.classList.remove('open');
      wifiDrawer.classList.remove('open');
      const unlockModal = document.getElementById('unlockModal');
      if (unlockModal) unlockModal.classList.remove('open');
      const modeDrawer = document.getElementById('modeDrawer');
      if (modeDrawer) modeDrawer.classList.remove('open');
    }

    function copyTextQuick(txt) {
      if (navigator.clipboard && navigator.clipboard.writeText) {
        navigator.clipboard.writeText(txt).then(() => showToast('📋 已複製：' + txt)).catch(() => {});
      } else {
        const ta = document.createElement('textarea');
        ta.value = txt; document.body.appendChild(ta); ta.select();
        try { document.execCommand('copy'); showToast('📋 已複製：' + txt); } catch(e) {}
        document.body.removeChild(ta);
      }
    }

    function checkWifiStatus() {
      fetch('/api/wifi/status')
        .then(r => r.json())
        .then(d => {
          if (d.chip_id) {
            deviceChipId = d.chip_id.toUpperCase();
          }
          const box = document.getElementById('wifiStatusBox');
          const flashMb = d.flash_kb ? (d.flash_kb / 1024).toFixed(1) + ' MB' : '?';
          const otaFree = d.free_sketch_kb !== undefined ? d.free_sketch_kb + ' KB' : '?';
          const heapKb = d.heap !== undefined ? Math.round(d.heap / 1024) + ' KB' : '?';
          const blkKb = d.max_blk !== undefined ? Math.round(d.max_blk / 1024) + ' KB' : '?';
          const lastErr = d.last_ota_err || '尚無紀錄';
          const errColor = (lastErr === '尚無紀錄') ? 'var(--muted)' : (lastErr.indexOf('成功') >= 0 ? 'var(--green)' : '#ff6b6b');
          const diagHtml = `
            <div style="margin-top:10px; padding-top:8px; border-top:1px dashed rgba(255,255,255,0.18); font-size:0.76rem; color:var(--muted); line-height:1.55; font-family:monospace; word-break:break-all;">
              <div>💾 Flash: <strong style="color:var(--text);">${flashMb}</strong> (OTA區 ${otaFree}) · RAM ${heapKb} (連續 ${blkKb})</div>
              <div>📡 記憶SSID: <strong style="color:var(--text);">${d.saved_ssid || '無'}</strong>${d.connected ? ` · 訊號 ${d.rssi} dBm` : ''}</div>
              <div>🩺 上次長按OTA: <strong style="color:${errColor};">${lastErr}</strong></div>
            </div>
          `;
          if (d.connected) {
            btnWifi.classList.add('online');
            btnWifi.innerHTML = '🌐 Wi-Fi: ' + d.ssid;
            const ipUrl = 'http://' + d.ip + '/';
            const mdnsUrl = 'http://' + d.mdns + '/';
            box.innerHTML = `
              <div style="color:var(--green); font-weight:800; margin-bottom:8px;">✅ 已連線外部 Wi-Fi: <strong>${d.ssid}</strong></div>
              <div style="display:flex; flex-direction:column; gap:8px;">
                <div style="display:flex; gap:6px; align-items:center;">
                  <a href="${ipUrl}" style="flex:1; display:flex; align-items:center; justify-content:center; gap:6px; padding:10px 12px; border-radius:10px; background:linear-gradient(135deg,#00ff87,#00f2fe); color:#000; font-weight:900; font-size:0.95rem; text-decoration:none; letter-spacing:0.5px;">
                    🚀 直接開啟 ${ipUrl}
                  </a>
                  <button class="pill-btn" style="padding:10px 10px;" onclick="copyTextQuick('${ipUrl}')" title="複製 IP 網址">📋</button>
                </div>
                <div style="display:flex; gap:6px; align-items:center;">
                  <a href="${mdnsUrl}" style="flex:1; display:flex; align-items:center; justify-content:center; gap:6px; padding:8px 12px; border-radius:10px; background:rgba(0,242,254,0.16); border:1px solid var(--cyan); color:var(--cyan); font-weight:800; font-size:0.88rem; text-decoration:none;">
                    🔗 直接開啟 ${mdnsUrl}
                  </a>
                  <button class="pill-btn" style="padding:8px 10px;" onclick="copyTextQuick('${mdnsUrl}')" title="複製 mDNS 網址">📋</button>
                </div>
              </div>
              <div style="font-size:0.75rem; color:var(--muted); margin-top:8px; line-height:1.45;">
                💡 請將平板 / 手機 Wi-Fi 切回「<strong>${d.ssid}</strong>」後，直接點上方按鈕即可無痛跳轉，免手打網址！
              </div>
              ${diagHtml}
            `;
          } else {
            btnWifi.classList.remove('online');
            btnWifi.innerHTML = '🌐 網路與雲端';
            const apUrl = 'http://' + d.ap_ip + '/';
            box.innerHTML = `
              <div style="color:var(--gold); font-weight:700; margin-bottom:6px;">⚠️ 尚未連接外部 Wi-Fi</div>
              <a href="${apUrl}" style="display:inline-flex; align-items:center; gap:4px; color:var(--cyan); font-weight:800; text-decoration:underline;">
                本機熱點保底: ${apUrl}
              </a>
              <div style="font-size:0.75rem; color:var(--muted); margin-top:4px;">請在下方設定連上教室/手機熱點，即可讓其他電腦存取或進行雲端更新。</div>
              ${diagHtml}
            `;
          }
        })
        .catch(() => {});
    }

    function scanWifi() {
      const select = document.getElementById('wifiSelect');
      select.style.display = 'block';
      select.innerHTML = '<option value="">掃描中，請稍候...</option>';
      fetch('/api/wifi/scan')
        .then(r => r.json())
        .then(list => {
          select.innerHTML = '<option value="">-- 請選擇 Wi-Fi 熱點 --</option>';
          list.forEach(item => {
            if (item.ssid) {
              const opt = document.createElement('option');
              opt.value = item.ssid;
              opt.innerText = item.ssid + ' (' + item.rssi + 'dBm)';
              select.appendChild(opt);
            }
          });
        })
        .catch(() => { select.innerHTML = '<option value="">掃描失敗，請手動輸入</option>'; });
    }

    function selectSsid(sel) {
      if (sel.value) document.getElementById('wifiSsid').value = sel.value;
    }

    function connectWifi() {
      const ssid = document.getElementById('wifiSsid').value.trim();
      const pass = document.getElementById('wifiPass').value;
      if (!ssid) return alert('請輸入或選擇 Wi-Fi 名稱！');
      const box = document.getElementById('wifiStatusBox');
      box.innerHTML = '<div style="color:var(--cyan);">正在嘗試連線至 ' + ssid + '... 請稍候 10 秒後檢查狀態</div>';
      const body = new URLSearchParams();
      body.append('ssid', ssid);
      body.append('pass', pass);
      fetch('/api/wifi/connect', { method: 'POST', body: body })
        .then(r => r.json())
        .then(() => {
          setTimeout(checkWifiStatus, 3000);
          setTimeout(checkWifiStatus, 6000);
          setTimeout(checkWifiStatus, 9500);
        })
        .catch(() => alert('發送連線指令失敗'));
    }

    function setCloudUrl(type) {
      document.getElementById('cloudOtaUrl').value = 'https://raw.githubusercontent.com/eric-aicode/aiot/main/Project_10SecChallenge/firmware_10SecChallenge.bin';
    }

    function handleFileChosen(input) {
      if (input.files && input.files[0]) {
        const file = input.files[0];
        document.getElementById('localFileName').innerText = file.name + ` (${(file.size/1024).toFixed(0)} KB)`;
        document.getElementById('btnUploadLocal').style.display = 'inline-flex';
      }
    }

    function uploadBinaryToESP(blob, filename = 'firmware.bin') {
      const pContainer = document.getElementById('otaProgressContainer');
      const stageText = document.getElementById('otaStageText');
      const percentText = document.getElementById('otaPercentText');
      const pBar = document.getElementById('otaProgressBar');
      const detailText = document.getElementById('otaDetailText');

      pContainer.style.display = 'flex';
      stageText.innerText = '🚀 正在寫入 ESP8266 Flash...';
      stageText.style.color = 'var(--cyan)';
      percentText.innerText = '0%';
      pBar.style.width = '0%';
      detailText.innerText = `準備傳輸 ${(blob.size / 1024).toFixed(1)} KB...`;

      const formData = new FormData();
      formData.append('firmware', blob, filename);

      const xhr = new XMLHttpRequest();
      xhr.open('POST', '/update');

      xhr.upload.onprogress = function(e) {
        if (e.lengthComputable) {
          const pct = Math.round((e.loaded / e.total) * 100);
          pBar.style.width = pct + '%';
          percentText.innerText = pct + '%';
          detailText.innerText = `已寫入 ${(e.loaded / 1024).toFixed(1)} / ${(e.total / 1024).toFixed(1)} KB`;
        }
      };

      xhr.onload = function() {
        if (xhr.status === 200) {
          pBar.style.width = '100%';
          percentText.innerText = '100%';
          stageText.innerText = '✅ 韌體升級完成！';
          stageText.style.color = 'var(--green)';

          let count = 5;
          detailText.innerHTML = `<strong style="color:var(--gold);">板子正在重開機！${count} 秒後自動重新整理網頁...</strong>`;
          const timer = setInterval(() => {
            count--;
            if (count <= 0) {
              clearInterval(timer);
              window.location.reload();
            } else {
              detailText.innerHTML = `<strong style="color:var(--gold);">板子正在重開機！${count} 秒後自動重新整理網頁...</strong>`;
            }
          }, 1000);
        } else {
          stageText.innerText = '❌ 寫入失敗: HTTP ' + xhr.status;
          stageText.style.color = 'var(--red)';
          detailText.innerText = xhr.responseText || '傳輸被中斷或板子拒絕寫入';
        }
      };

      xhr.onerror = function() {
        stageText.innerText = '❌ 寫入連線失敗！';
        stageText.style.color = 'var(--red)';
        detailText.innerText = '請確認板子未斷電且 Wi-Fi 連線正常';
      };

      xhr.send(formData);
    }

    function uploadLocalFile() {
      const fileInput = document.getElementById('localBinFile');
      if (!fileInput.files || !fileInput.files[0]) return alert('請先選擇 .bin 檔案！');
      if (!confirm(`即將將「${fileInput.files[0].name}」寫入板子，過程中請勿拔除電源。確定繼續？`)) return;
      uploadBinaryToESP(fileInput.files[0], fileInput.files[0].name);
    }

    function startSmartCloudOTA() {
      const url = document.getElementById('cloudOtaUrl').value.trim();
      if (!url) return alert('請輸入韌體下載網址！');
      if (!confirm('即將從雲端下載最新韌體並即時寫入板子，過程中請勿關閉網頁或拔除電源。確定繼續？')) return;

      const pContainer = document.getElementById('otaProgressContainer');
      const stageText = document.getElementById('otaStageText');
      const percentText = document.getElementById('otaPercentText');
      const pBar = document.getElementById('otaProgressBar');
      const detailText = document.getElementById('otaDetailText');

      pContainer.style.display = 'flex';
      stageText.innerText = '📥 正在從雲端載入韌體檔案...';
      stageText.style.color = 'var(--cyan)';
      percentText.innerText = '連線中...';
      pBar.style.width = '20%';
      detailText.innerText = '正在連線遠端伺服器 (GitHub)...';

      fetch(url)
        .then(res => {
          if (!res.ok) throw new Error('雲端載點回應 HTTP ' + res.status);
          pBar.style.width = '60%';
          detailText.innerText = '下載成功，正在解碼二進制檔案...';
          return res.blob();
        })
        .then(blob => {
          pBar.style.width = '100%';
          detailText.innerText = `檔案取得成功 (${(blob.size / 1024).toFixed(1)} KB)！即刻啟動 Flash 寫入...`;
          setTimeout(() => {
            uploadBinaryToESP(blob, 'firmware_10SecChallenge.bin');
          }, 300);
        })
        .catch(err => {
          stageText.innerText = '⚠️ 瀏覽器直連受限，切換由板子端下載...';
          stageText.style.color = 'var(--gold)';
          detailText.innerText = '正在請板子後端直接下載: ' + err.message;

          const body = new URLSearchParams();
          body.append('url', url);
          fetch('/api/ota/cloud', { method: 'POST', body: body })
            .then(r => r.text())
            .then(msg => {
              detailText.innerText = msg;
            })
            .catch(e => {
              stageText.innerText = '❌ 雲端更新失敗';
              stageText.style.color = 'var(--red)';
              detailText.innerText = e.message;
            });
        });
    }

    // 4 個模式獨立排行榜
    function addRecord(mode, p1, p2, rank) {
      const key = MODES[mode].lbKey;
      let lb = JSON.parse(localStorage.getItem(key) || '[]');
      const nowStr = new Date().toLocaleTimeString('zh-TW', { hour12: false });

      if (mode === 0) { // 停秒
        lb.push({ time: (p1/1000).toFixed(3), delta: (p2/1000).toFixed(3), absDelta: Math.abs(p2), rank: rank, timeStr: nowStr });
        lb.sort((a,b) => a.absDelta - b.absDelta);
      } else if (mode === 1) { // 手速
        lb.push({ hits: p1, cps: p2, rank: rank, timeStr: nowStr });
        lb.sort((a,b) => b.hits - a.hits);
      } else if (mode === 2) { // 閃電對決 (毫秒越短越好)
        lb.push({ reactMs: p1, reactSec: p2, rank: rank, timeStr: nowStr });
        lb.sort((a,b) => a.reactMs - b.reactMs);
      } else if (mode === 3) { // 離線小恐龍 (得分越高越好)
        lb.push({ score: p1, rank: p2, timeStr: nowStr });
        lb.sort((a,b) => b.score - a.score);
      } else if (mode === 4) { // 懸崖勒馬 (公分越短越好，墜崖排最後)
        lb.push({ distCm: p1, status: p2, rank: rank, timeStr: nowStr });
        lb.sort((a,b) => {
          if (a.status === 'BUSTED' && b.status !== 'BUSTED') return 1;
          if (a.status !== 'BUSTED' && b.status === 'BUSTED') return -1;
          return parseFloat(a.distCm) - parseFloat(b.distCm);
        });
      } else if (mode === 5) { // 摩天疊疊樂 (層數越高越好)
        lb.push({ floors: p1, perfects: p2, rank: rank, timeStr: nowStr });
        lb.sort((a,b) => b.floors - a.floors || b.perfects - a.perfects);
      } else if (mode === 6) { // 噴射背包穿洞 (分數越高越好)
        lb.push({ score: p1, rank: p2, timeStr: nowStr });
        lb.sort((a,b) => b.score - a.score);
      } else if (mode === 7 || mode === 8) { // 英文單字競技 (答對題數越高越好)
        lb.push({ score: p1, meta: p2, rank: rank, timeStr: nowStr });
        lb.sort((a,b) => b.score - a.score);
      }

      if (lb.length > 5) lb = lb.slice(0, 5);
      localStorage.setItem(key, JSON.stringify(lb));
    }

    function renderDrawer() {
      const m = MODES[currentGameMode];
      let lb = JSON.parse(localStorage.getItem(m.lbKey) || '[]');
      drawerTitle.innerText = m.lbTitle;

      if (lb.length === 0) {
        drawerRecords.innerHTML = '<div style="text-align:center; color:var(--muted); padding:20px;">尚無紀錄，快拍下按鈕挑戰！</div>';
        return;
      }
      let html = '';
      lb.forEach((r, idx) => {
        const medal = idx === 0 ? '🥇' : idx === 1 ? '🥈' : idx === 2 ? '🥉' : `#${idx+1}`;
        if (currentGameMode === 0) {
          const color = r.delta == 0 ? 'var(--green)' : r.delta < 0 ? 'var(--cyan)' : 'var(--red)';
          const sign = r.delta > 0 ? '+' : '';
          html += `
            <div class="record-item">
              <span style="font-weight:900; color:var(--gold); width:28px;">${medal}</span>
              <span style="font-family:'Orbitron'; font-weight:700;">${r.time}s</span>
              <span style="font-family:'Orbitron'; color:${color}; font-size:0.85rem;">${sign}${r.delta}s</span>
              <span style="font-size:0.75rem; color:var(--muted);">${r.timeStr}</span>
            </div>`;
        } else if (currentGameMode === 1) {
          html += `
            <div class="record-item">
              <span style="font-weight:900; color:var(--gold); width:28px;">${medal}</span>
              <span style="font-family:'Orbitron'; font-weight:900; color:var(--green);">${r.hits} 下</span>
              <span style="font-family:'Orbitron'; font-size:0.85rem; color:var(--cyan);">${r.cps} 次/秒</span>
              <span style="font-size:0.75rem; color:var(--muted);">${r.timeStr}</span>
            </div>`;
        } else if (currentGameMode === 2) {
          html += `
            <div class="record-item">
              <span style="font-weight:900; color:var(--gold); width:28px;">${medal}</span>
              <span style="font-family:'Orbitron'; font-weight:900; color:var(--cyan);">${r.reactSec} 秒</span>
              <span style="font-family:'Orbitron'; font-size:0.85rem; color:var(--gold);">${r.reactMs}ms (${r.rank})</span>
              <span style="font-size:0.75rem; color:var(--muted);">${r.timeStr}</span>
            </div>`;
        } else if (currentGameMode === 3) {
          html += `
            <div class="record-item">
              <span style="font-weight:900; color:var(--gold); width:28px;">${medal}</span>
              <span style="font-family:'Orbitron'; font-weight:900; color:var(--cyan);">${r.score} 分</span>
              <span style="font-family:'Orbitron'; font-size:0.85rem; color:var(--green);">${r.rank}</span>
              <span style="font-size:0.75rem; color:var(--muted);">${r.timeStr}</span>
            </div>`;
        } else if (currentGameMode === 4) {
          const isBusted = r.status === 'BUSTED';
          const distColor = isBusted ? 'var(--red)' : parseFloat(r.distCm) <= 5 ? 'var(--gold)' : 'var(--cyan)';
          const text = isBusted ? '💥 墜崖粉碎' : `${r.distCm} cm`;
          html += `
            <div class="record-item">
              <span style="font-weight:900; color:var(--gold); width:28px;">${medal}</span>
              <span style="font-family:'Orbitron'; font-weight:900; color:${distColor};">${text}</span>
              <span style="font-family:'Orbitron'; font-size:0.85rem; color:var(--green);">${r.rank}</span>
              <span style="font-size:0.75rem; color:var(--muted);">${r.timeStr}</span>
            </div>`;
        } else if (currentGameMode === 5) {
          html += `
            <div class="record-item">
              <span style="font-weight:900; color:var(--gold); width:28px;">${medal}</span>
              <span style="font-family:'Orbitron'; font-weight:900; color:var(--green);">${r.floors} 層</span>
              <span style="font-family:'Orbitron'; font-size:0.82rem; color:var(--gold);">✨${r.perfects || 0}完美 · ${r.rank}</span>
              <span style="font-size:0.75rem; color:var(--muted);">${r.timeStr}</span>
            </div>`;
        } else if (currentGameMode === 6) {
          html += `
            <div class="record-item">
              <span style="font-weight:900; color:var(--gold); width:28px;">${medal}</span>
              <span style="font-family:'Orbitron'; font-weight:900; color:var(--cyan);">${r.score} m</span>
              <span style="font-family:'Orbitron'; font-size:0.85rem; color:var(--green);">${r.rank}</span>
              <span style="font-size:0.75rem; color:var(--muted);">${r.timeStr}</span>
            </div>`;
        } else if (currentGameMode === 7 || currentGameMode === 8) {
          html += `
            <div class="record-item">
              <span style="font-weight:900; color:var(--gold); width:28px;">${medal}</span>
              <span style="font-family:'Orbitron'; font-weight:900; color:var(--green);">${r.score} 題</span>
              <span style="font-size:0.8rem; color:var(--cyan);">${r.meta || ''}</span>
              <span style="font-size:0.75rem; color:var(--muted);">${r.timeStr}</span>
            </div>`;
        }
      });
      drawerRecords.innerHTML = html;
    }

    function clearLeaderboard() {
      const key = MODES[currentGameMode].lbKey;
      if (confirm('確定清空當前模式英雄榜嗎？')) {
        localStorage.removeItem(key);
        renderDrawer();
      }
    }

    // ==========================================================================
    // 🦖 經典單鍵離線小恐龍 (1:1 原版 Google Chrome T-Rex Runner 像素重現)
    // ==========================================================================
    const dinoCanvas = document.getElementById('dinoCanvas');
    const dinoCtx = dinoCanvas ? dinoCanvas.getContext('2d') : null;
    const dinoHighScoreEl = document.getElementById('dinoHighScore');
    const dinoCurrentScoreEl = document.getElementById('dinoCurrentScore');
    const boxDino = document.getElementById('boxDino');

    let dinoHiScore = parseInt(localStorage.getItem('dino10s_hi') || '0', 10);
    let dinoScore = 0;
    let dinoSpeed = 3.6;       // 🐣 起跑初始速度超親民 (由易到難，讓所有人都能上手)
    let isDinoRunning = false;
    let isDinoOver = false;
    let dinoGameOverTime = 0;
    let dinoLoopId = null;

    const GROUND_Y = 195;

    // 🦖 Google Chrome 原版 1:1 像素級小恐龍 (44 x 47)
    const dino = {
      x: 55,
      y: GROUND_Y - 47,
      w: 44,
      h: 47,
      vy: 0,
      gravity: 0.58,           // 輕盈自然的重力
      jumpForce: -12.0,        // 完美蓄力滯空跳躍 (長按大跳)
      isGrounded: true,
      legFrame: 0,
      draw: function(ctx) {
        ctx.save();
        ctx.fillStyle = '#acacac'; // Chrome 原版經典灰

        const x = Math.round(this.x);
        const y = Math.round(this.y);

        // --- 1. 頭部與吻部 ---
        ctx.fillRect(x + 22, y + 0, 20, 2);
        ctx.fillRect(x + 20, y + 2, 24, 2);
        ctx.fillRect(x + 20, y + 4, 24, 8); // 主頭部
        ctx.fillRect(x + 22, y + 12, 22, 2);
        ctx.fillRect(x + 22, y + 14, 16, 2); // 上顎
        ctx.fillRect(x + 22, y + 16, 12, 2);

        // 眼睛
        if (isDinoOver) {
          // 死掉時：經典 Chrome 放大震驚圓眼
          ctx.fillStyle = '#202124';
          ctx.fillRect(x + 24, y + 4, 5, 5);
          ctx.fillStyle = '#acacac';
          ctx.fillRect(x + 25, y + 5, 3, 3);
        } else {
          // 正常眼睛：白瞳＋黑色眼珠
          ctx.fillStyle = '#202124';
          ctx.fillRect(x + 24, y + 4, 4, 4);
          ctx.fillStyle = '#ffffff';
          ctx.fillRect(x + 24, y + 4, 2, 2);
          ctx.fillStyle = '#acacac';
        }

        // 嘴巴開咬牙縫線
        ctx.fillStyle = '#202124';
        ctx.fillRect(x + 36, y + 10, 8, 2);
        ctx.fillStyle = '#acacac';

        // --- 2. 前肢手手 ---
        ctx.fillRect(x + 32, y + 20, 4, 2);
        ctx.fillRect(x + 34, y + 22, 2, 4);

        // --- 3. 軀幹與脊背 ---
        ctx.fillRect(x + 18, y + 14, 4, 4);
        ctx.fillRect(x + 16, y + 16, 4, 4);
        ctx.fillRect(x + 12, y + 18, 18, 14);
        ctx.fillRect(x + 10, y + 20, 20, 10);

        // --- 4. 尾巴 ---
        ctx.fillRect(x + 6, y + 22, 6, 8);
        ctx.fillRect(x + 2, y + 24, 6, 6);
        ctx.fillRect(x + 0, y + 26, 4, 4);

        // --- 5. 雙腳步態 (Chrome 經典 2-Frame 奔跑動畫) ---
        if (!this.isGrounded) {
          // 跳躍空中：雙腿向後縮合
          ctx.fillRect(x + 14, y + 32, 4, 8);
          ctx.fillRect(x + 22, y + 32, 4, 8);
          ctx.fillRect(x + 14, y + 40, 6, 2);
          ctx.fillRect(x + 22, y + 40, 6, 2);
        } else if (isDinoOver) {
          // 死亡定格步態
          ctx.fillRect(x + 14, y + 32, 4, 10);
          ctx.fillRect(x + 14, y + 42, 6, 2);
          ctx.fillRect(x + 24, y + 32, 4, 6);
          ctx.fillRect(x + 24, y + 38, 4, 4);
        } else {
          // 奔跑中：左腳下蹬 vs 右腳下蹬
          if (this.legFrame < 6) {
            // 左腳直立蹬地
            ctx.fillRect(x + 14, y + 32, 4, 13);
            ctx.fillRect(x + 14, y + 45, 6, 2);
            // 右腳收起彎折
            ctx.fillRect(x + 24, y + 32, 4, 6);
            ctx.fillRect(x + 24, y + 38, 4, 2);
          } else {
            // 左腳收起彎折
            ctx.fillRect(x + 14, y + 32, 4, 6);
            ctx.fillRect(x + 14, y + 38, 4, 2);
            // 右腳直立蹬地
            ctx.fillRect(x + 24, y + 32, 4, 13);
            ctx.fillRect(x + 24, y + 45, 6, 2);
          }
        }
        ctx.restore();
      }
    };

    // 障礙物與場景物件
    let obstacles = [];
    let clouds = [
      { x: 100, y: 35, s: 0.3 },
      { x: 350, y: 55, s: 0.5 },
      { x: 620, y: 28, s: 0.4 }
    ];
    let groundOffset = 0;
    let lastMilestone = 0;

    // 🌵 Google Chrome 官方 1:1 小仙人掌 (17 x 35) - 左高右低經典不對稱分支
    function drawSmallCactus(ctx, x, y) {
      ctx.save();
      ctx.fillStyle = '#acacac';
      // 主幹
      ctx.fillRect(x + 5, y + 0, 6, 35);
      ctx.fillRect(x + 6, y + 0, 4, 1);
      // 左側高分支
      ctx.fillRect(x + 0, y + 8, 5, 4);
      ctx.fillRect(x + 0, y + 4, 4, 12);
      // 右側低分支
      ctx.fillRect(x + 11, y + 14, 5, 4);
      ctx.fillRect(x + 13, y + 10, 4, 12);
      ctx.restore();
    }

    // 🌵 Google Chrome 官方 1:1 大仙人掌 (25 x 50)
    function drawLargeCactus(ctx, x, y) {
      ctx.save();
      ctx.fillStyle = '#acacac';
      // 主幹
      ctx.fillRect(x + 8, y + 0, 9, 50);
      // 左側分支
      ctx.fillRect(x + 0, y + 14, 8, 5);
      ctx.fillRect(x + 0, y + 8, 5, 18);
      // 右側分支
      ctx.fillRect(x + 17, y + 22, 8, 5);
      ctx.fillRect(x + 20, y + 14, 5, 18);
      ctx.restore();
    }

    // 🦅 Google Chrome 官方 1:1 翼龍 (40 x 30) - 雙翅膀扇動
    function drawPterodactyl(ctx, x, y, wingUp) {
      ctx.save();
      ctx.fillStyle = '#acacac';
      // 身體與嘴喙
      ctx.fillRect(x + 12, y + 10, 18, 8);
      ctx.fillRect(x + 0, y + 12, 12, 4); // 長長尖嘴
      // 眼睛
      ctx.fillStyle = '#202124';
      ctx.fillRect(x + 10, y + 11, 2, 2);
      ctx.fillStyle = '#acacac';
      // 尾翼
      ctx.fillRect(x + 30, y + 12, 8, 4);

      // 翅膀拍動
      if (wingUp) {
        ctx.fillRect(x + 14, y - 8, 8, 18);
        ctx.fillRect(x + 18, y - 16, 5, 9);
      } else {
        ctx.fillRect(x + 14, y + 16, 8, 16);
        ctx.fillRect(x + 18, y + 24, 5, 9);
      }
      ctx.restore();
    }

    function initDinoGame() {
      if (dinoLoopId) cancelAnimationFrame(dinoLoopId);
      isDinoRunning = false;
      isDinoOver = false;
      dinoScore = 0;
      dinoSpeed = 3.6;          // 起跑慢速
      lastMilestone = 0;
      obstacles = [];
      dino.y = GROUND_Y - 47;
      dino.vy = 0;
      dino.isGrounded = true;

      updateDinoScoreBoard();
      drawDinoScene();

      if (dinoCtx) {
        dinoCtx.save();
        dinoCtx.fillStyle = '#acacac';
        dinoCtx.font = 'bold 18px "Share Tech Mono", monospace';
        dinoCtx.textAlign = 'center';
        dinoCtx.fillText('拍擊實體大按鈕 或 點擊螢幕 開始起跑！', 400, 110);
        dinoCtx.restore();
      }

      bottomHint.className = 'bottom-hint';
      bottomHint.innerHTML = '<span>🦖 拍擊實體大按鈕起跑跳躍！</span>';
    }

    const FIXED_STEP_MS = 1000 / 60; // 🔒 跨載具 60Hz 固定物理步長 (16.6667ms，徹底消除 30Hz/60Hz/120Hz 差異)
    let dinoLastFrameTime = 0;
    let dinoAccumulator = 0;

    function startDinoGame() {
      isDinoRunning = true;
      isDinoOver = false;
      dinoScore = 0;
      dinoSpeed = 3.6;
      lastMilestone = 0;
      obstacles = [];
      dino.y = GROUND_Y - 47;
      dino.vy = 0;
      dino.isGrounded = true;
      dinoLastFrameTime = performance.now();
      dinoAccumulator = 0;

      bottomHint.className = 'bottom-hint';
      bottomHint.innerHTML = '<span>⚡ 慢速起跑奔馳中！拍擊按鈕跳躍！</span>';
      playTone(650, 'square', 0.05, 0.35);

      if (dinoLoopId) cancelAnimationFrame(dinoLoopId);
      dinoLoop();
    }

    function dinoJump() {
      if (currentGameMode !== 3) return;
      if (isDinoOver || !isDinoRunning) {
        if (isDinoOver && (performance.now() - dinoGameOverTime < 500)) return; // 死亡 500ms 內防誤觸重開
        startDinoGame();
        return;
      }
      if (dino.isGrounded) {
        dino.vy = dino.jumpForce;
        dino.isGrounded = false;
        playTone(600, 'square', 0.05, 0.3);
      }
    }

    function dinoRelease() {
      if (currentGameMode !== 3 || !isDinoRunning || isDinoOver) return;
      // 🦖 可變跳躍高度機制：若小恐龍正處於急速上升階段 (vy < -4.0)，放開時截斷垂直速度
      // 輕按 = 小跳 (跳高約 38px 快速著地，靈活閃避單棵仙人掌)
      // 長按按住 = 大跳 (跳高達 120px 充分滯空，飛越大型連體障礙物)
      if (dino.vy < -4.0) {
        dino.vy = -4.0;
      }
    }

    function updateDinoScoreBoard() {
      const padHi = String(dinoHiScore).padStart(5, '0');
      const padCur = String(Math.floor(dinoScore)).padStart(5, '0');
      if (dinoHighScoreEl) dinoHighScoreEl.innerText = padHi;
      if (dinoCurrentScoreEl) dinoCurrentScoreEl.innerText = padCur;
    }

    function spawnObstacle() {
      // 根據分數由易到難動態解鎖障礙物組合
      if (dinoScore < 150) {
        // 第一階段 (0~150分)：超友善練習期，只有單棵小仙人掌
        obstacles.push({ type: 'c_small', x: 820, y: GROUND_Y - 35, w: 17, h: 35 });
      } else if (dinoScore < 350) {
        // 第二階段 (150~350分)：小仙人掌與大仙人掌交替
        if (Math.random() < 0.6) {
          obstacles.push({ type: 'c_small', x: 820, y: GROUND_Y - 35, w: 17, h: 35 });
        } else {
          obstacles.push({ type: 'c_big', x: 820, y: GROUND_Y - 50, w: 25, h: 50 });
        }
      } else if (dinoScore < 600) {
        // 第三階段 (350~600分)：加入雙連小仙人掌與低飛翼龍
        const r = Math.random();
        if (r < 0.25) {
          obstacles.push({ type: 'ptero', x: 820, y: 138, w: 38, h: 30, wingFrame: 0 });
        } else if (r < 0.55) {
          obstacles.push({ type: 'c_double', x: 820, y: GROUND_Y - 35, w: 34, h: 35 });
        } else if (r < 0.8) {
          obstacles.push({ type: 'c_big', x: 820, y: GROUND_Y - 50, w: 25, h: 50 });
        } else {
          obstacles.push({ type: 'c_small', x: 820, y: GROUND_Y - 35, w: 17, h: 35 });
        }
      } else {
        // 第四階段 (600分以上)：大師級挑戰，翼龍高低飛與各種組合
        const r = Math.random();
        if (r < 0.3) {
          const isLow = Math.random() < 0.65;
          obstacles.push({ type: 'ptero', x: 820, y: isLow ? 138 : 105, w: 38, h: 30, wingFrame: 0 });
        } else if (r < 0.6) {
          obstacles.push({ type: 'c_double', x: 820, y: GROUND_Y - 35, w: 34, h: 35 });
        } else if (r < 0.85) {
          obstacles.push({ type: 'c_big', x: 820, y: GROUND_Y - 50, w: 25, h: 50 });
        } else {
          obstacles.push({ type: 'c_small', x: 820, y: GROUND_Y - 35, w: 17, h: 35 });
        }
      }
    }

    function drawDinoScene() {
      if (!dinoCtx) return;
      // Google 原版暗黑風格背景
      dinoCtx.fillStyle = '#202124';
      dinoCtx.fillRect(0, 0, 800, 240);

      // Google 經典像素白雲
      dinoCtx.save();
      dinoCtx.fillStyle = '#3c4043';
      clouds.forEach(c => {
        dinoCtx.fillRect(c.x, c.y + 6, 46, 12);
        dinoCtx.fillRect(c.x + 8, c.y, 24, 6);
        dinoCtx.fillRect(c.x + 16, c.y - 4, 12, 4);
      });
      dinoCtx.restore();

      // 地面主軸線（Google 灰色 #535353）
      dinoCtx.save();
      dinoCtx.strokeStyle = '#535353';
      dinoCtx.lineWidth = 1.5;
      dinoCtx.beginPath();
      dinoCtx.moveTo(0, GROUND_Y);
      dinoCtx.lineTo(800, GROUND_Y);
      dinoCtx.stroke();

      // 經典路面細碎地平線顆粒與斑紋
      dinoCtx.fillStyle = '#535353';
      for (let i = 0; i < 28; i++) {
        const gx = ((i * 32 - groundOffset) % 800 + 800) % 800;
        if (i % 3 === 0) {
          dinoCtx.fillRect(gx, GROUND_Y + 4, 8, 2);
        } else if (i % 2 === 0) {
          dinoCtx.fillRect(gx, GROUND_Y + 8, 4, 2);
          dinoCtx.fillRect(gx + 12, GROUND_Y + 12, 2, 2);
        } else {
          dinoCtx.fillRect(gx, GROUND_Y + 5, 2, 2);
        }
      }
      dinoCtx.restore();

      // 繪製原汁原味 Google 障礙物
      obstacles.forEach(obs => {
        if (obs.type === 'ptero') {
          obs.wingFrame = (obs.wingFrame + 1) % 16;
          const wingUp = obs.wingFrame < 8;
          drawPterodactyl(dinoCtx, obs.x, obs.y, wingUp);
        } else if (obs.type === 'c_small') {
          drawSmallCactus(dinoCtx, obs.x, obs.y);
        } else if (obs.type === 'c_double') {
          drawSmallCactus(dinoCtx, obs.x, obs.y);
          drawSmallCactus(dinoCtx, obs.x + 17, obs.y);
        } else if (obs.type === 'c_big') {
          drawLargeCactus(dinoCtx, obs.x, obs.y);
        }
      });

      // 繪製 Google 1:1 像素小恐龍本體
      dino.draw(dinoCtx);
    }

    function checkDinoCollision(d, obs) {
      // 貼心碰撞箱優化（避免邊角空氣牆誤判，提升手感）
      const padX = 6;
      const padY = 4;
      return (
        d.x + padX < obs.x + obs.w - 3 &&
        d.x + d.w - padX > obs.x + 3 &&
        d.y + padY < obs.y + obs.h &&
        d.y + d.h - 3 > obs.y
      );
    }

    function endDinoGame() {
      isDinoOver = true;
      isDinoRunning = false;
      dinoGameOverTime = performance.now();
      playTone(150, 'sawtooth', 0.25, 0.5);
      setTimeout(() => playTone(90, 'sawtooth', 0.35, 0.6), 80);
      document.body.classList.add('screen-shake');
      setTimeout(() => document.body.classList.remove('screen-shake'), 350);

      const finalScore = Math.floor(dinoScore);
      if (finalScore > dinoHiScore) {
        dinoHiScore = finalScore;
        localStorage.setItem('dino10s_hi', dinoHiScore.toString());
      }
      updateDinoScoreBoard();

      drawDinoScene();
      if (dinoCtx) {
        dinoCtx.save();
        dinoCtx.fillStyle = 'rgba(32, 33, 36, 0.88)';
        dinoCtx.fillRect(180, 50, 440, 100);
        dinoCtx.strokeStyle = '#535353';
        dinoCtx.lineWidth = 2;
        dinoCtx.strokeRect(180, 50, 440, 100);

        dinoCtx.fillStyle = '#acacac';
        dinoCtx.font = 'bold 26px "Orbitron", monospace';
        dinoCtx.textAlign = 'center';
        dinoCtx.fillText('G A M E   O V E R', 400, 92);

        dinoCtx.fillStyle = '#00f2fe';
        dinoCtx.font = 'bold 16px "Chakra Petch", sans-serif';
        dinoCtx.fillText(`最終得分: ${finalScore} 分  ·  拍擊實體按鈕重新挑戰`, 400, 126);
        dinoCtx.restore();
      }

      let rank = '出師未捷';
      if (finalScore >= 2000) rank = '史前霸主';
      else if (finalScore >= 1200) rank = '跑酷大師';
      else if (finalScore >= 600)  rank = '迅猛龍神';
      else if (finalScore >= 300)  rank = '健步如飛';
      else if (finalScore >= 100)  rank = '新手破殼';

      addRecord(3, finalScore, rank, rank);
      bottomHint.className = 'bottom-hint wait-reset';
      bottomHint.innerHTML = `<span>💥 GAME OVER (${finalScore} 分)！拍擊實體按鈕重新起跑！</span>`;
    }

    function stepDinoPhysics() {
      // 物理跳躍與重力模擬 (固定 60Hz 步長)
      dino.y += dino.vy;
      dino.vy += dino.gravity;
      if (dino.y >= GROUND_Y - 47) {
        dino.y = GROUND_Y - 47;
        dino.vy = 0;
        dino.isGrounded = true;
      }
      dino.legFrame = (dino.legFrame + 1) % 8;

      // 難度梯度演算法：初始速度 3.6 (極好上手反應)，每跑180分平滑微幅加速，封頂 8.8
      dinoSpeed = 3.6 + Math.min(dinoScore / 180, 5.2);
      dinoScore += (dinoSpeed / 3.6) * 0.16;
      groundOffset = (groundOffset + dinoSpeed) % 800;

      // 百分百音效彩蛋
      const curHundred = Math.floor(dinoScore / 100);
      if (curHundred > lastMilestone) {
        lastMilestone = curHundred;
        playTone(987, 'square', 0.08, 0.4);
        setTimeout(() => playTone(1318, 'square', 0.1, 0.45), 90);
      }

      // 雲朵緩速漂移
      clouds.forEach(c => {
        c.x -= c.s * 0.9;
        if (c.x < -60) c.x = 860;
      });

      // 障礙物位移與碰撞偵測
      for (let i = obstacles.length - 1; i >= 0; i--) {
        const obs = obstacles[i];
        obs.x -= dinoSpeed;

        if (checkDinoCollision(dino, obs)) {
          endDinoGame();
          return false;
        }

        if (obs.x + obs.w < -30) {
          obstacles.splice(i, 1);
        }
      }

      // 障礙物生成間隔：分數低時距離超寬 (480~680px)，給予充分跳躍反應時間；高速時逐步縮短
      const minGap = Math.max(300, 500 - (dinoScore * 0.28));
      const lastObs = obstacles[obstacles.length - 1];
      if (!lastObs || (800 - lastObs.x >= minGap + Math.random() * 200)) {
        spawnObstacle();
      }
      return true;
    }

    function dinoLoop() {
      if (!isDinoRunning || currentGameMode !== 3) return;

      const now = performance.now();
      const dt = Math.min(now - dinoLastFrameTime, 100);
      dinoLastFrameTime = now;
      dinoAccumulator += dt;

      while (dinoAccumulator >= FIXED_STEP_MS) {
        if (!stepDinoPhysics()) return;
        dinoAccumulator -= FIXED_STEP_MS;
      }

      updateDinoScoreBoard();
      drawDinoScene();
      dinoLoopId = requestAnimationFrame(dinoLoop);
    }

    // =========================================================================
    // 🏎️ 遊戲 5：懸崖勒馬極限煞車 (Cliff Brake Challenge Engine)
    // =========================================================================
    const cliffCanvas = document.getElementById('cliffCanvas');
    const cliffCtx = cliffCanvas ? cliffCanvas.getContext('2d') : null;
    const cliffBigDist = document.getElementById('cliffBigDist');
    const cliffSubRank = document.getElementById('cliffSubRank');
    const cliffBestDisplay = document.getElementById('cliffBestDisplay');

    let cliffLoopId = null;
    let cliffState = 'READY'; // READY, ACCEL, BRAKING, STOPPED, FALLING
    let cliffStartTime = 0;
    let cliffResetTime = 0;
    let cliffLastFrameTime = 0;
    let cliffAccumulator = 0;
    let cliffHasAuthBrake = false;
    const CLIFF_ROAD_Y = 215;
    const CLIFF_EDGE_X = 860; // 懸崖邊緣位置 (跑道長達 820px)
    const CAR_START_X = 40;   // 起跑線

    // 🔒 確定性加速位置計算：給定 ESP8266 權威毫秒數，所有載具(30Hz/60Hz/120Hz)皆算出完全相同的精準車頭位置與車速！
    function computeCliffAccelAtMs(elapsedMs) {
      let x = CAR_START_X;
      let spd = 0.8;
      const clampedMs = Math.max(0, Math.min(elapsedMs, 3500));
      const fullSteps = Math.floor(clampedMs / FIXED_STEP_MS);
      const frac = (clampedMs - fullSteps * FIXED_STEP_MS) / FIXED_STEP_MS;
      for (let i = 0; i < fullSteps; i++) {
        spd = Math.min(spd + car.accel, car.maxSpeed);
        x += spd;
        if (x + car.w >= CLIFF_EDGE_X) {
          return { x, speed: spd, overEdge: true };
        }
      }
      if (frac > 0) {
        spd = Math.min(spd + car.accel * frac, car.maxSpeed);
        x += spd * frac;
      }
      return { x, speed: spd, overEdge: (x + car.w >= CLIFF_EDGE_X) };
    }

    let cliffBestCm = parseFloat(localStorage.getItem('cliff10s_best') || '999');

    const car = {
      x: CAR_START_X,
      y: CLIFF_ROAD_Y - 24,
      w: 60,
      h: 24,
      speed: 0,
      accel: 0.08,    // 平滑加速曲線，衝刺時間約 2.3~2.6 秒
      maxSpeed: 7.2,  // 極致調校極速，完美平衡速度感與毫秒級反應空間
      angle: 0,
      vy: 0,
      wheelRot: 0,
      teeter: 0,
      finalDistCm: 0,
      finalRank: '',
      isBusted: false
    };

    let cliffSkidMarks = [];
    let cliffSmokes = [];
    let cliffExhaust = [];
    let cliffExplosions = [];
    let cliffRoadOffset = 0;

    function updateCliffBestDisplay() {
      if (cliffBestDisplay) {
        cliffBestDisplay.innerText = cliffBestCm < 990 ? `${cliffBestCm} cm` : '--';
      }
    }

    function initCliffGame() {
      if (cliffLoopId) { cancelAnimationFrame(cliffLoopId); cliffLoopId = null; }
      cliffState = 'READY';
      cliffAccumulator = 0;
      cliffHasAuthBrake = false;
      car.x = CAR_START_X;
      car.y = CLIFF_ROAD_Y - 24;
      car.speed = 0;
      car.angle = 0;
      car.vy = 0;
      car.wheelRot = 0;
      car.teeter = 0;
      car.finalDistCm = 0;
      car.finalRank = '';
      car.isBusted = false;

      cliffSkidMarks = [];
      cliffSmokes = [];
      cliffExhaust = [];
      cliffExplosions = [];
      cliffRoadOffset = 0;

      if (cliffBigDist) {
        cliffBigDist.innerHTML = '--.- <span style="font-size:0.4em; opacity:0.85;">cm</span>';
        cliffBigDist.style.color = '#64748b';
        cliffBigDist.style.textShadow = 'none';
      }
      if (cliffSubRank) cliffSubRank.innerText = '';
      updateCliffBestDisplay();

      bottomHint.className = 'bottom-hint';
      bottomHint.innerHTML = '<span>🏎️ 拍擊按鈕起跑</span>';

      drawCliffScene();
    }

    function startCliffGame() {
      if (currentGameMode !== 4) return;
      if (cliffState === 'ACCEL' || cliffState === 'BRAKING') return;

      cliffStartTime = performance.now();
      cliffLastFrameTime = cliffStartTime;
      cliffAccumulator = 0;
      cliffHasAuthBrake = false;
      car.x = CAR_START_X;
      car.y = CLIFF_ROAD_Y - 24;
      car.speed = 0.8;
      car.angle = 0;
      car.vy = 0;
      car.teeter = 0;
      car.isBusted = false;
      cliffSkidMarks = [];
      cliffSmokes = [];
      cliffExhaust = [];
      cliffExplosions = [];

      cliffState = 'ACCEL';

      if (cliffSubRank) cliffSubRank.innerText = '';
      bottomHint.className = 'bottom-hint';
      bottomHint.innerHTML = '<span>⚠️ 拍擊按鈕急煞！</span>';

      playTone(320, 'sawtooth', 0.15, 0.4);
      setTimeout(() => playTone(540, 'sawtooth', 0.2, 0.4), 100);

      if (cliffLoopId) cancelAnimationFrame(cliffLoopId);
      cliffLoop();
    }

    function brakeCliffGame(authElapsedMs) {
      if (currentGameMode !== 4) return;

      const hasAuth = (typeof authElapsedMs === 'number' && !isNaN(authElapsedMs));
      const wasAlreadyBraking = (cliffState === 'BRAKING' || cliffState === 'FALLING' || cliffState === 'STOPPED');

      if (hasAuth) {
        if (cliffHasAuthBrake || cliffState === 'READY' || cliffState === 'STOPPED') return;
        cliffHasAuthBrake = true;
        // 🎯 跨載具權威校正：直接鎖定 ESP8266 實測毫秒下的精準起煞座標與車速，確保全場所有載具停車距離分毫不差！
        const snap = computeCliffAccelAtMs(authElapsedMs);
        car.x = snap.x;
        car.speed = snap.speed;
        car.y = CLIFF_ROAD_Y - 24;
        car.vy = 0;
        car.angle = 0;
        cliffAccumulator = 0;
        cliffLastFrameTime = performance.now();
        cliffState = snap.overEdge ? 'FALLING' : 'BRAKING';
      } else {
        if (cliffState !== 'ACCEL') return;
        if (performance.now() - cliffStartTime < 180) return;
        cliffState = 'BRAKING';
      }

      if (!wasAlreadyBraking) {
        bottomHint.className = 'bottom-hint';
        bottomHint.innerHTML = '<span>💨 煞車滑行中...</span>';

        // 尖銳刺耳輪胎摩擦音效
        playTone(1800, 'square', 0.12, 0.5);
        setTimeout(() => playTone(1200, 'sawtooth', 0.25, 0.6), 60);
        document.body.classList.add('screen-shake');
        setTimeout(() => document.body.classList.remove('screen-shake'), 200);
      }

      if (!cliffLoopId) {
        cliffLastFrameTime = performance.now();
        cliffLoop();
      }
    }

    function handleCliffTap() {
      if (currentGameMode !== 4) return;
      if (cliffState === 'READY') {
        startCliffGame();
      } else if (cliffState === 'ACCEL') {
        if (performance.now() - cliffStartTime < 250) return; // 忽略過快連擊 (開跑 250ms 防線)
        brakeCliffGame();
      } else if (cliffState === 'STOPPED') {
        if (performance.now() - cliffResetTime < 1000) return; // 1秒慶祝與結算保護
        initCliffGame();
      }
    }

    function cliffTimeout() {
      if (cliffState === 'ACCEL') {
        // 超時未踩煞車，車輛直接失控飛下懸崖
        cliffState = 'FALLING';
      }
    }

    function spawnExplosion(x, y) {
      for (let i = 0; i < 40; i++) {
        const ang = Math.random() * Math.PI * 2;
        const spd = 2 + Math.random() * 8;
        cliffExplosions.push({
          x: x,
          y: y,
          vx: Math.cos(ang) * spd,
          vy: Math.sin(ang) * spd - 3,
          r: 4 + Math.random() * 8,
          color: Math.random() < 0.4 ? '#ff003c' : Math.random() < 0.7 ? '#ff7b00' : '#ffea00',
          life: 0,
          maxLife: 25 + Math.random() * 20
        });
      }
    }

    function stepCliffPhysics() {
      // 物理推進狀態機 (固定 60Hz 步長，全載具完全一致)
      if (cliffState === 'ACCEL') {
        car.speed = Math.min(car.speed + car.accel, car.maxSpeed);
        car.x += car.speed;
        car.wheelRot += car.speed * 0.15;
        cliffRoadOffset = (cliffRoadOffset + car.speed) % 40;

        // 排氣管噴火火焰粒子
        if (Math.random() < 0.7) {
          cliffExhaust.push({
            x: car.x - 4,
            y: car.y + 16 + (Math.random() * 4 - 2),
            vx: -(car.speed * 0.6 + Math.random() * 2),
            vy: (Math.random() - 0.5) * 1.5,
            r: 3 + Math.random() * 3,
            color: Math.random() < 0.6 ? '#00f2fe' : '#ff416c',
            alpha: 1.0
          });
        }

        // 若直接狂飆過頭沒踩煞車 -> 飛出懸崖
        if (car.x + car.w >= CLIFF_EDGE_X) {
          cliffState = 'FALLING';
          car.vy = 0;
        }
      }
      else if (cliffState === 'BRAKING') {
        // 急煞物理：雙階段擬真阻力曲線（前段強抓咬死、末段極細微滑停，真正解鎖 0.1cm 與 0.0cm 極致微距）
        if (car.speed > 2.2) {
          car.speed = car.speed * 0.942 - 0.11; // 輪胎猛烈抓地咬死急煞
        } else {
          car.speed = car.speed * 0.92 - 0.03;  // 末段細膩爬行滑停，精準分割 0.1cm！
        }
        car.wheelRot += car.speed * 0.08;

        if (car.speed > 0.025) {
          car.x += car.speed;
          car.angle = 0.035; // 急煞重心微傾

          // 左右雙輪胎焦黑煞車痕
          cliffSkidMarks.push({
            x: car.x + 10,
            y: CLIFF_ROAD_Y - 2,
            w: Math.max(3, car.speed * 1.2),
            alpha: 0.85
          });
          cliffSkidMarks.push({
            x: car.x + 46,
            y: CLIFF_ROAD_Y - 2,
            w: Math.max(3, car.speed * 1.2),
            alpha: 0.85
          });

          // 輪胎大量冒濃黑白煙
          for (let s = 0; s < 2; s++) {
            cliffSmokes.push({
              x: car.x + (s === 0 ? 10 : 46) + (Math.random() * 6 - 3),
              y: CLIFF_ROAD_Y - 4,
              vx: -(car.speed * 0.3 + Math.random() * 1.5),
              vy: -(Math.random() * 2 + 1),
              r: 4 + Math.random() * 6,
              alpha: 0.8
            });
          }
        } else {
          // 車輛徹底靜止！
          car.speed = 0;
          car.angle = 0;

          // 前輪中心接觸位置為 car.x + 47，車頭保險桿為 car.x + car.w (car.x + 60)
          const frontBumper = car.x + car.w;
          const frontWheelCenter = car.x + 47;

          // 只要前輪中心尚未跌落懸崖 (frontWheelCenter <= CLIFF_EDGE_X - 1)
          if (frontWheelCenter <= CLIFF_EDGE_X - 1) {
            // 🎉 成功煞住！
            cliffState = 'STOPPED';
            cliffResetTime = performance.now();

            let distCm = '0.0';
            if (frontBumper <= CLIFF_EDGE_X) {
              const distPx = CLIFF_EDGE_X - frontBumper;
              distCm = (distPx * 0.18).toFixed(1);
              if (parseFloat(distCm) <= 0.2) distCm = '0.0';
            } else {
              // 車頭已探出懸崖懸空，但前輪依然牢牢咬住崖邊瀝青！
              // 達成特技般的絕對極限「0.0 cm 封神之境」！
              distCm = '0.0';
              car.teeter = 2; // 車頭懸空，觸發驚險懸崖蹺蹺板晃動特效！
            }

            car.finalDistCm = distCm;
            car.isBusted = false;

            if (parseFloat(distCm) <= 1.5) {
              car.teeter = car.teeter || 1;
            }

            let rank = '膽小烏龜';
            const numDist = parseFloat(distCm);
            if (distCm === '0.0') {
              rank = '👑 封神之境';
            } else if (numDist <= 1.5) {
              rank = '🔥 神之腳步';
            } else if (numDist <= 5.0) {
              rank = '⚡ 亡命車神';
            } else if (numDist <= 20.0) {
              rank = '🏎️ 頂級老司機';
            } else if (numDist <= 50.0) {
              rank = '安全駕駛';
            }
            car.finalRank = rank;

            const bestDistNum = parseFloat(cliffBestCm);
            if (numDist < bestDistNum) {
              cliffBestCm = distCm;
              localStorage.setItem('cliff10s_best', cliffBestCm.toString());
              updateCliffBestDisplay();
            }

            playTone(880, 'square', 0.1, 0.4);
            setTimeout(() => playTone(1320, 'square', 0.2, 0.5), 100);
            if (numDist <= 5.0) playFanfare();

            addRecord(4, distCm, 'SAFE', rank);

            if (cliffBigDist) {
              const isEpic = (distCm === '0.0' || numDist <= 5.0);
              cliffBigDist.innerHTML = `${distCm} <span style="font-size:0.4em; opacity:0.9;">cm</span>`;
              cliffBigDist.style.color = isEpic ? '#ffb703' : '#00ff87';
              cliffBigDist.style.textShadow = isEpic ? '0 0 36px rgba(255,183,3,0.75)' : '0 0 30px rgba(0,255,135,0.6)';
            }
            if (cliffSubRank) {
              cliffSubRank.innerText = rank;
              cliffSubRank.style.color = (distCm === '0.0' || numDist <= 5.0) ? '#ffb703' : '#00f2fe';
            }
            bottomHint.className = 'bottom-hint wait-reset';
            bottomHint.innerHTML = '<span>拍擊按鈕再來一局</span>';
          } else {
            // 前輪滑出懸崖，整車失去重心墜入深淵！
            cliffState = 'FALLING';
          }
        }
      }
      else if (cliffState === 'FALLING') {
        // 自由落體墜崖物理
        car.vy += 0.65;
        car.y += car.vy;
        car.x += Math.max(car.speed, 3.2);
        car.angle += 0.06;

        if (car.y >= 280) {
          // 墜入深淵爆炸！
          cliffState = 'STOPPED';
          cliffResetTime = performance.now();
          car.isBusted = true;
          car.finalDistCm = 0;
          car.finalRank = '墜崖 OUT';

          spawnExplosion(Math.min(960, car.x + 20), 250);
          playTone(90, 'sawtooth', 0.4, 0.7);
          setTimeout(() => playTone(60, 'sawtooth', 0.5, 0.8), 80);
          document.body.classList.add('screen-shake');
          setTimeout(() => document.body.classList.remove('screen-shake'), 450);

          addRecord(4, 0, 'BUSTED', '墜崖 OUT');

          if (cliffBigDist) {
            cliffBigDist.innerHTML = '墜崖 OUT';
            cliffBigDist.style.color = '#ff0055';
            cliffBigDist.style.textShadow = '0 0 36px rgba(255,0,85,0.75)';
          }
          if (cliffSubRank) cliffSubRank.innerText = '';
          bottomHint.className = 'bottom-hint wait-reset';
          bottomHint.innerHTML = '<span>拍擊按鈕重回起點</span>';
        }
      }

      // 即時更新巨型剩餘距離數字 (衝刺與急煞過程中即時跳動)
      if (cliffBigDist && (cliffState === 'ACCEL' || cliffState === 'BRAKING')) {
        const livePx = Math.max(0, CLIFF_EDGE_X - (car.x + car.w));
        const liveCm = (livePx * 0.18).toFixed(1);
        cliffBigDist.innerHTML = `${liveCm} <span style="font-size:0.4em; opacity:0.85;">cm</span>`;
        cliffBigDist.style.color = (cliffState === 'BRAKING') ? '#00f2fe' : '#f0f4fc';
        cliffBigDist.style.textShadow = (cliffState === 'BRAKING') ? '0 0 24px rgba(0,242,254,0.55)' : 'none';
      } else if (cliffBigDist && cliffState === 'FALLING') {
        cliffBigDist.innerHTML = '0.0 <span style="font-size:0.4em; opacity:0.85;">cm</span>';
        cliffBigDist.style.color = '#ff0055';
        cliffBigDist.style.textShadow = '0 0 24px rgba(255,0,85,0.6)';
      }

      // 更新煙霧與排氣粒子 (固定 60Hz 步長)
      for (let i = cliffSmokes.length - 1; i >= 0; i--) {
        const p = cliffSmokes[i];
        p.x += p.vx;
        p.y += p.vy;
        p.r += 0.35;
        p.alpha -= 0.035;
        if (p.alpha <= 0) cliffSmokes.splice(i, 1);
      }
      for (let i = cliffExhaust.length - 1; i >= 0; i--) {
        const p = cliffExhaust[i];
        p.x += p.vx;
        p.y += p.vy;
        p.r *= 0.94;
        p.alpha -= 0.06;
        if (p.alpha <= 0 || p.r <= 0.5) cliffExhaust.splice(i, 1);
      }
      for (let i = cliffExplosions.length - 1; i >= 0; i--) {
        const e = cliffExplosions[i];
        e.x += e.vx;
        e.y += e.vy;
        e.vy += 0.2;
        e.life++;
        if (e.life >= e.maxLife) cliffExplosions.splice(i, 1);
      }
    }

    function cliffLoop() {
      if (currentGameMode !== 4) { cliffLoopId = null; return; }

      const now = performance.now();
      const dt = Math.min(now - cliffLastFrameTime, 100);
      cliffLastFrameTime = now;
      cliffAccumulator += dt;

      while (cliffAccumulator >= FIXED_STEP_MS) {
        stepCliffPhysics();
        cliffAccumulator -= FIXED_STEP_MS;
      }

      drawCliffScene();
      cliffLoopId = requestAnimationFrame(cliffLoop);
    }

    function drawCliffScene() {
      if (!cliffCtx) return;

      // 1. 絕美暮色天際線與星空背景 (1000 x 280 劇院級超寬畫布)
      const skyGrad = cliffCtx.createLinearGradient(0, 0, 0, CLIFF_ROAD_Y);
      skyGrad.addColorStop(0, '#070c18');
      skyGrad.addColorStop(0.6, '#1f1338');
      skyGrad.addColorStop(1, '#6b1836');
      cliffCtx.fillStyle = skyGrad;
      cliffCtx.fillRect(0, 0, 1000, 280);

      // 遠景剪影山脈
      cliffCtx.fillStyle = '#101322';
      cliffCtx.beginPath();
      cliffCtx.moveTo(0, CLIFF_ROAD_Y);
      cliffCtx.lineTo(80, 140);
      cliffCtx.lineTo(220, 165);
      cliffCtx.lineTo(380, 130);
      cliffCtx.lineTo(560, 170);
      cliffCtx.lineTo(720, 145);
      cliffCtx.lineTo(840, 175);
      cliffCtx.lineTo(840, CLIFF_ROAD_Y);
      cliffCtx.closePath();
      cliffCtx.fill();

      // 2. 右側萬丈懸崖深淵與海浪
      // 懸崖垂直岩壁
      const cliffWallGrad = cliffCtx.createLinearGradient(CLIFF_EDGE_X, 0, 1000, 0);
      cliffWallGrad.addColorStop(0, '#1c1917');
      cliffWallGrad.addColorStop(0.4, '#120f0d');
      cliffWallGrad.addColorStop(1, '#080605');
      cliffCtx.fillStyle = cliffWallGrad;
      cliffCtx.fillRect(CLIFF_EDGE_X, CLIFF_ROAD_Y, 1000 - CLIFF_EDGE_X, 280 - CLIFF_ROAD_Y);

      // 深淵底部怒濤海水
      const seaGrad = cliffCtx.createLinearGradient(CLIFF_EDGE_X, 240, 1000, 280);
      seaGrad.addColorStop(0, '#0c2238');
      seaGrad.addColorStop(1, '#040b14');
      cliffCtx.fillStyle = seaGrad;
      cliffCtx.fillRect(CLIFF_EDGE_X + 15, 245, 1000 - CLIFF_EDGE_X - 15, 35);

      // 海浪拍打白沫
      cliffCtx.fillStyle = 'rgba(165, 243, 252, 0.4)';
      const waveT = Date.now() * 0.003;
      for (let w = CLIFF_EDGE_X + 18; w < 990; w += 22) {
        cliffCtx.beginPath();
        cliffCtx.arc(w, 250 + Math.sin(waveT + w) * 3, 7, 0, Math.PI * 2);
        cliffCtx.fill();
      }

      // 3. 柏油路面 (0 到 CLIFF_EDGE_X)
      // 道路基礎與護欄
      cliffCtx.fillStyle = '#0f172a';
      cliffCtx.fillRect(0, CLIFF_ROAD_Y, CLIFF_EDGE_X, 280 - CLIFF_ROAD_Y);

      // 瀝青柏油路面
      cliffCtx.fillStyle = '#1e222d';
      cliffCtx.fillRect(0, CLIFF_ROAD_Y - 20, CLIFF_EDGE_X, 20);

      // 繪製地表煞車痕 (Skid Marks)
      cliffSkidMarks.forEach(skid => {
        cliffCtx.fillStyle = `rgba(18, 18, 20, ${skid.alpha})`;
        cliffCtx.fillRect(skid.x, skid.y, skid.w, 3);
      });

      // 路面黃色虛線 (完全固定靜態，徹底消除跳幀震動)
      cliffCtx.fillStyle = '#eab308';
      for (let x = 30; x < 740; x += 36) {
        cliffCtx.fillRect(x, CLIFF_ROAD_Y - 11, 18, 2);
      }

      // 4. 路面距離倒數標線 (200M, 100M, 50M, 20M)
      cliffCtx.save();
      cliffCtx.font = 'bold 10px "Share Tech Mono", monospace';
      cliffCtx.textAlign = 'center';

      // 200M
      cliffCtx.fillStyle = 'rgba(255, 255, 255, 0.35)';
      cliffCtx.fillRect(260, CLIFF_ROAD_Y - 18, 2, 16);
      cliffCtx.fillText('200M', 260, CLIFF_ROAD_Y - 22);

      // 100M
      cliffCtx.fillStyle = 'rgba(255, 255, 255, 0.5)';
      cliffCtx.fillRect(480, CLIFF_ROAD_Y - 18, 2, 16);
      cliffCtx.fillText('100M', 480, CLIFF_ROAD_Y - 22);

      // 50M
      cliffCtx.fillStyle = 'rgba(0, 242, 254, 0.7)';
      cliffCtx.fillRect(660, CLIFF_ROAD_Y - 18, 2, 16);
      cliffCtx.fillText('50M', 660, CLIFF_ROAD_Y - 22);

      // 20M
      cliffCtx.fillStyle = 'rgba(250, 204, 21, 0.85)';
      cliffCtx.fillRect(770, CLIFF_ROAD_Y - 18, 2, 16);
      cliffCtx.fillText('20M', 770, CLIFF_ROAD_Y - 22);
      cliffCtx.restore();

      // 5. 懸崖危險警示區 (800 到 CLIFF_EDGE_X)
      // 黃黑相間斜紋危險警示區
      cliffCtx.save();
      cliffCtx.beginPath();
      cliffCtx.rect(800, CLIFF_ROAD_Y - 20, CLIFF_EDGE_X - 800, 20);
      cliffCtx.clip();
      for (let hx = 780; hx < CLIFF_EDGE_X + 20; hx += 16) {
        cliffCtx.fillStyle = '#facc15';
        cliffCtx.beginPath();
        cliffCtx.moveTo(hx, CLIFF_ROAD_Y);
        cliffCtx.lineTo(hx + 8, CLIFF_ROAD_Y - 20);
        cliffCtx.lineTo(hx + 16, CLIFF_ROAD_Y - 20);
        cliffCtx.lineTo(hx + 8, CLIFF_ROAD_Y);
        cliffCtx.closePath();
        cliffCtx.fill();
      }
      cliffCtx.restore();

      // 崖邊警示立牌 (10M)
      cliffCtx.fillStyle = '#64748b';
      cliffCtx.fillRect(798, CLIFF_ROAD_Y - 36, 4, 18);
      cliffCtx.fillStyle = '#ef4444';
      cliffCtx.beginPath();
      cliffCtx.moveTo(800, CLIFF_ROAD_Y - 50);
      cliffCtx.lineTo(787, CLIFF_ROAD_Y - 32);
      cliffCtx.lineTo(813, CLIFF_ROAD_Y - 32);
      cliffCtx.closePath();
      cliffCtx.fill();
      cliffCtx.fillStyle = '#fff';
      cliffCtx.font = 'bold 9px sans-serif';
      cliffCtx.textAlign = 'center';
      cliffCtx.fillText('10M', 800, CLIFF_ROAD_Y - 36);

      // 崖邊暴閃警告燈
      const beaconOn = Math.floor(Date.now() / 200) % 2 === 0;
      cliffCtx.fillStyle = '#334155';
      cliffCtx.fillRect(CLIFF_EDGE_X - 6, CLIFF_ROAD_Y - 28, 6, 10);
      cliffCtx.fillStyle = beaconOn ? '#ef4444' : '#7f1d1d';
      cliffCtx.beginPath();
      cliffCtx.arc(CLIFF_EDGE_X - 3, CLIFF_ROAD_Y - 30, 4, 0, Math.PI * 2);
      cliffCtx.fill();

      // 5. 排氣火焰與輪胎煙霧
      cliffExhaust.forEach(p => {
        cliffCtx.fillStyle = p.color;
        cliffCtx.beginPath();
        cliffCtx.arc(p.x, p.y, p.r, 0, Math.PI * 2);
        cliffCtx.fill();
      });

      cliffSmokes.forEach(p => {
        cliffCtx.fillStyle = `rgba(220, 225, 230, ${p.alpha})`;
        cliffCtx.beginPath();
        cliffCtx.arc(p.x, p.y, p.r, 0, Math.PI * 2);
        cliffCtx.fill();
      });

      // 6. 繪製精緻賽車本體
      if (car.y < 275) {
        cliffCtx.save();
        const teeterAngle = (car.teeter && cliffState === 'STOPPED') ? Math.sin(Date.now() * 0.015) * (car.teeter === 2 ? 0.07 : 0.035) : 0;
        cliffCtx.translate(car.x + car.w / 2, car.y + car.h / 2);
        cliffCtx.rotate(car.angle + teeterAngle);

        const cx = -car.w / 2;
        const cy = -car.h / 2;

        // 車身流線跑車底色 (火焰紅)
        cliffCtx.fillStyle = '#e11d48';
        cliffCtx.beginPath();
        if (cliffCtx.roundRect) {
          cliffCtx.roundRect(cx, cy + 8, car.w, car.h - 8, 4);
        } else {
          cliffCtx.rect(cx, cy + 8, car.w, car.h - 8);
        }
        cliffCtx.fill();

        // 跑車駕駛座艙頂棚
        cliffCtx.fillStyle = '#0f172a';
        cliffCtx.beginPath();
        cliffCtx.moveTo(cx + 14, cy + 8);
        cliffCtx.lineTo(cx + 22, cy + 1);
        cliffCtx.lineTo(cx + 44, cy + 1);
        cliffCtx.lineTo(cx + 50, cy + 8);
        cliffCtx.closePath();
        cliffCtx.fill();

        // 擋風玻璃反光
        cliffCtx.fillStyle = '#38bdf8';
        cliffCtx.beginPath();
        cliffCtx.moveTo(cx + 42, cy + 3);
        cliffCtx.lineTo(cx + 48, cy + 8);
        cliffCtx.lineTo(cx + 34, cy + 8);
        cliffCtx.lineTo(cx + 34, cy + 3);
        cliffCtx.closePath();
        cliffCtx.fill();

        // 尾翼
        cliffCtx.fillStyle = '#be123c';
        cliffCtx.fillRect(cx - 2, cy + 3, 6, 3);
        cliffCtx.fillRect(cx, cy + 6, 2, 4);

        // 前大燈與車前照光
        cliffCtx.fillStyle = '#fef08a';
        cliffCtx.fillRect(cx + car.w - 4, cy + 11, 4, 4);
        if (car.speed > 0) {
          cliffCtx.fillStyle = 'rgba(254, 240, 138, 0.15)';
          cliffCtx.beginPath();
          cliffCtx.moveTo(cx + car.w, cy + 13);
          cliffCtx.lineTo(cx + car.w + 90, cy + 5);
          cliffCtx.lineTo(cx + car.w + 90, cy + 22);
          cliffCtx.closePath();
          cliffCtx.fill();
        }

        // 後煞車燈 (急煞時強烈暴亮紅光)
        const isBraking = cliffState === 'BRAKING';
        cliffCtx.fillStyle = isBraking ? '#ff003c' : '#7f1d1d';
        cliffCtx.fillRect(cx - 2, cy + 11, 3, 4);
        if (isBraking) {
          cliffCtx.shadowColor = '#ff003c';
          cliffCtx.shadowBlur = 8;
          cliffCtx.fillRect(cx - 2, cy + 11, 3, 4);
          cliffCtx.shadowBlur = 0;
        }

        // 前後輪胎 (黑橡膠 + 銀色輪輻)
        const drawWheel = (wx, wy) => {
          cliffCtx.save();
          cliffCtx.translate(wx, wy);
          cliffCtx.rotate(car.wheelRot);
          cliffCtx.fillStyle = '#0f172a';
          cliffCtx.beginPath();
          cliffCtx.arc(0, 0, 7, 0, Math.PI * 2);
          cliffCtx.fill();
          cliffCtx.fillStyle = '#94a3b8';
          cliffCtx.beginPath();
          cliffCtx.arc(0, 0, 3.5, 0, Math.PI * 2);
          cliffCtx.fill();
          cliffCtx.strokeStyle = '#e2e8f0';
          cliffCtx.lineWidth = 1;
          cliffCtx.beginPath();
          cliffCtx.moveTo(-5, 0); cliffCtx.lineTo(5, 0);
          cliffCtx.moveTo(0, -5); cliffCtx.lineTo(0, 5);
          cliffCtx.stroke();
          cliffCtx.restore();
        };

        drawWheel(cx + 13, cy + car.h - 1);
        drawWheel(cx + 47, cy + car.h - 1);

        cliffCtx.restore();
      }

      // 7. 爆炸特效碎片
      cliffExplosions.forEach(e => {
        cliffCtx.fillStyle = e.color;
        cliffCtx.beginPath();
        cliffCtx.arc(e.x, e.y, e.r * (1 - e.life / e.maxLife), 0, Math.PI * 2);
        cliffCtx.fill();
      });
    }

    // ==========================================================================
    // 🏗️ 模式 5：極限摩天疊疊樂 (Tower Stacker · 60Hz 固定物理步長)
    // ==========================================================================
    const stackerCanvas = document.getElementById('stackerCanvas');
    const stackerCtx = stackerCanvas ? stackerCanvas.getContext('2d') : null;
    const stackerHighScoreEl = document.getElementById('stackerHighScore');
    const stackerCurrentScoreEl = document.getElementById('stackerCurrentScore');
    const stackerComboBadge = document.getElementById('stackerComboBadge');

    const STACKER_COLORS = [
      '#00f2fe', '#00ff87', '#38bdf8', '#a855f7',
      '#ec4899', '#ffb703', '#ff7b00', '#22d3ee'
    ];
    const STACK_BASE_W = 260;
    const STACK_BLOCK_H = 30;
    const STACK_BASE_Y = 390;

    let stackerHiScore = parseInt(localStorage.getItem('stacker10s_hi') || '0', 10);
    let stackerLoopId = null;
    let stackerState = 'READY'; // READY | PLAYING | OVER
    let stackerBlocks = [];
    let stackerActive = null;
    let stackerDebris = [];
    let stackerPopups = [];
    let stackerFloors = 0;
    let stackerCombo = 0;
    let stackerPerfectTotal = 0;
    let stackerCameraY = 0;
    let stackerTargetCamY = 0;
    let stackerOverTime = 0;
    let stackerLastFrameTime = 0;
    let stackerAccumulator = 0;

    function fillRoundRectSafe(ctx, x, y, w, h, r) {
      const rr = Math.min(r, w / 2, h / 2);
      ctx.beginPath();
      if (ctx.roundRect) {
        ctx.roundRect(x, y, w, h, rr);
      } else {
        ctx.rect(x, y, w, h);
      }
      ctx.fill();
    }

    function getStackerRank(floors) {
      if (floors >= 40) return '摩天帝王 (GODLIKE!)';
      if (floors >= 28) return '建築神手 (MASTER)';
      if (floors >= 18) return '精準工匠 (PRO)';
      if (floors >= 10) return '穩健營造 (GOOD)';
      if (floors >= 5)  return '施工新手 (ROOKIE)';
      return '歪樓學徒 (TRY AGAIN)';
    }

    function updateStackerHUD() {
      if (stackerHighScoreEl) stackerHighScoreEl.innerText = String(stackerHiScore).padStart(2, '0');
      if (stackerCurrentScoreEl) stackerCurrentScoreEl.innerText = String(stackerFloors).padStart(2, '0');
      if (stackerComboBadge) {
        stackerComboBadge.innerText = stackerCombo >= 2 ? `🔥 PERFECT x${stackerCombo}` : '';
      }
    }

    function spawnNextStackBlock() {
      const prev = stackerBlocks[stackerBlocks.length - 1];
      const level = stackerBlocks.length;
      const fromLeft = (level % 2 === 1);
      const speed = Math.min(3.5 + level * 0.24, 9.6);
      const color = STACKER_COLORS[level % STACKER_COLORS.length];
      stackerActive = {
        x: fromLeft ? 20 : (800 - prev.w - 20),
        y: prev.y - STACK_BLOCK_H,
        w: prev.w,
        h: STACK_BLOCK_H,
        vx: fromLeft ? speed : -speed,
        color: color
      };
      // 當堆疊超過 7 層時鏡頭平順上移
      const desiredScreenY = 230;
      const targetCam = Math.max(0, desiredScreenY - stackerActive.y);
      stackerTargetCamY = targetCam;
    }

    function initStackerGame() {
      if (stackerLoopId) { cancelAnimationFrame(stackerLoopId); stackerLoopId = null; }
      stackerState = 'READY';
      stackerFloors = 0;
      stackerCombo = 0;
      stackerPerfectTotal = 0;
      stackerDebris = [];
      stackerPopups = [];
      stackerCameraY = 0;
      stackerTargetCamY = 0;
      stackerBlocks = [{
        x: (800 - STACK_BASE_W) / 2,
        y: STACK_BASE_Y,
        w: STACK_BASE_W,
        h: STACK_BLOCK_H + 14,
        color: '#334155',
        isBase: true
      }];
      stackerActive = null;
      updateStackerHUD();
      drawStackerScene();

      if (stackerCtx) {
        stackerCtx.save();
        stackerCtx.fillStyle = 'rgba(7, 12, 24, 0.72)';
        fillRoundRectSafe(stackerCtx, 170, 145, 460, 110, 14);
        stackerCtx.fillStyle = '#00f2fe';
        stackerCtx.font = 'bold 26px "Orbitron", sans-serif';
        stackerCtx.textAlign = 'center';
        stackerCtx.fillText('TOWER STACKER', 400, 190);
        stackerCtx.fillStyle = '#e2e8f0';
        stackerCtx.font = 'bold 18px system-ui, sans-serif';
        stackerCtx.fillText('拍擊實體大按鈕 開始堆疊摩天大樓！', 400, 228);
        stackerCtx.restore();
      }
      bottomHint.className = 'bottom-hint';
      bottomHint.innerHTML = '<span>🏗️ 拍擊實體大按鈕 開始堆疊！</span>';
    }

    function startStackerGame() {
      stackerState = 'PLAYING';
      stackerFloors = 0;
      stackerCombo = 0;
      stackerPerfectTotal = 0;
      stackerDebris = [];
      stackerPopups = [];
      stackerCameraY = 0;
      stackerTargetCamY = 0;
      stackerBlocks = [{
        x: (800 - STACK_BASE_W) / 2,
        y: STACK_BASE_Y,
        w: STACK_BASE_W,
        h: STACK_BLOCK_H + 14,
        color: '#334155',
        isBase: true
      }];
      spawnNextStackBlock();
      updateStackerHUD();
      stackerLastFrameTime = performance.now();
      stackerAccumulator = 0;
      bottomHint.className = 'bottom-hint';
      bottomHint.innerHTML = '<span>🏗️ 抓準時機拍擊！完美對齊觸發連擊回寬！</span>';
      playTone(660, 'triangle', 0.08, 0.35);
      if (stackerLoopId) cancelAnimationFrame(stackerLoopId);
      stackerLoop();
    }

    function stackerAction() {
      if (currentGameMode !== 5) return;
      if (stackerState === 'READY') {
        startStackerGame();
        return;
      }
      if (stackerState === 'OVER') {
        if (performance.now() - stackerOverTime < 500) return;
        startStackerGame();
        return;
      }
      if (stackerState !== 'PLAYING' || !stackerActive) return;

      const prev = stackerBlocks[stackerBlocks.length - 1];
      const cur = stackerActive;
      const diff = cur.x - prev.x;
      const absDiff = Math.abs(diff);

      // 完全沒對到：整塊掉下去結束遊戲
      if (absDiff >= cur.w) {
        stackerDebris.push({
          x: cur.x, y: cur.y, w: cur.w, h: cur.h,
          vx: cur.vx * 0.4, vy: -1.5, rot: 0, vrot: (diff > 0 ? 0.07 : -0.07),
          color: cur.color, alpha: 1
        });
        stackerActive = null;
        stackerState = 'OVER';
        stackerOverTime = performance.now();

        const isNewHi = stackerFloors > stackerHiScore;
        if (isNewHi) {
          stackerHiScore = stackerFloors;
          localStorage.setItem('stacker10s_hi', stackerHiScore);
        }
        updateStackerHUD();
        const rank = getStackerRank(stackerFloors);
        if (stackerFloors > 0) addRecord(5, stackerFloors, stackerPerfectTotal, rank);

        document.body.classList.add('screen-shake');
        setTimeout(() => document.body.classList.remove('screen-shake'), 350);
        if (isNewHi && stackerFloors >= 10) {
          triggerCelebrationFX('perfect');
          playFanfare();
        } else {
          playExplosion();
        }
        bottomHint.className = 'bottom-hint wait-reset';
        bottomHint.innerHTML = `<span>🏗️ 堆出 ${stackerFloors} 層 (${rank})！拍擊按鈕再戰！</span>`;
        return;
      }

      // 🎯 完美對齊容錯 (<= 6px 視為 PERFECT!)
      let placedX = cur.x;
      let placedW = cur.w;
      if (absDiff <= 6) {
        placedX = prev.x;
        placedW = prev.w;
        stackerCombo++;
        stackerPerfectTotal++;
        // 連續 3 次以上完美對齊獎勵：方塊微幅加寬 (+8px，不超過初始寬度)
        if (stackerCombo >= 3 && placedW < STACK_BASE_W) {
          const bonus = Math.min(8, STACK_BASE_W - placedW);
          placedW += bonus;
          placedX = Math.max(20, Math.min(800 - 20 - placedW, placedX - bonus / 2));
        }
        const notes = [523, 587, 659, 784, 880, 1046, 1175, 1318];
        playTone(notes[Math.min(stackerCombo - 1, notes.length - 1)], 'triangle', 0.14, 0.42);
        stackerPopups.push({
          x: placedX + placedW / 2,
          y: cur.y - 8,
          text: stackerCombo >= 3 ? `✨ PERFECT x${stackerCombo} (+寬度!)` : `✨ PERFECT x${stackerCombo}`,
          color: '#ffb703',
          life: 45
        });
        if (stackerCombo % 5 === 0) triggerCelebrationFX('godlike');
      } else {
        // 裁切凸出部分，變成旋轉掉落的碎片
        stackerCombo = 0;
        const overlapLeft = Math.max(cur.x, prev.x);
        const overlapRight = Math.min(cur.x + cur.w, prev.x + prev.w);
        placedX = overlapLeft;
        placedW = overlapRight - overlapLeft;

        const cutW = cur.w - placedW;
        const cutX = (diff > 0) ? overlapRight : cur.x;
        stackerDebris.push({
          x: cutX, y: cur.y, w: cutW, h: cur.h,
          vx: diff > 0 ? 2.2 : -2.2,
          vy: -1.8,
          rot: 0,
          vrot: diff > 0 ? 0.08 : -0.08,
          color: cur.color,
          alpha: 1
        });
        playTone(420 + Math.min(stackerFloors * 18, 600), 'sine', 0.07, 0.32);
      }

      stackerBlocks.push({
        x: placedX,
        y: cur.y,
        w: placedW,
        h: cur.h,
        color: cur.color,
        glow: absDiff <= 6 ? 1.0 : 0
      });
      stackerFloors++;
      if (stackerFloors > stackerHiScore) {
        stackerHiScore = stackerFloors;
        localStorage.setItem('stacker10s_hi', stackerHiScore);
      }
      updateStackerHUD();
      spawnNextStackBlock();
    }

    function stepStackerPhysics() {
      // 鏡頭平滑跟隨
      stackerCameraY += (stackerTargetCamY - stackerCameraY) * 0.12;

      if (stackerState === 'PLAYING' && stackerActive) {
        stackerActive.x += stackerActive.vx;
        if (stackerActive.x <= 16) {
          stackerActive.x = 16;
          stackerActive.vx = Math.abs(stackerActive.vx);
        } else if (stackerActive.x + stackerActive.w >= 784) {
          stackerActive.x = 784 - stackerActive.w;
          stackerActive.vx = -Math.abs(stackerActive.vx);
        }
      }

      // 更新已堆疊方塊的完美微光淡出
      for (let i = 0; i < stackerBlocks.length; i++) {
        if (stackerBlocks[i].glow > 0) {
          stackerBlocks[i].glow = Math.max(0, stackerBlocks[i].glow - 0.04);
        }
      }

      // 更新裁切碎片物理
      for (let i = stackerDebris.length - 1; i >= 0; i--) {
        const d = stackerDebris[i];
        d.x += d.vx;
        d.y += d.vy;
        d.vy += 0.45;
        d.rot += d.vrot;
        d.alpha -= 0.018;
        if (d.alpha <= 0) stackerDebris.splice(i, 1);
      }

      // 更新浮動文字
      for (let i = stackerPopups.length - 1; i >= 0; i--) {
        const p = stackerPopups[i];
        p.y -= 1.2;
        p.life--;
        if (p.life <= 0) stackerPopups.splice(i, 1);
      }
    }

    function drawStackerScene() {
      if (!stackerCtx) return;
      const ctx = stackerCtx;

      // 背景夜空漸層
      const bg = ctx.createLinearGradient(0, 0, 0, 440);
      bg.addColorStop(0, '#040814');
      bg.addColorStop(1, '#0d182e');
      ctx.fillStyle = bg;
      ctx.fillRect(0, 0, 800, 440);

      // 背景科技參考線
      ctx.strokeStyle = 'rgba(0, 242, 254, 0.07)';
      ctx.lineWidth = 1;
      for (let gx = 80; gx < 800; gx += 80) {
        ctx.beginPath();
        ctx.moveTo(gx, 0);
        ctx.lineTo(gx, 440);
        ctx.stroke();
      }
      const gridOff = (stackerCameraY % 40);
      for (let gy = gridOff; gy < 440; gy += 40) {
        ctx.beginPath();
        ctx.moveTo(0, gy);
        ctx.lineTo(800, gy);
        ctx.stroke();
      }

      // 中央對準參考虛線
      ctx.save();
      ctx.setLineDash([6, 6]);
      ctx.strokeStyle = 'rgba(255, 255, 255, 0.1)';
      ctx.beginPath();
      ctx.moveTo(400, 0);
      ctx.lineTo(400, 440);
      ctx.stroke();
      ctx.restore();

      ctx.save();
      ctx.translate(0, stackerCameraY);

      // 繪製已堆疊方塊
      for (let i = 0; i < stackerBlocks.length; i++) {
        const b = stackerBlocks[i];
        const screenY = b.y + stackerCameraY;
        if (screenY > 470 || screenY + b.h < -40) continue;

        ctx.fillStyle = b.color;
        fillRoundRectSafe(ctx, b.x, b.y, b.w, b.h - 2, 5);

        // 頂部反光高光條
        ctx.fillStyle = 'rgba(255, 255, 255, 0.25)';
        ctx.fillRect(b.x + 3, b.y + 2, Math.max(0, b.w - 6), 4);

        // 完美對齊金色光暈
        if (b.glow && b.glow > 0) {
          ctx.strokeStyle = `rgba(255, 183, 3, ${b.glow})`;
          ctx.lineWidth = 3;
          ctx.strokeRect(b.x - 1, b.y - 1, b.w + 2, b.h);
        }

        // 樓層標號
        if (!b.isBase && b.w >= 36) {
          ctx.fillStyle = 'rgba(5, 8, 17, 0.72)';
          ctx.font = 'bold 12px "Orbitron", monospace';
          ctx.textAlign = 'center';
          ctx.fillText(i + 'F', b.x + b.w / 2, b.y + 19);
        }
      }

      // 繪製目前滑動中的方塊
      if (stackerActive) {
        const a = stackerActive;
        ctx.save();
        ctx.shadowColor = a.color;
        ctx.shadowBlur = 16;
        ctx.fillStyle = a.color;
        fillRoundRectSafe(ctx, a.x, a.y, a.w, a.h - 2, 5);
        ctx.restore();
        ctx.fillStyle = 'rgba(255, 255, 255, 0.35)';
        ctx.fillRect(a.x + 3, a.y + 2, Math.max(0, a.w - 6), 5);
      }

      // 繪製裁切掉落碎片
      for (let i = 0; i < stackerDebris.length; i++) {
        const d = stackerDebris[i];
        ctx.save();
        ctx.globalAlpha = Math.max(0, d.alpha);
        ctx.translate(d.x + d.w / 2, d.y + d.h / 2);
        ctx.rotate(d.rot);
        ctx.fillStyle = d.color;
        ctx.fillRect(-d.w / 2, -d.h / 2, d.w, d.h - 2);
        ctx.restore();
      }

      // 繪製 PERFECT 浮動字
      for (let i = 0; i < stackerPopups.length; i++) {
        const p = stackerPopups[i];
        ctx.save();
        ctx.globalAlpha = Math.min(1, p.life / 20);
        ctx.fillStyle = p.color;
        ctx.font = 'bold 20px "Orbitron", sans-serif';
        ctx.textAlign = 'center';
        ctx.fillText(p.text, p.x, p.y);
        ctx.restore();
      }

      ctx.restore();

      // 結束結算浮層
      if (stackerState === 'OVER') {
        ctx.save();
        ctx.fillStyle = 'rgba(5, 8, 17, 0.82)';
        fillRoundRectSafe(ctx, 185, 115, 430, 195, 16);
        ctx.strokeStyle = '#ff0055';
        ctx.lineWidth = 2.5;
        ctx.strokeRect(185, 115, 430, 195);

        ctx.fillStyle = '#ff0055';
        ctx.font = 'bold 28px "Orbitron", monospace';
        ctx.textAlign = 'center';
        ctx.fillText('TOWER COMPLETE!', 400, 158);

        ctx.fillStyle = '#00ff87';
        ctx.font = 'bold 42px "Orbitron", monospace';
        ctx.fillText(stackerFloors + ' 層', 400, 212);

        ctx.fillStyle = '#ffb703';
        ctx.font = 'bold 17px system-ui, sans-serif';
        ctx.fillText(getStackerRank(stackerFloors) + `  (完美對齊 ${stackerPerfectTotal} 次)`, 400, 250);

        ctx.fillStyle = '#94a3b8';
        ctx.font = '14px system-ui, sans-serif';
        ctx.fillText('拍擊實體大按鈕 立即重新挑戰！', 400, 286);
        ctx.restore();
      }
    }

    function stackerLoop() {
      if (currentGameMode !== 5) { stackerLoopId = null; return; }
      const now = performance.now();
      let dt = now - stackerLastFrameTime;
      stackerLastFrameTime = now;
      if (dt > 100) dt = 100;
      stackerAccumulator += dt;

      while (stackerAccumulator >= FIXED_STEP_MS) {
        stepStackerPhysics();
        stackerAccumulator -= FIXED_STEP_MS;
      }
      drawStackerScene();

      if (stackerState === 'PLAYING' || stackerDebris.length > 0 || stackerPopups.length > 0) {
        stackerLoopId = requestAnimationFrame(stackerLoop);
      } else {
        stackerLoopId = null;
      }
    }

    // ==========================================================================
    // 🚀 模式 6：噴射背包穿洞 (Jetpack Cave · 街機拍擊推進 · 60Hz 固定步長)
    // ==========================================================================
    const jetpackCanvas = document.getElementById('jetpackCanvas');
    const jetpackCtx = jetpackCanvas ? jetpackCanvas.getContext('2d') : null;
    const jetpackHighScoreEl = document.getElementById('jetpackHighScore');
    const jetpackCurrentScoreEl = document.getElementById('jetpackCurrentScore');
    const jetpackStatusBadge = document.getElementById('jetpackStatusBadge');

    let jetpackHiScore = parseInt(localStorage.getItem('jetpack10s_hi') || '0', 10);
    let jetpackLoopId = null;
    let jetpackState = 'READY'; // READY | PLAYING | OVER
    let jetpackThrust = false;
    let jetFlameFrames = 0;
    let jetpackScore = 0;
    let jetpackDistFloat = 0;
    let jetpackSpeed = 2.7;
    let jetpackOverTime = 0;
    let jetpackLastFrameTime = 0;
    let jetpackAccumulator = 0;
    let jetpackLastMilestone = 0;

    const jetPlayer = { x: 145, y: 150, vy: 0, w: 32, h: 22 };
    let caveSegs = [];
    let caveObstacles = [];
    let jetParticles = [];
    let jetStars = [];
    let caveNextSegX = 0;
    let caveCenterY = 150;
    let caveTargetCenterY = 150;
    let caveGap = 220;
    let caveSegCounter = 0;
    const CAVE_SEG_W = 25;

    for (let i = 0; i < 36; i++) {
      jetStars.push({
        x: Math.random() * 800,
        y: Math.random() * 300,
        s: Math.random() * 1.6 + 0.6,
        v: Math.random() * 0.6 + 0.3
      });
    }

    function getJetpackRank(score) {
      if (score >= 1500) return '星際王牌 (GALACTIC ACE!)';
      if (score >= 900)  return '洞穴飛俠 (MASTER)';
      if (score >= 500)  return '噴射專家 (PRO)';
      if (score >= 250)  return '飛行老手 (GOOD)';
      if (score >= 100)  return '見習機師 (ROOKIE)';
      return '迫降菜鳥 (CRASH!)';
    }

    function updateJetpackHUD() {
      if (jetpackHighScoreEl) jetpackHighScoreEl.innerText = String(jetpackHiScore).padStart(5, '0');
      if (jetpackCurrentScoreEl) jetpackCurrentScoreEl.innerText = String(jetpackScore).padStart(5, '0');
      if (jetpackStatusBadge) {
        if (jetpackState === 'PLAYING') {
          jetpackStatusBadge.innerText = (jetFlameFrames > 0) ? '🔥 噴射推進！' : '✈️ 滑翔中 · 拍擊上升';
          jetpackStatusBadge.style.color = (jetFlameFrames > 0) ? '#ff7b00' : '#00f2fe';
        } else {
          jetpackStatusBadge.innerText = '拍擊按鈕 = 🔥 向上噴射';
          jetpackStatusBadge.style.color = '#ffb703';
        }
      }
    }

    function generateCaveSegment(safeFlat) {
      caveSegCounter++;
      if (!safeFlat) {
        // 隨分數溫和縮窄洞穴通道（起步超寬 220px，保底 136px 友善可過）
        caveGap = Math.max(136, 220 - jetpackScore * 0.045);
        if (caveSegCounter % 10 === 0) {
          const margin = caveGap / 2 + 20;
          const minCenter = Math.max(margin, caveCenterY - 58);
          const maxCenter = Math.min(300 - margin, caveCenterY + 58);
          caveTargetCenterY = minCenter + Math.random() * Math.max(1, maxCenter - minCenter);
        }
        caveCenterY += (caveTargetCenterY - caveCenterY) * 0.14;
      } else {
        caveGap = 220;
        caveCenterY = 150;
      }

      const topH = Math.max(14, caveCenterY - caveGap / 2);
      const botY = Math.min(286, caveCenterY + caveGap / 2);
      caveSegs.push({ x: caveNextSegX, topH: topH, botY: botY });

      // 飛過 120m 後才稀疏出現霓虹雷射障礙柱，確保新手輕鬆進入節奏
      if (!safeFlat && jetpackScore >= 120 && caveSegCounter % 24 === 0) {
        const obsH = Math.min(48, caveGap * 0.28);
        const minY = topH + 22;
        const maxY = botY - obsH - 22;
        if (maxY > minY) {
          caveObstacles.push({
            x: caveNextSegX + 6,
            y: minY + Math.random() * (maxY - minY),
            w: 12,
            h: obsH
          });
        }
      }
      caveNextSegX += CAVE_SEG_W;
    }

    function resetCaveGeometry() {
      caveSegs = [];
      caveObstacles = [];
      caveNextSegX = 0;
      caveCenterY = 150;
      caveTargetCenterY = 150;
      caveGap = 220;
      caveSegCounter = 0;
      for (let i = 0; i < 40; i++) {
        generateCaveSegment(i < 26);
      }
    }

    function initJetpackGame() {
      if (jetpackLoopId) { cancelAnimationFrame(jetpackLoopId); jetpackLoopId = null; }
      jetpackState = 'READY';
      jetpackThrust = false;
      jetFlameFrames = 0;
      jetpackScore = 0;
      jetpackDistFloat = 0;
      jetpackSpeed = 2.7;
      jetpackLastMilestone = 0;
      jetParticles = [];
      jetPlayer.y = 150;
      jetPlayer.vy = 0;
      resetCaveGeometry();
      updateJetpackHUD();
      drawJetpackScene();

      if (jetpackCtx) {
        jetpackCtx.save();
        jetpackCtx.fillStyle = 'rgba(7, 12, 24, 0.78)';
        fillRoundRectSafe(jetpackCtx, 175, 92, 450, 114, 14);
        jetpackCtx.fillStyle = '#00f2fe';
        jetpackCtx.font = 'bold 26px "Orbitron", sans-serif';
        jetpackCtx.textAlign = 'center';
        jetpackCtx.fillText('JETPACK CAVE', 400, 134);
        jetpackCtx.fillStyle = '#e2e8f0';
        jetpackCtx.font = 'bold 17px system-ui, sans-serif';
        jetpackCtx.fillText('拍擊實體按鈕向上噴射 · 輕鬆滑翔穿洞！', 400, 174);
        jetpackCtx.restore();
      }
      bottomHint.className = 'bottom-hint';
      bottomHint.innerHTML = '<span>🚀 拍擊實體大按鈕 向上噴射起飛！</span>';
    }

    function startJetpackGame() {
      jetpackState = 'PLAYING';
      jetpackThrust = false;
      jetFlameFrames = 12;
      jetpackScore = 0;
      jetpackDistFloat = 0;
      jetpackSpeed = 2.7;
      jetpackLastMilestone = 0;
      jetParticles = [];
      jetPlayer.y = 150;
      jetPlayer.vy = -3.4;
      resetCaveGeometry();
      updateJetpackHUD();
      jetpackLastFrameTime = performance.now();
      jetpackAccumulator = 0;
      bottomHint.className = 'bottom-hint';
      bottomHint.innerHTML = '<span>🔥 輕快節奏拍擊上升 · 滑翔穿梭洞穴！</span>';
      playTone(760, 'triangle', 0.08, 0.35);
      if (jetpackLoopId) cancelAnimationFrame(jetpackLoopId);
      jetpackLoop();
    }

    function jetpackPress() {
      if (currentGameMode !== 6) return;
      if (jetpackState === 'READY') {
        startJetpackGame();
        return;
      }
      if (jetpackState === 'OVER') {
        if (performance.now() - jetpackOverTime < 550) return;
        startJetpackGame();
        return;
      }
      // 🚀 Flappy 街機拍擊推進：每拍一下輕快向上噴射一小段！
      jetPlayer.vy = -4.2;
      jetFlameFrames = 12;
      for (let k = 0; k < 5; k++) {
        jetParticles.push({
          x: jetPlayer.x - 14,
          y: jetPlayer.y + 3 + (Math.random() - 0.5) * 8,
          vx: -jetpackSpeed - Math.random() * 2.5,
          vy: 1.2 + Math.random() * 2.5,
          r: Math.random() * 4.5 + 2.2,
          color: (k % 2 === 0) ? '#ffb703' : '#ff5500',
          life: 16, maxLife: 16
        });
      }
      updateJetpackHUD();
      playTone(620, 'triangle', 0.045, 0.22);
    }

    function jetpackRelease() {
      jetpackThrust = false;
    }

    function triggerJetpackCrash() {
      jetpackState = 'OVER';
      jetpackThrust = false;
      jetFlameFrames = 0;
      jetpackOverTime = performance.now();

      for (let i = 0; i < 32; i++) {
        const ang = Math.random() * Math.PI * 2;
        const spd = Math.random() * 5.5 + 1.5;
        jetParticles.push({
          x: jetPlayer.x, y: jetPlayer.y,
          vx: Math.cos(ang) * spd, vy: Math.sin(ang) * spd,
          r: Math.random() * 5 + 2,
          color: (i % 3 === 0) ? '#ff0055' : (i % 3 === 1) ? '#ffb703' : '#00f2fe',
          life: 32, maxLife: 32
        });
      }

      const isNewHi = jetpackScore > jetpackHiScore;
      if (isNewHi) {
        jetpackHiScore = jetpackScore;
        localStorage.setItem('jetpack10s_hi', jetpackHiScore);
      }
      updateJetpackHUD();
      const rank = getJetpackRank(jetpackScore);
      if (jetpackScore > 0) addRecord(6, jetpackScore, rank, rank);

      document.body.classList.add('screen-shake');
      setTimeout(() => document.body.classList.remove('screen-shake'), 350);
      if (isNewHi && jetpackScore >= 250) {
        triggerCelebrationFX('perfect');
        playFanfare();
      } else {
        playExplosion();
      }
      bottomHint.className = 'bottom-hint wait-reset';
      bottomHint.innerHTML = `<span>💥 飛行 ${jetpackScore} m (${rank})！拍擊按鈕重飛！</span>`;
    }

    function stepJetpackPhysics() {
      // 更新背景星點
      for (let i = 0; i < jetStars.length; i++) {
        jetStars[i].x -= jetStars[i].v * (jetpackState === 'PLAYING' ? 2.0 : 0.6);
        if (jetStars[i].x < 0) jetStars[i].x = 800;
      }

      // 更新粒子
      for (let i = jetParticles.length - 1; i >= 0; i--) {
        const p = jetParticles[i];
        p.x += p.vx;
        p.y += p.vy;
        p.life--;
        if (p.life <= 0) jetParticles.splice(i, 1);
      }

      if (jetpackState !== 'PLAYING') return;

      // 玩家柔和重力動力學 (60Hz 固定步長 · 街機拍擊手感)
      const gravity = 0.21;
      jetPlayer.vy += gravity;
      if (jetPlayer.vy > 4.6) jetPlayer.vy = 4.6;
      jetPlayer.y += jetPlayer.vy;

      // 每次拍擊後的尾焰殘影
      if (jetFlameFrames > 0) {
        jetFlameFrames--;
        jetParticles.push({
          x: jetPlayer.x - 14,
          y: jetPlayer.y + 3 + (Math.random() - 0.5) * 5,
          vx: -jetpackSpeed - Math.random() * 1.8,
          vy: 0.8 + Math.random() * 1.6,
          r: Math.random() * 3.5 + 2,
          color: (Math.random() > 0.45) ? '#ffb703' : '#ff5500',
          life: 14, maxLife: 14
        });
      }

      // 推進洞穴與障礙物（由慢漸快，親民好上手）
      jetpackSpeed = Math.min(2.7 + jetpackScore * 0.0018, 5.5);
      for (let i = 0; i < caveSegs.length; i++) caveSegs[i].x -= jetpackSpeed;
      caveNextSegX -= jetpackSpeed;
      while (caveSegs.length > 0 && caveSegs[0].x + CAVE_SEG_W < -30) {
        caveSegs.shift();
      }
      while (caveNextSegX < 880) {
        generateCaveSegment(false);
      }

      for (let i = caveObstacles.length - 1; i >= 0; i--) {
        caveObstacles[i].x -= jetpackSpeed;
        if (caveObstacles[i].x + caveObstacles[i].w < -20) {
          caveObstacles.splice(i, 1);
        }
      }

      // 距離計分與里程碑音效
      jetpackDistFloat += jetpackSpeed * 0.09;
      jetpackScore = Math.floor(jetpackDistFloat);
      if (jetpackScore > jetpackHiScore) {
        jetpackHiScore = jetpackScore;
      }
      if (jetpackScore >= jetpackLastMilestone + 100) {
        jetpackLastMilestone = Math.floor(jetpackScore / 100) * 100;
        playTone(1046, 'sine', 0.06, 0.25);
        setTimeout(() => playTone(1318, 'sine', 0.09, 0.25), 65);
      }
      updateJetpackHUD();

      // 友善小核心碰撞判定（擦邊容錯，手感爽快不冤死）
      const px1 = jetPlayer.x - 9, px2 = jetPlayer.x + 9;
      const py1 = jetPlayer.y - 6, py2 = jetPlayer.y + 6;

      if (py1 <= 4 || py2 >= 296) {
        triggerJetpackCrash();
        return;
      }

      // 檢查上下洞穴岩壁
      for (let i = 0; i < caveSegs.length; i++) {
        const s = caveSegs[i];
        if (s.x + CAVE_SEG_W >= px1 && s.x <= px2) {
          if (py1 <= s.topH || py2 >= s.botY) {
            triggerJetpackCrash();
            return;
          }
        }
      }

      // 檢查雷射障礙柱
      for (let i = 0; i < caveObstacles.length; i++) {
        const o = caveObstacles[i];
        if (px2 >= o.x && px1 <= o.x + o.w && py2 >= o.y && py1 <= o.y + o.h) {
          triggerJetpackCrash();
          return;
        }
      }
    }

    function drawJetpackScene() {
      if (!jetpackCtx) return;
      const ctx = jetpackCtx;

      // 背景深空漸層
      const bg = ctx.createLinearGradient(0, 0, 0, 300);
      bg.addColorStop(0, '#040814');
      bg.addColorStop(0.5, '#0b152a');
      bg.addColorStop(1, '#040814');
      ctx.fillStyle = bg;
      ctx.fillRect(0, 0, 800, 300);

      // 背景流星星點
      ctx.fillStyle = 'rgba(148, 163, 184, 0.55)';
      for (let i = 0; i < jetStars.length; i++) {
        ctx.fillRect(jetStars[i].x, jetStars[i].y, jetStars[i].s, jetStars[i].s);
      }

      // 繪製上下洞穴岩壁多邊形
      if (caveSegs.length > 1) {
        // 上壁
        ctx.fillStyle = '#131d35';
        ctx.beginPath();
        ctx.moveTo(caveSegs[0].x, 0);
        for (let i = 0; i < caveSegs.length; i++) {
          ctx.lineTo(caveSegs[i].x, caveSegs[i].topH);
        }
        ctx.lineTo(caveSegs[caveSegs.length - 1].x + CAVE_SEG_W, 0);
        ctx.closePath();
        ctx.fill();

        // 上壁霓虹邊緣線
        ctx.strokeStyle = '#00f2fe';
        ctx.lineWidth = 2.5;
        ctx.beginPath();
        for (let i = 0; i < caveSegs.length; i++) {
          if (i === 0) ctx.moveTo(caveSegs[i].x, caveSegs[i].topH);
          else ctx.lineTo(caveSegs[i].x, caveSegs[i].topH);
        }
        ctx.stroke();

        // 下壁
        ctx.fillStyle = '#131d35';
        ctx.beginPath();
        ctx.moveTo(caveSegs[0].x, 300);
        for (let i = 0; i < caveSegs.length; i++) {
          ctx.lineTo(caveSegs[i].x, caveSegs[i].botY);
        }
        ctx.lineTo(caveSegs[caveSegs.length - 1].x + CAVE_SEG_W, 300);
        ctx.closePath();
        ctx.fill();

        // 下壁霓虹邊緣線
        ctx.strokeStyle = '#a855f7';
        ctx.lineWidth = 2.5;
        ctx.beginPath();
        for (let i = 0; i < caveSegs.length; i++) {
          if (i === 0) ctx.moveTo(caveSegs[i].x, caveSegs[i].botY);
          else ctx.lineTo(caveSegs[i].x, caveSegs[i].botY);
        }
        ctx.stroke();
      }

      // 繪製雷射障礙柱
      for (let i = 0; i < caveObstacles.length; i++) {
        const o = caveObstacles[i];
        ctx.save();
        ctx.shadowColor = '#ff0055';
        ctx.shadowBlur = 12;
        ctx.fillStyle = '#ff0055';
        fillRoundRectSafe(ctx, o.x, o.y, o.w, o.h, 5);
        ctx.fillStyle = '#ffd6e0';
        ctx.fillRect(o.x + 4, o.y + 4, o.w - 8, Math.max(0, o.h - 8));
        ctx.restore();
      }

      // 繪製噴射 / 爆炸粒子
      for (let i = 0; i < jetParticles.length; i++) {
        const p = jetParticles[i];
        ctx.save();
        ctx.globalAlpha = Math.max(0, p.life / p.maxLife);
        ctx.fillStyle = p.color;
        ctx.beginPath();
        ctx.arc(p.x, p.y, p.r * (p.life / p.maxLife), 0, Math.PI * 2);
        ctx.fill();
        ctx.restore();
      }

      // 繪製火箭噴射背包飛行器
      if (jetpackState !== 'OVER') {
        ctx.save();
        ctx.translate(jetPlayer.x, jetPlayer.y);
        const tilt = Math.max(-0.35, Math.min(0.4, jetPlayer.vy * 0.06));
        ctx.rotate(tilt);

        // 噴射尾焰
        if (jetFlameFrames > 0) {
          ctx.fillStyle = '#ff7b00';
          ctx.beginPath();
          ctx.moveTo(-14, -4);
          ctx.lineTo(-28 - Math.random() * 10, 0);
          ctx.lineTo(-14, 6);
          ctx.closePath();
          ctx.fill();
          ctx.fillStyle = '#fef08a';
          ctx.beginPath();
          ctx.moveTo(-14, -2);
          ctx.lineTo(-21 - Math.random() * 5, 1);
          ctx.lineTo(-14, 4);
          ctx.closePath();
          ctx.fill();
        }

        // 機身外殼
        ctx.fillStyle = '#e2e8f0';
        fillRoundRectSafe(ctx, -14, -9, 26, 18, 8);
        // 推進背包
        ctx.fillStyle = '#64748b';
        fillRoundRectSafe(ctx, -17, -6, 6, 13, 2);
        // 霓虹座艙罩
        ctx.fillStyle = '#00f2fe';
        ctx.beginPath();
        ctx.arc(4, -1, 5.5, 0, Math.PI * 2);
        ctx.fill();
        ctx.fillStyle = '#ffffff';
        ctx.beginPath();
        ctx.arc(6, -3, 1.8, 0, Math.PI * 2);
        ctx.fill();
        // 尾翼
        ctx.fillStyle = '#00ff87';
        ctx.beginPath();
        ctx.moveTo(-10, -9);
        ctx.lineTo(-16, -14);
        ctx.lineTo(-4, -9);
        ctx.closePath();
        ctx.fill();

        ctx.restore();
      }

      // 墜機結算浮層
      if (jetpackState === 'OVER') {
        ctx.save();
        ctx.fillStyle = 'rgba(5, 8, 17, 0.84)';
        fillRoundRectSafe(ctx, 185, 58, 430, 184, 16);
        ctx.strokeStyle = '#ff0055';
        ctx.lineWidth = 2.5;
        ctx.strokeRect(185, 58, 430, 184);

        ctx.fillStyle = '#ff0055';
        ctx.font = 'bold 26px "Orbitron", monospace';
        ctx.textAlign = 'center';
        ctx.fillText('CRASHED!', 400, 98);

        ctx.fillStyle = '#00f2fe';
        ctx.font = 'bold 40px "Orbitron", monospace';
        ctx.fillText(jetpackScore + ' m', 400, 150);

        ctx.fillStyle = '#ffb703';
        ctx.font = 'bold 17px system-ui, sans-serif';
        ctx.fillText(getJetpackRank(jetpackScore), 400, 186);

        ctx.fillStyle = '#94a3b8';
        ctx.font = '14px system-ui, sans-serif';
        ctx.fillText('拍擊實體大按鈕 立即再次起飛！', 400, 220);
        ctx.restore();
      }
    }

    function jetpackLoop() {
      if (currentGameMode !== 6) { jetpackLoopId = null; return; }
      const now = performance.now();
      let dt = now - jetpackLastFrameTime;
      jetpackLastFrameTime = now;
      if (dt > 100) dt = 100;
      jetpackAccumulator += dt;

      while (jetpackAccumulator >= FIXED_STEP_MS) {
        stepJetpackPhysics();
        jetpackAccumulator -= FIXED_STEP_MS;
      }
      drawJetpackScene();

      if (jetpackState === 'PLAYING' || jetParticles.length > 0) {
        jetpackLoopId = requestAnimationFrame(jetpackLoop);
      } else {
        jetpackLoopId = null;
      }
    }

    // ==========================================================================
    // 📚 模式 7 & 8：108 課綱 2,000 國中英文單字雙競技引擎
    //   - 模式 7：⚡ 單字是非閃電戰 (對的拍 / 陷阱忍住)
    //   - 模式 8：🎰 單字雷達四選一 (掃到正解拍下，支援英➔中 / 中➔英 / 隨機)
    //   - 支援 30s / 45s / 60s / ♾️ 無限生存 (答到錯為止)
    //   - 答錯不扣秒、僅不加分並斷 Combo + 亮出正解 + 結算錯題複習
    // ==========================================================================
    const VOCAB_FALLBACK = [
      { lv: 1, w: 'apple', zh: '蘋果' }, { lv: 1, w: 'school', zh: '學校' },
      { lv: 1, w: 'library', zh: '圖書館' }, { lv: 1, w: 'teacher', zh: '老師' },
      { lv: 1, w: 'breakfast', zh: '早餐' }, { lv: 1, w: 'friend', zh: '朋友' },
      { lv: 2, w: 'environment', zh: '環境' }, { lv: 2, w: 'convenient', zh: '方便的' },
      { lv: 2, w: 'celebrate', zh: '慶祝' }, { lv: 2, w: 'experience', zh: '經驗' },
      { lv: 3, w: 'volunteer', zh: '志工' }, { lv: 3, w: 'opportunity', zh: '機會' }
    ];

    let vocabLoaded = false;
    let vocabLoading = false;
    let vocabPool = { 1: [], 2: [], 3: [], all: [] };

    const VOCAB_TIME_OPTIONS = [30, 45, 60, 0]; // 0 = 無限生存 (答到錯為止)
    const vocabTimeConfig = { 7: 45, 8: 60 };
    const VOCAB_DIFF_OPTIONS = ['AUTO', '1', '2', '3'];
    let vocabDiffMode = 'AUTO';
    const RADAR_DIR_OPTIONS = ['EN2ZH', 'ZH2EN', 'RAND'];
    let radarDirMode = 'EN2ZH';
    let vocabSpeechOn = true;

    let vocabState = 'READY'; // READY | PLAYING | OVER
    let vocabLoopId = null;
    let vocabNextTimer = null;
    let vocabLocked = false;
    let vocabOverTime = 0;
    let vocabStartTime = 0;
    let vocabScore = 0;
    let vocabAttempts = 0;
    let vocabCombo = 0;
    let vocabMaxCombo = 0;
    let vocabMistakes = [];
    let vocabUsedSet = new Set();
    let vocabRng = Math.random;

    // 模式 7 專用狀態 (拍 1 下 = 對 / 連拍 2 下 = 錯)
    const TF_DOUBLE_TAP_MS = 260;
    let tfCurWord = null;
    let tfShownZh = '';
    let tfIsMatch = true;
    let tfQStartTime = 0;
    let tfQDurationMs = 4000;
    let tfPendingTimer = null;
    let tfMatchBag = [];

    // 模式 8 專用狀態 (0.75 秒預讀看題 + 4 選項洗牌袋公平調配)
    const RADAR_PREREAD_MS = 750;
    let radarCurWord = null;
    let radarDirActual = 'EN2ZH';
    let radarOptions = [];
    let radarCorrectIdx = 0;
    let radarScanIdx = -1;
    let radarScanningActive = false;
    let radarLastStepTime = 0;
    let radarStepMs = 760;
    let radarQStartTime = 0;
    let radarPosBag = [];
    let radarLastCorrectPos = -1;

    function createSeededRng(seed) {
      let a = (seed >>> 0) || 123456789;
      return function() {
        a |= 0;
        a = (a + 0x6D2B79F5) | 0;
        let t = Math.imul(a ^ (a >>> 15), 1 | a);
        t = (t + Math.imul(t ^ (t >>> 7), 61 | t)) ^ t;
        return ((t ^ (t >>> 14)) >>> 0) / 4294967296;
      };
    }

    function parseVocabText(txt) {
      const p1 = [], p2 = [], p3 = [], all = [];
      const lines = txt.split(/\r?\n/);
      for (let i = 0; i < lines.length; i++) {
        const line = lines[i].trim();
        if (!line) continue;
        const parts = line.split('|');
        if (parts.length < 3) continue;
        const lv = parseInt(parts[0], 10) || 1;
        const w = parts[1].trim();
        const zh = parts[2].trim();
        if (!w || !zh) continue;
        const item = { lv: lv, w: w, zh: zh };
        all.push(item);
        if (lv === 1) p1.push(item);
        else if (lv === 2) p2.push(item);
        else p3.push(item);
      }
      if (all.length >= 20) {
        vocabPool = { 1: p1, 2: p2, 3: p3, all: all };
        vocabLoaded = true;
      }
    }

    function ensureVocabLoaded(cb) {
      if (vocabLoaded) {
        if (cb) cb();
        return;
      }
      // 先載入內建保底字庫避免空白
      if (vocabPool.all.length === 0) {
        vocabPool = {
          1: VOCAB_FALLBACK.filter(x => x.lv === 1),
          2: VOCAB_FALLBACK.filter(x => x.lv === 2),
          3: VOCAB_FALLBACK.filter(x => x.lv === 3),
          all: VOCAB_FALLBACK.slice()
        };
      }
      if (vocabLoading) return;
      vocabLoading = true;
      fetch('/api/vocab')
        .then(r => r.text())
        .then(txt => {
          parseVocabText(txt);
          vocabLoading = false;
          updateVocabControlLabels();
          if (cb) cb();
        })
        .catch(() => {
          vocabLoading = false;
          updateVocabControlLabels();
        });
    }

    function speakEnglishWord(word) {
      if (!soundEnabled || !vocabSpeechOn || !word) return;
      try {
        if (window.speechSynthesis) {
          window.speechSynthesis.cancel();
          const u = new SpeechSynthesisUtterance(word);
          u.lang = 'en-US';
          u.rate = 0.95;
          window.speechSynthesis.speak(u);
        }
      } catch (e) {}
    }

    function stopVocabLoops() {
      if (vocabLoopId) { cancelAnimationFrame(vocabLoopId); vocabLoopId = null; }
      if (vocabNextTimer) { clearTimeout(vocabNextTimer); vocabNextTimer = null; }
      if (tfPendingTimer) { clearTimeout(tfPendingTimer); tfPendingTimer = null; }
      vocabLocked = false;
    }

    function getVocabTimeLabel(sec) {
      return sec === 0 ? '♾️ 無限生存' : (sec + 's');
    }

    function getVocabDiffLabel(diff) {
      if (diff === 'AUTO') return '🔥 漸進 Lv1→3';
      if (diff === '1') return '★ Lv.1 基礎';
      if (diff === '2') return '★★ Lv.2 核心';
      return '★★★ Lv.3 進階';
    }

    function getRadarDirLabel(dir) {
      if (dir === 'EN2ZH') return '英 ➔ 中';
      if (dir === 'ZH2EN') return '中 ➔ 英';
      return '🔀 中英隨機';
    }

    function getCurrentAdaptiveLevel() {
      if (vocabDiffMode === '1') return 1;
      if (vocabDiffMode === '2') return 2;
      if (vocabDiffMode === '3') return 3;
      // 🔥 自動由簡入難漸進難度
      if (vocabScore < 4) return 1;
      if (vocabScore < 10) return (vocabRng() < 0.35) ? 1 : 2;
      if (vocabScore < 17) return (vocabRng() < 0.45) ? 2 : 3;
      return (vocabRng() < 0.2) ? 2 : 3;
    }

    function getLevelBadgeText(lv) {
      if (lv === 1) return '★ Lv.1 基礎字';
      if (lv === 2) return '★★ Lv.2 核心字';
      return '★★★ Lv.3 會考2000字';
    }

    function getVocabRank(score) {
      if (score >= 25) return '英語戰神 (GODLIKE!)';
      if (score >= 18) return '會考滿分王 (MASTER)';
      if (score >= 12) return '單字達人 (PRO)';
      if (score >= 6)  return '穩定累積 (GOOD)';
      return '暖身新手 (ROOKIE)';
    }

    function pickVocabWord(targetLv) {
      let pool = vocabPool[targetLv];
      if (!pool || pool.length === 0) pool = vocabPool.all;
      if (!pool || pool.length === 0) return VOCAB_FALLBACK[0];
      for (let tries = 0; tries < 25; tries++) {
        const cand = pool[Math.floor(vocabRng() * pool.length)];
        if (!vocabUsedSet.has(cand.w)) {
          vocabUsedSet.add(cand.w);
          return cand;
        }
      }
      // 若該池已抽滿則清掉重抽
      vocabUsedSet.clear();
      const cand = pool[Math.floor(vocabRng() * pool.length)];
      vocabUsedSet.add(cand.w);
      return cand;
    }

    function pickDistractorWords(correctItem, count, targetLv) {
      let pool = vocabPool[targetLv];
      if (!pool || pool.length < count + 2) pool = vocabPool.all;
      const picked = [];
      const usedW = new Set([correctItem.w]);
      const usedZh = new Set([correctItem.zh]);
      let guard = 0;
      while (picked.length < count && guard < 120) {
        guard++;
        const cand = pool[Math.floor(vocabRng() * pool.length)];
        if (!usedW.has(cand.w) && !usedZh.has(cand.zh)) {
          usedW.add(cand.w);
          usedZh.add(cand.zh);
          picked.push(cand);
        }
      }
      // 若同難度不夠，從全庫補齊
      while (picked.length < count && vocabPool.all.length > picked.length + 1) {
        const cand = vocabPool.all[Math.floor(vocabRng() * vocabPool.all.length)];
        if (!usedW.has(cand.w) && !usedZh.has(cand.zh)) {
          usedW.add(cand.w);
          usedZh.add(cand.zh);
          picked.push(cand);
        } else break;
      }
      return picked;
    }

    function updateVocabControlLabels() {
      const t7 = vocabTimeConfig[7];
      const t8 = vocabTimeConfig[8];
      const bTfTime = document.getElementById('btnTfTime');
      const bRdTime = document.getElementById('btnRadarTime');
      if (bTfTime) {
        bTfTime.innerText = '⏱️ 模式: ' + getVocabTimeLabel(t7);
        bTfTime.classList.toggle('endless-on', t7 === 0);
      }
      if (bRdTime) {
        bRdTime.innerText = '⏱️ 模式: ' + getVocabTimeLabel(t8);
        bRdTime.classList.toggle('endless-on', t8 === 0);
      }
      const dLbl = '📈 難度: ' + getVocabDiffLabel(vocabDiffMode);
      const bTfDiff = document.getElementById('btnTfDiff');
      const bRdDiff = document.getElementById('btnRadarDiff');
      if (bTfDiff) bTfDiff.innerText = dLbl;
      if (bRdDiff) bRdDiff.innerText = dLbl;

      const bDir = document.getElementById('btnRadarDir');
      if (bDir) bDir.innerText = '🔤 題型: ' + getRadarDirLabel(radarDirMode);

      const sLbl = vocabSpeechOn ? '🔊 英文發音: 開' : '🔇 英文發音: 關';
      const bTfSp = document.getElementById('btnTfSpeech');
      const bRdSp = document.getElementById('btnRadarSpeech');
      if (bTfSp) bTfSp.innerText = sLbl;
      if (bRdSp) bRdSp.innerText = sLbl;

      const countTxt = vocabLoaded ? `📚 108課綱 ${vocabPool.all.length} 字就緒` : '📚 載入 2,000 字庫中...';
      if (vocabState === 'READY') {
        const tfLv = document.getElementById('tfLevelBadge');
        const rdLv = document.getElementById('radarLevelBadge');
        if (tfLv) tfLv.innerText = countTxt;
        if (rdLv) rdLv.innerText = countTxt;
        const tfTimer = document.getElementById('tfTimerEl');
        const rdTimer = document.getElementById('radarTimerEl');
        if (tfTimer) {
          tfTimer.className = 'vocab-timer';
          tfTimer.innerText = t7 === 0 ? '♾️ 生存' : (t7.toFixed(1) + 's');
        }
        if (rdTimer) {
          rdTimer.className = 'vocab-timer';
          rdTimer.innerText = t8 === 0 ? '♾️ 生存' : (t8.toFixed(1) + 's');
        }
      }
    }

    function cycleVocabTime(mode) {
      if (!isHostUnlocked) {
        showToast('🔒 觀賽模式保護中，請先解鎖主控權限！');
        return;
      }
      if (vocabState === 'PLAYING') {
        showToast('⏳ 本局進行中，結束後即可切換秒數模式！');
        return;
      }
      const cur = vocabTimeConfig[mode];
      const idx = VOCAB_TIME_OPTIONS.indexOf(cur);
      vocabTimeConfig[mode] = VOCAB_TIME_OPTIONS[(idx + 1) % VOCAB_TIME_OPTIONS.length];
      updateVocabControlLabels();
      playTone(880, 'sine', 0.05, 0.25);
    }

    function cycleVocabDiff() {
      if (!isHostUnlocked) {
        showToast('🔒 觀賽模式保護中，請先解鎖主控權限！');
        return;
      }
      const idx = VOCAB_DIFF_OPTIONS.indexOf(vocabDiffMode);
      vocabDiffMode = VOCAB_DIFF_OPTIONS[(idx + 1) % VOCAB_DIFF_OPTIONS.length];
      updateVocabControlLabels();
      playTone(960, 'sine', 0.05, 0.25);
    }

    function cycleRadarDir() {
      if (!isHostUnlocked) {
        showToast('🔒 觀賽模式保護中，請先解鎖主控權限！');
        return;
      }
      const idx = RADAR_DIR_OPTIONS.indexOf(radarDirMode);
      radarDirMode = RADAR_DIR_OPTIONS[(idx + 1) % RADAR_DIR_OPTIONS.length];
      updateVocabControlLabels();
      playTone(1040, 'sine', 0.05, 0.25);
    }

    function toggleVocabSpeech() {
      vocabSpeechOn = !vocabSpeechOn;
      updateVocabControlLabels();
      playTone(vocabSpeechOn ? 1100 : 520, 'sine', 0.05, 0.25);
    }

    function initVocabMode(mode) {
      stopVocabLoops();
      vocabState = 'READY';
      vocabScore = 0;
      vocabAttempts = 0;
      vocabCombo = 0;
      vocabMaxCombo = 0;
      vocabMistakes = [];
      vocabUsedSet.clear();

      if (mode === 7) {
        const card = document.getElementById('tfCard');
        if (card) card.className = 'vocab-card';
        document.getElementById('tfWordEn').innerText = 'WORD BLITZ';
        document.getElementById('tfWordZh').innerText = '108 課綱 2,000 字是非戰';
        document.getElementById('tfFeedback').innerText = '✓ 拍 1 下 ＝ 對 ✅  ｜  ✕ 連拍 2 下 ＝ 錯 ❌';
        document.getElementById('tfFeedback').style.color = 'var(--cyan)';
        document.getElementById('tfReviewBox').style.display = 'none';
        document.getElementById('tfScoreEl').innerText = '0';
        document.getElementById('tfComboEl').innerText = '';
        document.getElementById('tfProgFill').style.transform = 'scaleX(1)';
      } else if (mode === 8) {
        const card = document.getElementById('radarCard');
        if (card) card.className = 'vocab-card';
        document.getElementById('radarPrompt').innerText = 'WORD RADAR';
        document.getElementById('radarFeedback').innerText = '霓虹光框掃到正確答案瞬間，猛拍實體大按鈕！';
        document.getElementById('radarFeedback').style.color = 'var(--cyan)';
        document.getElementById('radarReviewBox').style.display = 'none';
        document.getElementById('radarScoreEl').innerText = '0';
        document.getElementById('radarComboEl').innerText = '';
        for (let i = 0; i < 4; i++) {
          const el = document.getElementById('radarOpt' + i);
          if (el) {
            el.className = 'radar-opt';
            const txt = el.querySelector('.opt-txt');
            if (txt) txt.innerText = '--';
          }
        }
      }
      updateVocabControlLabels();
      ensureVocabLoaded(() => updateVocabControlLabels());
    }

    function startVocabRound(seed) {
      stopVocabLoops();
      vocabRng = createSeededRng(seed || Math.floor(Math.random() * 2147483647));
      vocabState = 'PLAYING';
      vocabLocked = false;
      vocabStartTime = performance.now();
      vocabScore = 0;
      vocabAttempts = 0;
      vocabCombo = 0;
      vocabMaxCombo = 0;
      vocabMistakes = [];
      vocabUsedSet.clear();
      tfMatchBag = [];
      radarPosBag = [];
      radarLastCorrectPos = -1;

      if (currentGameMode === 7) {
        document.getElementById('tfReviewBox').style.display = 'none';
        document.getElementById('tfScoreEl').innerText = '0';
        document.getElementById('tfComboEl').innerText = '';
        bottomHint.className = 'bottom-hint';
        bottomHint.innerHTML = '<span>⚡ ✓ 拍 1 下 ＝ 對 ✅ ｜ ✕ 連拍 2 下 ＝ 錯 ❌</span>';
        nextTfQuestion();
      } else if (currentGameMode === 8) {
        document.getElementById('radarReviewBox').style.display = 'none';
        document.getElementById('radarScoreEl').innerText = '0';
        document.getElementById('radarComboEl').innerText = '';
        bottomHint.className = 'bottom-hint';
        bottomHint.innerHTML = '<span>🎰 預讀 0.75 秒後開掃！掃到正解瞬間猛拍按鈕！</span>';
        nextRadarQuestion();
      }
      playTone(880, 'triangle', 0.08, 0.35);
      vocabLoop();
    }

    function recordVocabMistake(wordObj) {
      if (!wordObj) return;
      if (!vocabMistakes.some(m => m.w === wordObj.w)) {
        vocabMistakes.push({ w: wordObj.w, zh: wordObj.zh });
      }
    }

    function updateVocabScoreUI() {
      const scoreId = (currentGameMode === 7) ? 'tfScoreEl' : 'radarScoreEl';
      const comboId = (currentGameMode === 7) ? 'tfComboEl' : 'radarComboEl';
      const sEl = document.getElementById(scoreId);
      const cEl = document.getElementById(comboId);
      if (sEl) sEl.innerText = String(vocabScore);
      if (cEl) cEl.innerText = vocabCombo >= 2 ? `🔥x${vocabCombo}` : '';
    }

    // ---- 模式 7：⚡ 單字是非閃電戰 (拍 1 下 = 對 / 連拍 2 下 = 錯) ----
    function drawFairTfMatch() {
      if (tfMatchBag.length === 0) {
        tfMatchBag = [true, true, false, false];
        for (let i = tfMatchBag.length - 1; i > 0; i--) {
          const j = Math.floor(vocabRng() * (i + 1));
          const tmp = tfMatchBag[i]; tfMatchBag[i] = tfMatchBag[j]; tfMatchBag[j] = tmp;
        }
      }
      return tfMatchBag.pop();
    }

    function nextTfQuestion() {
      if (vocabState !== 'PLAYING' || currentGameMode !== 7) return;
      if (tfPendingTimer) { clearTimeout(tfPendingTimer); tfPendingTimer = null; }
      vocabLocked = false;
      const lv = getCurrentAdaptiveLevel();
      tfCurWord = pickVocabWord(lv);
      // 公平洗牌袋：每 4 題保證剛好 2 對 2 錯
      tfIsMatch = drawFairTfMatch();
      if (tfIsMatch) {
        tfShownZh = tfCurWord.zh;
      } else {
        const fake = pickDistractorWords(tfCurWord, 1, lv)[0] || VOCAB_FALLBACK[0];
        tfShownZh = fake.zh;
      }
      // 思考時間上限（有答案隨時拍 1 下或連拍 2 下秒換題，無需乾等）
      tfQDurationMs = (lv === 1) ? 4000 : (lv === 2) ? 3600 : 3200;
      tfQStartTime = performance.now();

      const card = document.getElementById('tfCard');
      if (card) card.className = 'vocab-card';
      document.getElementById('tfLevelBadge').innerText = getLevelBadgeText(lv);
      document.getElementById('tfWordEn').innerText = tfCurWord.w;
      document.getElementById('tfWordZh').innerText = tfShownZh;
      const fb = document.getElementById('tfFeedback');
      fb.innerText = '✓ 拍 1 下 ＝ 對 ✅  ｜  ✕ 連拍 2 下 ＝ 錯 ❌';
      fb.style.color = '#94a3b8';
      speakEnglishWord(tfCurWord.w);
    }

    function handleTfPress() {
      if (vocabLocked || vocabState !== 'PLAYING') return;
      if (!tfPendingTimer) {
        // 第 1 拍：啟動 260ms 黃金雙擊判定窗
        const fb = document.getElementById('tfFeedback');
        if (fb) {
          fb.innerText = '👆 已拍 1 下（✅ 對）… 若要選 ❌ 錯請再拍 1 下！';
          fb.style.color = 'var(--gold)';
        }
        playTone(760, 'sine', 0.035, 0.2);
        tfPendingTimer = setTimeout(() => {
          tfPendingTimer = null;
          resolveTfAnswer(true, false);
        }, TF_DOUBLE_TAP_MS);
      } else {
        // 第 2 拍於 260ms 內抵達：0ms 瞬發判定為「❌ 錯」！
        clearTimeout(tfPendingTimer);
        tfPendingTimer = null;
        resolveTfAnswer(false, false);
      }
    }

    function resolveTfAnswer(userSaysMatch, isTimeout) {
      if (vocabLocked || vocabState !== 'PLAYING') return;
      if (tfPendingTimer) { clearTimeout(tfPendingTimer); tfPendingTimer = null; }
      vocabLocked = true;
      vocabAttempts++;
      const card = document.getElementById('tfCard');
      const fb = document.getElementById('tfFeedback');
      const isEndless = (vocabTimeConfig[7] === 0);
      const isCorrect = (!isTimeout && (userSaysMatch === tfIsMatch));

      if (isCorrect) {
        vocabScore++;
        vocabCombo++;
        if (vocabCombo > vocabMaxCombo) vocabMaxCombo = vocabCombo;
        updateVocabScoreUI();
        if (card) card.className = 'vocab-card flash-ok';
        fb.innerText = tfIsMatch
          ? '✅ 拍 1 下命中！+1 題'
          : `✅ 連拍 2 下識破陷阱！(正解：${tfCurWord.zh}) +1 題`;
        fb.style.color = 'var(--green)';
        playTone(900 + Math.min(vocabCombo * 55, 700), 'triangle', 0.09, 0.35);
        vocabNextTimer = setTimeout(nextTfQuestion, tfIsMatch ? 280 : 420);
      } else {
        // 答錯：不加分 + 斷 Combo + 不扣秒（若為無限生存則結束！）
        vocabCombo = 0;
        updateVocabScoreUI();
        recordVocabMistake(tfCurWord);
        if (card) card.className = 'vocab-card flash-bad';
        if (isTimeout) {
          fb.innerText = `⏰ 思考逾時！正解：${tfCurWord.w} = ${tfCurWord.zh}`;
        } else {
          fb.innerText = userSaysMatch
            ? `❌ 選錯了（這是陷阱）！正解：${tfCurWord.w} = ${tfCurWord.zh}`
            : `❌ 選錯了（其實是對的）！${tfCurWord.w} = ${tfCurWord.zh}`;
        }
        fb.style.color = '#fca5a5';
        playTone(210, 'sawtooth', 0.2, 0.45);
        document.body.classList.add('screen-shake');
        setTimeout(() => document.body.classList.remove('screen-shake'), 260);
        vocabNextTimer = setTimeout(() => {
          if (isEndless) finishVocabRound(true);
          else nextTfQuestion();
        }, isEndless ? 900 : 780);
      }
    }

    // ---- 模式 8：🎰 單字雷達四選一 (0.75秒預讀看題 + A/B/C/D 公平洗牌袋) ----
    function drawFairRadarPos() {
      if (radarPosBag.length === 0) {
        radarPosBag = [0, 1, 2, 3];
        for (let i = radarPosBag.length - 1; i > 0; i--) {
          const j = Math.floor(vocabRng() * (i + 1));
          const tmp = radarPosBag[i]; radarPosBag[i] = radarPosBag[j]; radarPosBag[j] = tmp;
        }
        // 避免跨袋交界連續兩題正解卡在同一個選項位置
        if (radarPosBag[radarPosBag.length - 1] === radarLastCorrectPos) {
          const tmp = radarPosBag[0];
          radarPosBag[0] = radarPosBag[radarPosBag.length - 1];
          radarPosBag[radarPosBag.length - 1] = tmp;
        }
      }
      const pos = radarPosBag.pop();
      radarLastCorrectPos = pos;
      return pos;
    }

    function nextRadarQuestion() {
      if (vocabState !== 'PLAYING' || currentGameMode !== 8) return;
      vocabLocked = false;
      const lv = getCurrentAdaptiveLevel();
      radarCurWord = pickVocabWord(lv);
      const distractors = pickDistractorWords(radarCurWord, 3, lv);

      if (radarDirMode === 'RAND') {
        radarDirActual = (vocabRng() < 0.5) ? 'EN2ZH' : 'ZH2EN';
      } else {
        radarDirActual = radarDirMode;
      }

      // 依公平洗牌袋指定本題正解位置 (每 4 題 A/B/C/D 各剛好出現 1 次)
      const targetPos = drawFairRadarPos();
      const opts = new Array(4);
      opts[targetPos] = radarCurWord;
      let dIdx = 0;
      for (let i = 0; i < 4; i++) {
        if (i !== targetPos) opts[i] = distractors[dIdx++];
      }

      radarOptions = opts;
      radarCorrectIdx = targetPos;
      radarScanIdx = -1;            // 預讀期先不點亮光框，保護第 1 選項 A 不被錯過！
      radarScanningActive = false;
      radarStepMs = (lv === 1) ? 780 : (lv === 2) ? 680 : 580;
      radarQStartTime = performance.now();
      radarLastStepTime = radarQStartTime;

      const card = document.getElementById('radarCard');
      if (card) card.className = 'vocab-card';
      document.getElementById('radarLevelBadge').innerText = getLevelBadgeText(lv);
      document.getElementById('radarPrompt').innerText = (radarDirActual === 'EN2ZH') ? radarCurWord.w : radarCurWord.zh;
      const fb = document.getElementById('radarFeedback');
      fb.innerText = '👀 預讀看題中… 即將從 A 啟動雷達！';
      fb.style.color = 'var(--gold)';

      for (let i = 0; i < 4; i++) {
        const el = document.getElementById('radarOpt' + i);
        if (el) {
          el.className = 'radar-opt';
          const txt = el.querySelector('.opt-txt');
          if (txt) txt.innerText = (radarDirActual === 'EN2ZH') ? opts[i].zh : opts[i].w;
        }
      }

      // 英➔中 時出題即朗讀英文；中➔英 時等答完再朗讀避免破梗！
      if (radarDirActual === 'EN2ZH') {
        speakEnglishWord(radarCurWord.w);
      }
    }

    function resolveRadarAnswer() {
      if (vocabLocked || vocabState !== 'PLAYING') return;
      if (!radarScanningActive || radarScanIdx < 0) return; // 預讀期內誤拍不罰分、不鎖定
      vocabLocked = true;
      vocabAttempts++;

      const pickedIdx = radarScanIdx;
      const isCorrect = (pickedIdx === radarCorrectIdx);
      const isEndless = (vocabTimeConfig[8] === 0);
      const card = document.getElementById('radarCard');
      const fb = document.getElementById('radarFeedback');

      for (let i = 0; i < 4; i++) {
        const el = document.getElementById('radarOpt' + i);
        if (!el) continue;
        el.classList.remove('scan-active');
        if (i === radarCorrectIdx) el.classList.add('opt-correct');
        else if (i === pickedIdx && !isCorrect) el.classList.add('opt-wrong');
      }

      if (radarDirActual === 'ZH2EN') {
        speakEnglishWord(radarCurWord.w);
      }

      if (isCorrect) {
        vocabScore++;
        vocabCombo++;
        if (vocabCombo > vocabMaxCombo) vocabMaxCombo = vocabCombo;
        updateVocabScoreUI();
        if (card) card.className = 'vocab-card flash-ok';
        fb.innerText = `✅ 答對！${radarCurWord.w} = ${radarCurWord.zh} (+1 題)`;
        fb.style.color = 'var(--green)';
        playTone(900 + Math.min(vocabCombo * 55, 700), 'triangle', 0.09, 0.35);
        vocabNextTimer = setTimeout(nextRadarQuestion, 340);
      } else {
        // 答錯：不加分 + 斷 Combo + 不扣秒（若為無限生存則結束！）
        vocabCombo = 0;
        updateVocabScoreUI();
        recordVocabMistake(radarCurWord);
        if (card) card.className = 'vocab-card flash-bad';
        fb.innerText = `❌ 正解：${radarCurWord.w} = ${radarCurWord.zh}`;
        fb.style.color = '#fca5a5';
        playTone(210, 'sawtooth', 0.2, 0.45);
        document.body.classList.add('screen-shake');
        setTimeout(() => document.body.classList.remove('screen-shake'), 260);
        vocabNextTimer = setTimeout(() => {
          if (isEndless) finishVocabRound(true);
          else nextRadarQuestion();
        }, isEndless ? 950 : 820);
      }
    }

    function finishVocabRound(endedByMistake) {
      stopVocabLoops();
      vocabState = 'OVER';
      vocabOverTime = performance.now();

      const acc = vocabAttempts > 0 ? Math.round((vocabScore / vocabAttempts) * 100) : 0;
      const rank = getVocabRank(vocabScore);
      const timeSec = vocabTimeConfig[currentGameMode];
      const modeLabel = (timeSec === 0) ? '♾️生存' : `${timeSec}s`;
      const metaStr = `${modeLabel} · ${acc}% · 🔥x${vocabMaxCombo}`;

      if (vocabScore > 0) {
        addRecord(currentGameMode, vocabScore, metaStr, rank);
      }

      const isMode7 = (currentGameMode === 7);
      const card = document.getElementById(isMode7 ? 'tfCard' : 'radarCard');
      const titleEl = document.getElementById(isMode7 ? 'tfWordEn' : 'radarPrompt');
      const subEl = isMode7 ? document.getElementById('tfWordZh') : null;
      const fbEl = document.getElementById(isMode7 ? 'tfFeedback' : 'radarFeedback');
      const revBox = document.getElementById(isMode7 ? 'tfReviewBox' : 'radarReviewBox');

      if (card) card.className = 'vocab-card flash-ok';
      if (titleEl) {
        titleEl.innerText = endedByMistake ? `💀 生存止步：${vocabScore} 題` : `🏆 結算：答對 ${vocabScore} 題`;
      }
      if (subEl) {
        subEl.innerText = `${rank} · 正確率 ${acc}%`;
      }
      if (fbEl) {
        fbEl.innerText = `模式：${getVocabTimeLabel(timeSec)} ｜ 最高連擊 🔥x${vocabMaxCombo} ｜ 正確率 ${acc}%`;
        fbEl.style.color = 'var(--gold)';
      }

      if (revBox) {
        revBox.style.display = 'flex';
        if (vocabMistakes.length === 0) {
          revBox.innerHTML = '<span class="vocab-review-chip" style="background:rgba(0,255,135,0.16); border-color:var(--green); color:var(--green);">💯 本局零失誤！完美通關！</span>';
        } else {
          const list = vocabMistakes.slice(0, 6);
          revBox.innerHTML = list.map(m => `<span class="vocab-review-chip">📝 ${m.w} = ${m.zh}</span>`).join('');
        }
      }

      if (vocabScore >= 12) {
        triggerCelebrationFX('perfect');
        playFanfare();
      } else {
        triggerCelebrationFX('godlike');
        playTone(784, 'triangle', 0.22, 0.4);
      }
      bottomHint.className = 'bottom-hint wait-reset';
      bottomHint.innerHTML = `<span>📚 答對 ${vocabScore} 題 (${rank})！拍擊實體按鈕再挑戰一局！</span>`;
    }

    function vocabHandleAction(seed) {
      if (currentGameMode !== 7 && currentGameMode !== 8) return;
      if (vocabState === 'READY') {
        startVocabRound(seed);
        return;
      }
      if (vocabState === 'OVER') {
        if (performance.now() - vocabOverTime < 650) return;
        startVocabRound(seed);
        return;
      }
      if (vocabState === 'PLAYING') {
        if (currentGameMode === 7) handleTfPress();
        else if (currentGameMode === 8) resolveRadarAnswer();
      }
    }

    function vocabLoop() {
      if (vocabState !== 'PLAYING' || (currentGameMode !== 7 && currentGameMode !== 8)) {
        vocabLoopId = null;
        return;
      }
      const now = performance.now();
      const timeSec = vocabTimeConfig[currentGameMode];
      const timerEl = document.getElementById(currentGameMode === 7 ? 'tfTimerEl' : 'radarTimerEl');

      if (timeSec > 0) {
        const remainMs = Math.max(0, timeSec * 1000 - (now - vocabStartTime));
        if (timerEl) {
          timerEl.innerText = (remainMs / 1000).toFixed(1) + 's';
          timerEl.className = remainMs <= 5000 ? 'vocab-timer crit' : remainMs <= 10000 ? 'vocab-timer warn' : 'vocab-timer';
        }
        if (remainMs <= 0) {
          finishVocabRound(false);
          return;
        }
      } else {
        const elapsedSec = (now - vocabStartTime) / 1000;
        if (timerEl) {
          timerEl.innerText = '♾️ ' + elapsedSec.toFixed(1) + 's';
          timerEl.className = 'vocab-timer';
        }
      }

      if (currentGameMode === 7 && !vocabLocked) {
        const qElapsed = now - tfQStartTime;
        const pct = Math.max(0, 1 - qElapsed / tfQDurationMs);
        const bar = document.getElementById('tfProgFill');
        if (bar) {
          bar.style.transform = `scaleX(${pct})`;
          bar.style.background = pct < 0.3 ? 'linear-gradient(90deg, #ff0055, #ff7b00)' : 'linear-gradient(90deg, #00ff87, #00f2fe)';
        }
        if (!tfPendingTimer && qElapsed >= tfQDurationMs) {
          resolveTfAnswer(false, true); // 逾時未作答
        }
      } else if (currentGameMode === 8 && !vocabLocked) {
        if (!radarScanningActive) {
          // 0.75 秒預讀看題結束，正式從 A 啟動雷達掃描！
          if (now - radarQStartTime >= RADAR_PREREAD_MS) {
            radarScanningActive = true;
            radarScanIdx = 0;
            radarLastStepTime = now;
            const fb = document.getElementById('radarFeedback');
            if (fb) {
              fb.innerText = (radarDirActual === 'EN2ZH') ? '🎯 選出正確【中文意思】！' : '🎯 選出正確【英文單字】！';
              fb.style.color = '#94a3b8';
            }
            for (let i = 0; i < 4; i++) {
              const el = document.getElementById('radarOpt' + i);
              if (el) el.classList.toggle('scan-active', i === 0);
            }
            playTone(540, 'sine', 0.03, 0.13);
          }
        } else if (now - radarLastStepTime >= radarStepMs) {
          radarLastStepTime = now;
          radarScanIdx = (radarScanIdx + 1) % 4;
          for (let i = 0; i < 4; i++) {
            const el = document.getElementById('radarOpt' + i);
            if (el) el.classList.toggle('scan-active', i === radarScanIdx);
          }
          playTone(460 + radarScanIdx * 65, 'sine', 0.025, 0.09);
        }
      }

      vocabLoopId = requestAnimationFrame(vocabLoop);
    }

    let sseSource = null;
    let sseReconnectTimer = null;
    let lastSseActivity = Date.now();

    function setupSSE() {
      if (sseReconnectTimer) {
        clearTimeout(sseReconnectTimer);
        sseReconnectTimer = null;
      }
      if (sseSource) {
        try { sseSource.close(); } catch(e) {}
        sseSource = null;
      }
      sseSource = new EventSource('/events');
      sseSource.onopen = function() {
        lastSseActivity = Date.now();
      };
      sseSource.onmessage = function(e) {
        lastSseActivity = Date.now();
        try { applyState(JSON.parse(e.data)); } catch(err){}
      };
      sseSource.onerror = function() {
        if (sseSource) {
          try { sseSource.close(); } catch(e) {}
          sseSource = null;
        }
        if (!sseReconnectTimer) {
          sseReconnectTimer = setTimeout(setupSSE, 1500);
        }
      };
    }

    // 🛡️ 靜默斷線看門狗：若裝置連外部 Wi-Fi 切換頻道造成連線假死，超過 14 秒未收到心跳自動秒連！
    setInterval(function() {
      if (Date.now() - lastSseActivity > 14000) {
        lastSseActivity = Date.now();
        setupSSE();
      }
    }, 5000);

    // 切回瀏覽器分頁時立即檢查 SSE 活性
    document.addEventListener('visibilitychange', function() {
      if (!document.hidden && (Date.now() - lastSseActivity > 8000 || !sseSource || sseSource.readyState === 2)) {
        setupSSE();
      }
    });

    // 🚀 立即初始化（不等待 window.onload，避免離線熱點等 Google 字體卡住導致 iPad 抓不到驗證碼！）
    (function bootArenaPodUI() {
      updateLockUI();
      checkWifiStatus();
      setupSSE();
    })();
  </script>
</body>
</html>
)rawliteral";

#endif
