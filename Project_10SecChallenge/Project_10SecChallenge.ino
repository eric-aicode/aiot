/*
  ================================================================================
  ⏱️ Project: 10-Second Challenge (ArenaPod 四合一單鍵競技場 · 巨幕旗艦版)

  四合一遊戲模式即時切換：
  - 模式 0【十秒停秒挑戰 (Time Lord)】：
      * 歸零待機 (00.000) -> 拍第 1 下狂飆 -> 拍第 2 下定格看誰命中 10.000 秒 ->
  拍第 3 下歸零。
  - 模式 1【十秒手速狂拍 (Speed Tapper)】：
      * 倒數 10.0 秒內瘋狂狂拍按鈕，超巨型數字計算總次數 (Hits) 與每秒手速
  (CPS)！
      * 電競級 Press-Release
  完整雙向狀態機：必須完整放開才能記下一次，徹底杜絕按住不放作弊！
      * 狂拍期間停用硬體蜂鳴器中斷，釋放 100% CPU，極速捕捉每秒 25+
  次拍擊絕不漏點！
  - 模式 2【閃電神經對決 (Lightning Reflex)】：
      * 拍一下進入屏息倒數 (隨機 2.5 ~ 6.0 秒無聲等待)。
      * 綠光暴閃 + 1800Hz 信號響起瞬間，火速拔槍拍擊！毫秒級 (ms)
  計算極限神經反應時間！
      * 信號未響前搶拍偷跑直接判定出局 (FAULT)！
  - 模式 3【經典離線小恐龍 (T-Rex Dino Runner)】：
      * 經典 Chrome 離線小恐龍！拍擊實體大按鈕跳躍閃避仙人掌與翼龍！
      * 速度隨分數逐步提升，支援死亡重開與本地英雄榜 (HI-SCORE)！

  核心規格：
  - EEPROM 持久化 Wi-Fi 記憶：即使重新有線燒錄或 OTA
  升級，依然永久記住上次連過的 Wi-Fi 與密碼，開機秒連！
  - 雙模 Wi-Fi 架構 (AP + STA)：
      * 專屬熱點保底：Timer10s_XXXX (192.168.4.1) 永遠開啟。
      * 外部 Wi-Fi 連線：mDNS 支援 http://timer10s.local/
  跨電腦/平板大螢幕投影觀戰。
  - 零晃動物理插槽：小數點與每個數字固定寬度，跑動時分毫不晃。
  - 4 款精選字體即時切換 (賽博科技 / 競技粗體 / 電子晶片 / 極簡等寬)。
  - 雲端 OTA 一鍵升級 (支援 Google Drive 與 GitHub)。

  開發者：王朝葦 老師 (王董) / 高雄市科技教育輔導團
  ================================================================================
*/

#include "vocab_2000_gz.h"
#include "webpage.h"
#include <Arduino.h>
#include <DNSServer.h>
#include <EEPROM.h>
#include <ESP8266HTTPUpdateServer.h>
#include <ESP8266WebServer.h>
#include <ESP8266WiFi.h>
#include <ESP8266httpUpdate.h>
#include <ESP8266mDNS.h>
#include <WiFiClientSecure.h>

// --------------------------- 硬體腳位定義 (ArenaPod 標準配線)
// ---------------------------
#define PIN_BUTTON 0       // D3 (GPIO0)  - 拍擊按鈕 (INPUT_PULLUP)
#define PIN_VIRTUAL_GND2 2 // D4 (GPIO2)  - 按鈕 LED 負極 (虛擬接地 0V)
#define PIN_LED_EXT 14     // D5 (GPIO14) - 按鈕 LED 正極
#define PIN_BUZZER 12      // D6 (GPIO12) - 無源蜂鳴器正極
#define PIN_VIRTUAL_GND 13 // D7 (GPIO13) - 蜂鳴器負極 (虛擬接地 0V)
#define PIN_LED_BUILTIN 2  // D4 (GPIO2 / 內建 LED)
#define PIN_BAT_ADC A0     // A0 (ADC0)   - 電池電量偵測 (串接 100kΩ 至電池正極 5V 腳，滿量程 4.20V)

#define BAT_FULL_SCALE_V 4.20f // Wemos D1 Mini 內建 220k+100k 再外串 100kΩ => 滿量程 4.20V
#define BAT_DETECT_RAW_MIN 100 // 低於此值 (~0.41V) 判定為未接偵測電阻的舊盒子，自動隱藏電量

// 🍃 節能省電模式 (Eco Mode) PWM 亮度與射頻功率常數
#define LED_PWM_OFF 0
#define LED_PWM_HEARTBEAT 38  // ~15% 亮度（待機每 3 秒心跳微閃，辨識開機又極省電）
#define LED_PWM_ECO_PLAY 64   // ~25% 亮度（節能模式遊玩微亮）
#define LED_PWM_FULL 255      // 100% 全亮（標準模式 / 閃電信號 / 尋機 / OTA）
#define ECO_WIFI_TX_DBM 13.0f // 節能模式 Wi-Fi 射頻功率 (教室 10~15m 穩定且省電防壓降)
#define STD_WIFI_TX_DBM 20.5f // 標準模式 / 雲端 OTA 滿功率
#define ECO_AUTO_ON_PCT 20    // 偵測到 A0 電量 <= 20% 自動進入節能模式
#define ECO_AUTO_OFF_PCT 26   // 充電回升至 >= 26% 自動解除低電量節能（遲滯防抖）

#define EEPROM_PREFS_ADDR 384
#define EEPROM_PREFS_MAGIC 0x55AAEC01
struct DevicePrefs {
  uint32_t magic;
  uint8_t ecoManual;     // 0 = 關閉, 1 = 手動開啟節能 (永久記憶於 EEPROM)
  uint8_t autoLowBatEco; // 1 = 低電量 <=20% 自動啟用節能 (預設 1)
  uint8_t reserved[6];
};

#define DNS_PORT 53
#define MAX_SSE_CLIENTS 6
#define CELEBRATE_MS 1500 // 定格慶祝與防連點保護期 (1.5 秒，避免誤拍洗掉成績)

// EEPROM 持久化 Wi-Fi 結構（支援記憶最後 3 組 SSID + 密碼，完全向下相容舊版
// V1）
#define MAX_WIFI_SLOTS 3
#define EEPROM_MAGIC_V1 0x55AA10EC
#define EEPROM_MAGIC_V2 0x55AA20EC
struct WifiStorageV1 {
  uint32_t magic;
  char ssid[33];
  char pass[65];
};
struct WifiEntry {
  char ssid[33];
  char pass[65];
};
struct WifiStorageV2 {
  uint32_t magic;
  uint8_t count;
  WifiEntry slots[MAX_WIFI_SLOTS];
};

// 預設雲端韌體下載網址 (GitHub Raw 最新版直連)
const char DEFAULT_CLOUD_URL[] =
    "https://raw.githubusercontent.com/eric-aicode/aiot/main/"
    "Project_10SecChallenge/firmware_10SecChallenge.bin";

// --------------------------- 遊戲模式與狀態機 ---------------------------
enum GameMode {
  MODE_TIME_LORD = 0,    // 遊戲 1：十秒停秒挑戰 (看誰最準 10.000s)
  MODE_SPEED_TAPPER = 1, // 遊戲 2：十秒狂拍手速王 (10 秒內狂拍次數)
  MODE_LIGHTNING = 2,    // 遊戲 3：閃電神經對決 (隨機 2.5~6 秒信號瞬間拔槍)
  MODE_DINO = 3,         // 遊戲 4：經典離線小恐龍 (Chrome T-Rex 跳躍跑酷)
  MODE_CLIFF = 4,    // 遊戲 5：懸崖勒馬極限煞車 (第 1 拍起跑、第 2 拍極限死剎)
  MODE_STACKER = 5,  // 遊戲 6：極限摩天疊疊樂 (Tower Stacker 精準堆疊)
  MODE_JETPACK = 6,  // 遊戲 7：噴射背包穿洞 (Jetpack Cave 拍擊推進)
  MODE_VOCAB_TF = 7, // 遊戲 8：108課綱單字是非閃電戰 (對的拍/錯的忍住)
  MODE_VOCAB_RADAR = 8 // 遊戲 9：108課綱單字雷達四選一 (掃到正解拍下)
};
GameMode currentGameMode = MODE_TIME_LORD;

enum GameState {
  STATE_READY,   // 歸零就緒，按下按鍵 -> 進入 STATE_RUNNING
  STATE_RUNNING, // 進行中
  STATE_RESULT   // 定格顯示成績中 (前 1 秒慶祝鎖定；1 秒後按按鈕 -> 歸零
                 // STATE_READY)
};
GameState currentState = STATE_READY;

unsigned long startTimeMs = 0;
unsigned long stopTimeMs = 0;
unsigned long cooldownUntilMs = 0;
bool hasSentWaitReset = false;

// 手速模式專用變數
uint32_t tapperHits = 0;

// 閃電對決模式專用變數
unsigned long signalTriggerTimeMs = 0;
unsigned long signalStartTimeMs = 0;
bool hasSignaled = false;

// --------------------------- 電競級 Press-Release 按鍵狀態機
// --------------------------- 必須完整放開 (Release)
// 才能再記下一次，按著不放絕對不計次！
enum ButtonPhysicalState {
  BTN_STATE_RELEASED, // 按鍵處於放開高電位 (已就緒等待下次按下)
  BTN_STATE_PRESSED   // 按鍵已按下並計次 (必須等完全放開才能記下一次！)
};
ButtonPhysicalState btnPhysState = BTN_STATE_RELEASED;
unsigned long lastPressTime = 0;
unsigned long btnPressStartTime = 0;
unsigned long btnReleaseStartTime = 0;
bool longPressTriggered = false;
bool otaPressTriggered = false;

char apName[32] = "Timer10s";
char chipIdHex[8] = "0000";
char mdnsHost[16] = "0000";

// LED & 蜂鳴器非阻塞控制
unsigned long buzzerOffTime = 0;
bool isBuzzerActive = false;
unsigned long nextLedBlinkTime = 0;
bool ledState = false;
uint8_t currentLedPwm = 0;

// 🍃 節能省電模式狀態 (EEPROM 持久化 + 低電量自動啟用)
DevicePrefs devPrefs = {EEPROM_PREFS_MAGIC, 0, 1, {0, 0, 0, 0, 0, 0}};
bool ecoAutoActive = false;
bool ecoAutoDismissed = false; // 若低電量下被老師手動關閉，當次開機不強行搶回
bool appliedEcoRf = false;

bool isEcoActive() { return (devPrefs.ecoManual != 0) || ecoAutoActive; }

void applyEcoPowerPolicy(bool force) {
  bool eco = isEcoActive();
  if (force || eco != appliedEcoRf) {
    appliedEcoRf = eco;
    WiFi.setOutputPower(eco ? ECO_WIFI_TX_DBM : STD_WIFI_TX_DBM);
    Serial.printf("[ECO] 電源模式: %s (手動=%u, 低電量自動=%u, Wi-Fi TX=%.1f dBm)\n",
                  eco ? "🍃 節能省電" : "⚡ 標準效能",
                  devPrefs.ecoManual, ecoAutoActive ? 1 : 0,
                  eco ? ECO_WIFI_TX_DBM : STD_WIFI_TX_DBM);
  }
}

void applyEcoPowerPolicy() { applyEcoPowerPolicy(false); }

void persistPrefsToEEPROM() {
  devPrefs.magic = EEPROM_PREFS_MAGIC;
  EEPROM.put(EEPROM_PREFS_ADDR, devPrefs);
  EEPROM.commit();
}

void loadPrefsFromEEPROM() {
  uint32_t magic = 0;
  EEPROM.get(EEPROM_PREFS_ADDR, magic);
  if (magic == EEPROM_PREFS_MAGIC) {
    EEPROM.get(EEPROM_PREFS_ADDR, devPrefs);
    devPrefs.ecoManual = devPrefs.ecoManual ? 1 : 0;
    devPrefs.autoLowBatEco = devPrefs.autoLowBatEco ? 1 : 0;
    Serial.printf("[EEPROM] 讀取裝置偏好: 節能=%u, 低電量自動節能=%u\n",
                  devPrefs.ecoManual, devPrefs.autoLowBatEco);
  } else {
    memset(&devPrefs, 0, sizeof(devPrefs));
    devPrefs.magic = EEPROM_PREFS_MAGIC;
    devPrefs.ecoManual = 0;
    devPrefs.autoLowBatEco = 1;
    Serial.println("[EEPROM] 裝置偏好初始化為預設標準模式（含低電量自動節能）。");
  }
}

// 📢 尋機呼叫模式 (非阻塞聲光提示約 2.6 秒，拍擊按鈕立即靜音)
bool findMeActive = false;
unsigned long findMeStartMs = 0;
int findMeLastStep = -1;

// 🔋 電池電量偵測狀態 (透過 A0 + 100kΩ 分壓電阻，非阻塞定期平滑取樣)
bool batDetected = false;
int batRawAdc = 0;
float batVolt = 0.0f;
int batPct = -1;

int calcLiIonPercent(float v) {
  if (v >= 4.16f) return 100;
  if (v <= 3.30f) return 0;
  if (v >= 3.95f) return 75 + (int)((v - 3.95f) / (4.16f - 3.95f) * 25.0f);
  if (v >= 3.75f) return 40 + (int)((v - 3.75f) / (3.95f - 3.75f) * 35.0f);
  if (v >= 3.55f) return 15 + (int)((v - 3.55f) / (3.75f - 3.55f) * 25.0f);
  return (int)((v - 3.30f) / (3.55f - 3.30f) * 15.0f);
}

void sampleBattery(bool initial) {
  long sum = 0;
  for (int i = 0; i < 4; i++) {
    sum += analogRead(PIN_BAT_ADC);
  }
  int raw = (int)(sum / 4);
  batRawAdc = raw;
  if (raw < BAT_DETECT_RAW_MIN) {
    batDetected = false;
    batVolt = 0.0f;
    batPct = -1;
    if (ecoAutoActive) {
      ecoAutoActive = false;
      applyEcoPowerPolicy();
    }
    return;
  }
  float v = ((float)raw / 1023.0f) * BAT_FULL_SCALE_V;
  if (initial || !batDetected) {
    batVolt = v;
  } else {
    batVolt = batVolt * 0.7f + v * 0.3f;
  }
  batDetected = true;
  batPct = calcLiIonPercent(batVolt);

  // 🍃 有接 A0 電阻時：電量 <= 20% 自動開啟節能模式，充電回升 >= 26% 自動解除
  if (devPrefs.autoLowBatEco) {
    if (batPct <= ECO_AUTO_ON_PCT && !ecoAutoDismissed) {
      if (!ecoAutoActive) {
        ecoAutoActive = true;
        Serial.printf("[ECO] 🪫 電量 %d%% (<=%d%%)，自動進入節能模式！\n", batPct,
                      ECO_AUTO_ON_PCT);
        applyEcoPowerPolicy();
      }
    } else if (batPct >= ECO_AUTO_OFF_PCT) {
      ecoAutoDismissed = false;
      if (ecoAutoActive) {
        ecoAutoActive = false;
        Serial.printf("[ECO] 🔋 電量回升至 %d%%，解除低電量自動節能。\n", batPct);
        applyEcoPowerPolicy();
      }
    }
  }
}

// 伺服器與客戶端實例
DNSServer dnsServer;
ESP8266WebServer server(80);
ESP8266HTTPUpdateServer httpUpdater;
WiFiClient sseClients[MAX_SSE_CLIENTS];
unsigned long sseConnectTime[MAX_SSE_CLIENTS] = {0};
unsigned long lastSsePingMs = 0;

// --------------------------- EEPROM 3 組 Wi-Fi 記憶與智慧選網引擎
// ---------------------------
enum WifiAutoState {
  WAUTO_IDLE = 0,
  WAUTO_SCANNING,
  WAUTO_CONNECTING,
  WAUTO_PROBE_WAIT,
  WAUTO_FALLBACK_CONNECT
};

WifiStorageV2 wifiStore;
WifiAutoState wifiAutoState = WAUTO_IDLE;
unsigned long wifiStateStartMs = 0;
bool wifiHasInternet = false;
bool wifiManualSingle = false;
int autoCandidates[MAX_WIFI_SLOTS] = {-1, -1, -1};
int autoCandCount = 0;
int autoCandIdx = 0;
int currentTryingSlot = -1;
int lanFallbackSlot = -1;
WiFiClient inetProbeClient;
String inetProbeLine = "";

IPAddress lastMdnsStaIp(0, 0, 0, 0);
String savedWifiSsid = "";
String lastOtaError = "尚無紀錄";
String bootResetReason = "";

// 老師自訂題庫即時同步暫存區 (嚴格限額 4KB，確保不影響 ESP8266 記憶體與 OTA)
String customVocabTitle = "";
String customVocabPayload = "";
bool useCustomVocab = false;

String jsonEscape(const String &src) {
  String out = src;
  out.replace("\\", "\\\\");
  out.replace("\"", "\\\"");
  out.replace("\r", "");
  out.replace("\n", " ");
  return out;
}

void persistWifiStore() {
  wifiStore.magic = EEPROM_MAGIC_V2;
  if (wifiStore.count > MAX_WIFI_SLOTS)
    wifiStore.count = MAX_WIFI_SLOTS;
  EEPROM.put(0, wifiStore);
  EEPROM.commit();
  savedWifiSsid = (wifiStore.count > 0) ? String(wifiStore.slots[0].ssid) : "";
}

void beginConnectSlot(int slotIdx, bool isFallback) {
  if (slotIdx < 0 || slotIdx >= wifiStore.count) {
    wifiAutoState = WAUTO_IDLE;
    return;
  }
  inetProbeClient.stop();
  currentTryingSlot = slotIdx;
  wifiHasInternet = false;
  lastMdnsStaIp = IPAddress(0, 0, 0, 0);
  WiFi.disconnect(false);
  WiFi.begin(wifiStore.slots[slotIdx].ssid, wifiStore.slots[slotIdx].pass);
  wifiStateStartMs = millis();
  wifiAutoState = isFallback ? WAUTO_FALLBACK_CONNECT : WAUTO_CONNECTING;
  Serial.printf("[WIFI-AUTO] %s連線槽 #%d: %s ...\n",
                isFallback ? "退回區網備援" : "嘗試", slotIdx + 1,
                wifiStore.slots[slotIdx].ssid);
}

void startAutoWifiScan() {
  inetProbeClient.stop();
  wifiHasInternet = false;
  wifiManualSingle = false;
  lanFallbackSlot = -1;
  autoCandCount = 0;
  autoCandIdx = 0;
  currentTryingSlot = -1;

  if (wifiStore.count == 0) {
    wifiAutoState = WAUTO_IDLE;
    Serial.println("[WIFI-AUTO] 尚無記憶 Wi-Fi，專注本機 SoftAP 熱點。");
    return;
  }
  WiFi.scanDelete();
  WiFi.scanNetworks(true, false); // 非阻塞背景掃描，開機零等待！
  wifiAutoState = WAUTO_SCANNING;
  wifiStateStartMs = millis();
  Serial.printf("[WIFI-AUTO] 啟動非阻塞掃描，比對記憶清單 (%u 組)...\n",
                wifiStore.count);
}

void loadWifiFromEEPROM() {
  EEPROM.begin(512);
  uint32_t magic = 0;
  EEPROM.get(0, magic);

  memset(&wifiStore, 0, sizeof(wifiStore));
  if (magic == EEPROM_MAGIC_V2) {
    EEPROM.get(0, wifiStore);
    if (wifiStore.count > MAX_WIFI_SLOTS)
      wifiStore.count = 0;
    for (int i = 0; i < wifiStore.count; i++) {
      wifiStore.slots[i].ssid[32] = '\0';
      wifiStore.slots[i].pass[64] = '\0';
    }
    savedWifiSsid =
        (wifiStore.count > 0) ? String(wifiStore.slots[0].ssid) : "";
    Serial.printf("[EEPROM] 讀取到 %u 組記憶 Wi-Fi (最新: %s)\n",
                  wifiStore.count,
                  savedWifiSsid.length() > 0 ? savedWifiSsid.c_str() : "無");
  } else if (magic == EEPROM_MAGIC_V1) {
    WifiStorageV1 oldCfg;
    EEPROM.get(0, oldCfg);
    oldCfg.ssid[32] = '\0';
    oldCfg.pass[64] = '\0';
    wifiStore.magic = EEPROM_MAGIC_V2;
    if (strlen(oldCfg.ssid) > 0) {
      wifiStore.count = 1;
      strncpy(wifiStore.slots[0].ssid, oldCfg.ssid, 32);
      strncpy(wifiStore.slots[0].pass, oldCfg.pass, 64);
      persistWifiStore();
      Serial.printf(
          "[EEPROM] 已將舊版單組 Wi-Fi (%s) 無痛升級至 3 組記憶槽！\n",
          oldCfg.ssid);
    } else {
      wifiStore.count = 0;
      savedWifiSsid = "";
    }
  } else {
    wifiStore.magic = EEPROM_MAGIC_V2;
    wifiStore.count = 0;
    savedWifiSsid = "";
    Serial.println(
        "[EEPROM] 尚無儲存的外部 Wi-Fi 紀錄，專注本機 SoftAP 模式。");
  }

  if (wifiStore.count > 0) {
    startAutoWifiScan();
  }
}

void saveWifiToEEPROM(const String &ssid, const String &pass) {
  if (ssid.length() == 0)
    return;

  // 若清單中已存在相同 SSID，先移除舊位置再置頂（LRU 最新優先）
  for (int i = 0; i < wifiStore.count; i++) {
    if (ssid.equals(wifiStore.slots[i].ssid)) {
      for (int j = i; j < wifiStore.count - 1; j++) {
        wifiStore.slots[j] = wifiStore.slots[j + 1];
      }
      wifiStore.count--;
      break;
    }
  }

  // 既有項目往後移一格（超過 3 組自動淘汰最舊的第 3 組）
  int shiftMax = (wifiStore.count >= MAX_WIFI_SLOTS) ? (MAX_WIFI_SLOTS - 1)
                                                     : wifiStore.count;
  for (int i = shiftMax; i > 0; i--) {
    wifiStore.slots[i] = wifiStore.slots[i - 1];
  }

  memset(&wifiStore.slots[0], 0, sizeof(WifiEntry));
  strncpy(wifiStore.slots[0].ssid, ssid.c_str(),
          sizeof(wifiStore.slots[0].ssid) - 1);
  strncpy(wifiStore.slots[0].pass, pass.c_str(),
          sizeof(wifiStore.slots[0].pass) - 1);

  if (wifiStore.count < MAX_WIFI_SLOTS)
    wifiStore.count++;

  persistWifiStore();
  Serial.printf("[EEPROM] 已寫入第 1 槽 Wi-Fi: %s (共記憶 %u/%d 組)\n",
                wifiStore.slots[0].ssid, wifiStore.count, MAX_WIFI_SLOTS);
}

bool forgetWifiSlot(int idx) {
  if (idx < 0 || idx >= wifiStore.count)
    return false;
  for (int i = idx; i < wifiStore.count - 1; i++) {
    wifiStore.slots[i] = wifiStore.slots[i + 1];
  }
  memset(&wifiStore.slots[wifiStore.count - 1], 0, sizeof(WifiEntry));
  wifiStore.count--;
  persistWifiStore();
  return true;
}

// 輕量外網真連線探測 (HTTP 204，能精準區分「真外網」與「校園登入驗證頁 302」，嚴格限制 800ms DNS 與 600ms TCP 逾時絕不觸發看門狗)
bool startNonBlockingInternetProbe() {
  inetProbeClient.stop();
  inetProbeLine = "";
  IPAddress probeIp;
  ESP.wdtFeed();
  if (!WiFi.hostByName("connectivitycheck.gstatic.com", probeIp, 800) ||
      probeIp == IPAddress(0, 0, 0, 0)) {
    Serial.println("[WIFI-AUTO] DNS 無法解析外網 (無外網)");
    return false;
  }
  ESP.wdtFeed();
  inetProbeClient.setTimeout(600);
  if (!inetProbeClient.connect(probeIp, 80)) {
    Serial.println("[WIFI-AUTO] 無法連通外網 80 埠 (無外網)");
    return false;
  }
  inetProbeClient.print("GET /generate_204 HTTP/1.1\r\n"
                        "Host: connectivitycheck.gstatic.com\r\n"
                        "Connection: close\r\n\r\n");
  wifiStateStartMs = millis();
  wifiAutoState = WAUTO_PROBE_WAIT;
  return true;
}

void finishOrAdvanceAutoCandidate(bool currentConnected, bool hasInet) {
  if (hasInet) {
    wifiHasInternet = true;
    wifiAutoState = WAUTO_IDLE;
    Serial.printf("[WIFI-AUTO] ✅ 外網暢通！已鎖定: %s (IP: %s)\n",
                  WiFi.SSID().c_str(), WiFi.localIP().toString().c_str());
    return;
  }

  wifiHasInternet = false;
  if (wifiManualSingle) {
    // 手動指定單一 Wi-Fi：保留連線（即使僅區網投影也不断開）
    wifiAutoState = WAUTO_IDLE;
    if (!currentConnected) {
      WiFi.disconnect(false);
    }
    Serial.printf("[WIFI-AUTO] 手動連線完成：%s (%s)\n",
                  currentConnected ? WiFi.SSID().c_str() : "連線失敗",
                  currentConnected ? "僅區網/無外網" : "已停止搜尋");
    return;
  }

  if (currentConnected && lanFallbackSlot < 0 && currentTryingSlot >= 0) {
    lanFallbackSlot = currentTryingSlot;
    Serial.printf(
        "[WIFI-AUTO] 槽 #%d (%s) 僅區網無外網，列為備援並續測下一組...\n",
        lanFallbackSlot + 1, wifiStore.slots[lanFallbackSlot].ssid);
  }

  autoCandIdx++;
  if (autoCandIdx < autoCandCount) {
    beginConnectSlot(autoCandidates[autoCandIdx], false);
    return;
  }

  // 所有候選都試完了：若有區網備援則保留或退回連該區網，否則切回純 SoftAP
  if (lanFallbackSlot >= 0) {
    if (currentConnected && currentTryingSlot == lanFallbackSlot) {
      wifiAutoState = WAUTO_IDLE;
      Serial.printf("[WIFI-AUTO] 🏠 無外網可用，保留區網連線: %s (IP: %s)\n",
                    WiFi.SSID().c_str(), WiFi.localIP().toString().c_str());
    } else {
      beginConnectSlot(lanFallbackSlot, true);
    }
  } else {
    WiFi.disconnect(false);
    wifiAutoState = WAUTO_IDLE;
    Serial.println("[WIFI-AUTO] 現場無可用記憶 Wi-Fi，已停止搜尋以鎖定 "
                   "192.168.4.1 穩定！");
  }
}

void updateWifiAutoManager(unsigned long now) {
  if (wifiAutoState == WAUTO_IDLE)
    return;

  if (wifiAutoState == WAUTO_SCANNING) {
    int n = WiFi.scanComplete();
    if (n == WIFI_SCAN_RUNNING) {
      if (now - wifiStateStartMs > 6000) {
        WiFi.scanDelete();
        // 掃描異常逾時，改單純嘗試最新第 1 槽
        autoCandidates[0] = 0;
        autoCandCount = (wifiStore.count > 0) ? 1 : 0;
        autoCandIdx = 0;
        if (autoCandCount > 0)
          beginConnectSlot(autoCandidates[0], false);
        else
          wifiAutoState = WAUTO_IDLE;
      }
      return;
    }

    autoCandCount = 0;
    if (n > 0) {
      // 依記憶新舊順序 (0 -> 2)，只篩選現場真的有訊號的 SSID！
      for (int s = 0; s < wifiStore.count; s++) {
        for (int i = 0; i < n; i++) {
          if (WiFi.SSID(i).equals(wifiStore.slots[s].ssid)) {
            autoCandidates[autoCandCount++] = s;
            Serial.printf("[WIFI-AUTO] 現場偵測到記憶槽 #%d: %s (%d dBm)\n",
                          s + 1, wifiStore.slots[s].ssid, WiFi.RSSI(i));
            break;
          }
        }
      }
    }
    WiFi.scanDelete();

    if (autoCandCount == 0) {
      WiFi.disconnect(false);
      wifiAutoState = WAUTO_IDLE;
      Serial.println("[WIFI-AUTO] 現場未偵測到任何已記憶的 Wi-Fi，專注本機熱點 "
                     "192.168.4.1。");
      return;
    }
    autoCandIdx = 0;
    beginConnectSlot(autoCandidates[0], false);
    return;
  }

  if (wifiAutoState == WAUTO_CONNECTING) {
    if (WiFi.status() == WL_CONNECTED) {
      // 遊戲進行中暫緩外網探測，避免任何 DNS/TCP 停頓干擾手感
      if (currentState == STATE_RUNNING) {
        return;
      }
      Serial.printf("[WIFI-AUTO] 已連上 %s (IP: %s)，偵測是否可上外網...\n",
                    WiFi.SSID().c_str(), WiFi.localIP().toString().c_str());
      if (!startNonBlockingInternetProbe()) {
        finishOrAdvanceAutoCandidate(true, false);
      }
      return;
    }
    if (now - wifiStateStartMs >= 7500) {
      Serial.printf("[WIFI-AUTO] 槽 #%d 連線逾時 (st=%d)\n",
                    currentTryingSlot + 1, WiFi.status());
      finishOrAdvanceAutoCandidate(false, false);
    }
    return;
  }

  if (wifiAutoState == WAUTO_PROBE_WAIT) {
    while (inetProbeClient.available()) {
      char c = (char)inetProbeClient.read();
      if (c == '\r' || c == '\n') {
        bool ok = (inetProbeLine.indexOf(" 204") >= 0);
        inetProbeClient.stop();
        finishOrAdvanceAutoCandidate(true, ok);
        return;
      }
      if (inetProbeLine.length() < 48) {
        inetProbeLine += c;
      }
    }
    if (!inetProbeClient.connected() || (now - wifiStateStartMs >= 1800)) {
      bool ok = (inetProbeLine.indexOf(" 204") >= 0);
      inetProbeClient.stop();
      finishOrAdvanceAutoCandidate(true, ok);
    }
    return;
  }

  if (wifiAutoState == WAUTO_FALLBACK_CONNECT) {
    if (WiFi.status() == WL_CONNECTED) {
      wifiHasInternet = false;
      wifiAutoState = WAUTO_IDLE;
      Serial.printf("[WIFI-AUTO] 🏠 已退回區網備援: %s (IP: %s)\n",
                    WiFi.SSID().c_str(), WiFi.localIP().toString().c_str());
      return;
    }
    if (now - wifiStateStartMs >= 7000) {
      WiFi.disconnect(false);
      wifiAutoState = WAUTO_IDLE;
    }
  }
}

// --------------------------- 輔助音效與 LED 控制 ---------------------------
unsigned long ecoTapFlashUntilMs = 0;

void playAsyncTone(unsigned int freq, unsigned long durationMs,
                   bool essential) {
  // 🍃 節能極簡靜音模式：關閉一般遊戲拍擊/結算聲，只保留開機、長按切模式/OTA、尋機呼叫等關鍵系統音
  if (!essential && isEcoActive()) {
    return;
  }
  pinMode(PIN_BUZZER, OUTPUT);
  tone(PIN_BUZZER, freq);
  buzzerOffTime = millis() + durationMs;
  isBuzzerActive = true;
}

void playAsyncTone(unsigned int freq, unsigned long durationMs) {
  playAsyncTone(freq, durationMs, false);
}

void updateBuzzer() {
  if (isBuzzerActive && millis() >= buzzerOffTime) {
    noTone(PIN_BUZZER);
    isBuzzerActive = false;
  }
}

void setLedPwm(uint8_t level) {
  if (level == currentLedPwm)
    return;
  currentLedPwm = level;
  if (level == 0) {
    analogWrite(PIN_LED_EXT, 0);
    digitalWrite(PIN_LED_EXT, LOW);
  } else if (level >= 255) {
    analogWrite(PIN_LED_EXT, 0);
    digitalWrite(PIN_LED_EXT, HIGH);
  } else {
    analogWrite(PIN_LED_EXT, level);
  }
}

void setLeds(bool on, bool forceFull) {
  if (!on) {
    setLedPwm(LED_PWM_OFF);
    return;
  }
  setLedPwm((!forceFull && isEcoActive()) ? LED_PWM_ECO_PLAY : LED_PWM_FULL);
}

void setLeds(bool on) { setLeds(on, false); }

void stopFindMeAlert() {
  findMeActive = false;
  findMeLastStep = -1;
  noTone(PIN_BUZZER);
  isBuzzerActive = false;
}

void updateFindMeAlert(unsigned long now) {
  if (!findMeActive)
    return;
  unsigned long elapsed = now - findMeStartMs;
  if (elapsed >= 2640) {
    stopFindMeAlert();
    return;
  }
  int step = (int)(elapsed / 120);
  if (step != findMeLastStep) {
    findMeLastStep = step;
    if (step == 0 || step == 10)
      playAsyncTone(1568, 95, true); // Sol6（尋機呼叫強制發聲）
    else if (step == 2 || step == 12)
      playAsyncTone(2093, 95, true); // Do7
    else if (step == 4 || step == 14)
      playAsyncTone(2637, 130, true); // Mi7
  }
}

void updateLeds() {
  unsigned long now = millis();
  // 📢 尋機呼叫：無論是否節能皆維持 100% 全亮急閃
  if (findMeActive) {
    setLeds(((now - findMeStartMs) / 80) % 2 == 0, true);
    return;
  }
  if (currentGameMode == MODE_JETPACK && btnPhysState == BTN_STATE_PRESSED) {
    setLeds(true);
    return;
  }

  bool eco = isEcoActive();
  if (currentState == STATE_READY) {
    if (eco) {
      // 🍃 節能待機：拍擊瞬間短亮 120ms (25%)，平時每 3 秒「心跳微閃」60ms (15%) 辨識開機
      // 若為低電量自動節能 (<=20%) 改為每 3 秒雙心跳微閃，遠處一眼辨識需充電！
      if (now < ecoTapFlashUntilMs) {
        setLedPwm(LED_PWM_ECO_PLAY);
      } else {
        unsigned long phase = now % 3000;
        bool pulseOn = (phase < 60) ||
                       (batDetected && batPct <= ECO_AUTO_ON_PCT &&
                        phase >= 180 && phase < 240);
        setLedPwm(pulseOn ? LED_PWM_HEARTBEAT : LED_PWM_OFF);
      }
    } else {
      if (now >= nextLedBlinkTime) {
        ledState = !ledState;
        setLeds(ledState, true);
        nextLedBlinkTime = now + 600;
      }
    }
  } else if (currentState == STATE_RUNNING) {
    if (currentGameMode == MODE_LIGHTNING) {
      // ⚡ 閃電對決：信號響起前燈滅(屏息)，信號響起瞬間一律 100% 全亮！
      setLeds(hasSignaled, true);
    } else if (currentGameMode == MODE_TIME_LORD ||
               currentGameMode == MODE_SPEED_TAPPER ||
               currentGameMode == MODE_DINO || currentGameMode == MODE_CLIFF) {
      setLeds(true); // 標準模式 100%，節能模式 25% 微亮
    }
  } else if (currentState == STATE_RESULT) {
    if (now < cooldownUntilMs) {
      if (now >= nextLedBlinkTime) {
        ledState = !ledState;
        setLeds(ledState);
        nextLedBlinkTime = now + 100;
      }
    } else if (eco) {
      // 🍃 節能等待歸零：每 1.5 秒心跳微閃 100ms，避免玩完沒歸零一直常亮耗電
      setLedPwm(((now % 1500) < 100) ? LED_PWM_HEARTBEAT : LED_PWM_OFF);
    } else {
      setLeds(true, true);
    }
  }
}

// --------------------------- SSE 廣播事件 (極速零延遲＋防死鎖保護)
// ---------------------------
void broadcastSSE(const String &payload) {
  String msg = "data: " + payload + "\n\n";
  size_t msgLen = msg.length();
  for (int i = 0; i < MAX_SSE_CLIENTS; i++) {
    if (!sseClients[i])
      continue;
    if (!sseClients[i].connected()) {
      sseClients[i].stop();
      continue;
    }
    sseClients[i].setNoDelay(true);
    sseClients[i].setTimeout(80);
    // 🛡️ 防死鎖關鍵：若平板鎖屏或訊號中斷造成 TCP 緩衝塞滿，直接踢除幽靈連線，絕不阻塞 5 秒拖垮看門狗！
    if (sseClients[i].availableForWrite() < (int)msgLen) {
      sseClients[i].stop();
      continue;
    }
    sseClients[i].write(msg.c_str(), msgLen);
  }
}

// --------------------------- 稱號判定函式 ---------------------------
String calculateRankTimeLord(long deltaMs) {
  long absDelta = abs(deltaMs);
  if (absDelta == 0)
    return "神之領域 (PERFECT!)";
  if (absDelta <= 50)
    return "人體節拍器 (GODLIKE)";
  if (absDelta <= 150)
    return "時間管理大師 (MASTER)";
  if (absDelta <= 300)
    return "黃金直覺 (EXCELLENT)";
  if (absDelta <= 600)
    return "還算精準 (GOOD)";
  return "時空亂流 (MISS)";
}

String calculateRankTapper(uint32_t hits) {
  if (hits >= 90)
    return "神之手速 (GODSPEED!)";
  if (hits >= 75)
    return "無影神指 (MASTER)";
  if (hits >= 60)
    return "人體加特林 (EXCELLENT)";
  if (hits >= 45)
    return "熱血快手 (PRO)";
  if (hits >= 30)
    return "靈巧節奏 (GOOD)";
  return "佛系慢點 (ROOKIE)";
}

String calculateRankLightning(unsigned long reactMs) {
  if (reactMs <= 180)
    return "超神反應 (CYBORG)";
  if (reactMs <= 220)
    return "神經反射之神 (GODLIKE)";
  if (reactMs <= 280)
    return "電競選手級 (PRO)";
  if (reactMs <= 350)
    return "眼明手快 (EXCELLENT)";
  if (reactMs <= 450)
    return "常人水準 (NORMAL)";
  return "樹懶反應 (SLOTH)";
}

String calculateRankDino(uint32_t score) {
  if (score >= 2000)
    return "史前霸主 (TYRANT)";
  if (score >= 1200)
    return "跑酷大師 (MASTER)";
  if (score >= 600)
    return "迅猛龍神 (RAPTOR)";
  if (score >= 300)
    return "健步如飛 (PRO)";
  if (score >= 100)
    return "新手破殼 (ROOKIE)";
  return "出師未捷 (BABY)";
}

String calculateRankCliff(float distCm, bool busted) {
  if (busted)
    return "粉身碎骨 (WASTED)";
  if (distCm == 0.0f)
    return "封神之境 0.0cm (ABSOLUTE ZERO!)";
  if (distCm <= 1.5f)
    return "神之腳步 (GODLIKE!)";
  if (distCm <= 5.0f)
    return "亡命車神 (MASTER)";
  if (distCm <= 20.0f)
    return "頂級老司機 (PRO)";
  if (distCm <= 50.0f)
    return "安全駕駛 (SAFE)";
  return "膽小烏龜 (CHICKEN)";
}

// --------------------------- 核心按鍵動作邏輯 ---------------------------
void handleActionTrigger() {
  unsigned long now = millis();

  // ---------------- 模式 0：十秒停秒挑戰 ----------------
  if (currentGameMode == MODE_TIME_LORD) {
    if (currentState == STATE_READY) {
      currentState = STATE_RUNNING;
      startTimeMs = now;
      playAsyncTone(1200, 60);

      String json =
          "{\"type\":\"START\",\"mode\":0,\"time\":" + String(startTimeMs) +
          "}";
      broadcastSSE(json);
      Serial.println("[TIME-LORD] 計時啟動狂飆！");
    } else if (currentState == STATE_RUNNING) {
      // 🛡️ 開局 200ms 內防機械彈跳連擊直接定格！
      if (now - startTimeMs < 200) {
        return;
      }
      currentState = STATE_RESULT;
      stopTimeMs = now;
      unsigned long elapsed = stopTimeMs - startTimeMs;
      long delta = (long)elapsed - 10000;
      cooldownUntilMs = now + CELEBRATE_MS;
      hasSentWaitReset = false;

      String rank = calculateRankTimeLord(delta);
      if (abs(delta) <= 50)
        playAsyncTone(1760, 150);
      else
        playAsyncTone(600, 100);

      String json =
          "{\"type\":\"STOP\",\"mode\":0,\"elapsed\":" + String(elapsed) +
          ",\"delta\":" + String(delta) + ",\"rank\":\"" + rank + "\"" +
          ",\"cooldown\":" + String(CELEBRATE_MS) + "}";
      broadcastSSE(json);
      Serial.printf("[TIME-LORD] 定格！時間: %lu ms, 誤差: %ld ms, 評價: %s\n",
                    elapsed, delta, rank.c_str());
    } else if (currentState == STATE_RESULT) {
      if (now < cooldownUntilMs) {
        Serial.println("[GAME] 1 秒慶祝鎖定中，防連點忽略！");
      } else {
        currentState = STATE_READY;
        playAsyncTone(800, 60);
        broadcastSSE("{\"type\":\"RESET\",\"mode\":0}");
        Serial.println("[TIME-LORD] 歸零重置 (00.000)！等待下一次拍擊啟動。");
      }
    }
  }
  // ---------------- 模式 1：十秒狂拍手速王 ----------------
  else if (currentGameMode == MODE_SPEED_TAPPER) {
    if (currentState == STATE_READY) {
      currentState = STATE_RUNNING;
      startTimeMs = now;
      tapperHits = 1;
      setLeds(true);
      playAsyncTone(1400, 60);

      String json =
          "{\"type\":\"START\",\"mode\":1,\"time\":" + String(startTimeMs) +
          ",\"h\":1}";
      broadcastSSE(json);
      Serial.println("[SPEED-TAPPER] 倒數 10 秒狂拍開始！第 1 下！");
    } else if (currentState == STATE_RUNNING) {
      tapperHits++;
      setLeds(true);

      String json = "{\"type\":\"HIT\",\"h\":" + String(tapperHits) + "}";
      broadcastSSE(json);
    } else if (currentState == STATE_RESULT) {
      if (now < cooldownUntilMs) {
        Serial.println("[GAME] 1 秒慶祝鎖定中，防連點忽略！");
      } else {
        currentState = STATE_READY;
        tapperHits = 0;
        playAsyncTone(800, 60);
        broadcastSSE("{\"type\":\"RESET\",\"mode\":1}");
        Serial.println("[SPEED-TAPPER] 歸零重置 (0)！等待下一次狂拍開始。");
      }
    }
  }
  // ---------------- 模式 2：閃電神經對決 ----------------
  else if (currentGameMode == MODE_LIGHTNING) {
    if (currentState == STATE_READY) {
      currentState = STATE_RUNNING;
      startTimeMs = now; // 記錄起跑時間
      signalTriggerTimeMs = now + random(2500, 6000);
      hasSignaled = false;
      signalStartTimeMs = 0;
      setLeds(false);
      playAsyncTone(600, 50);

      String json =
          "{\"type\":\"START\",\"mode\":2,\"time\":" + String(now) + "}";
      broadcastSSE(json);
      Serial.println("[LIGHTNING] 屏息凝神！隨機信號準備中 (2.5~6.0s)...");
    } else if (currentState == STATE_RUNNING) {
      // 🛡️ 開局 250ms 內防彈跳連擊誤判走火搶拍！
      if (now - startTimeMs < 250) {
        return;
      }
      // 邊界容差防卡死：若剛好在信號時間到達當下按下，立即結算信號生效！
      if (!hasSignaled && now >= signalTriggerTimeMs) {
        hasSignaled = true;
        signalStartTimeMs = signalTriggerTimeMs;
      }

      if (!hasSignaled) {
        // ❌ 違規搶拍偷跑！
        currentState = STATE_RESULT;
        cooldownUntilMs =
            now + 400; // 搶拍只鎖定 400ms，防止玩家連點時感覺當機！
        hasSentWaitReset = false;
        playAsyncTone(200, 200);
        setLeds(false);

        String json = "{\"type\":\"STOP\",\"mode\":2,\"fault\":true,\"rank\":"
                      "\"走火出局 (FAULT)\",\"cooldown\":400}";
        broadcastSSE(json);
        Serial.println("[LIGHTNING] 違規搶拍！信號未響即出手，偷跑出局！");
      } else {
        // 🎯 拔槍成功！計算反應毫秒
        unsigned long reactionMs =
            (now >= signalStartTimeMs) ? (now - signalStartTimeMs) : 1;
        currentState = STATE_RESULT;
        cooldownUntilMs = now + CELEBRATE_MS;
        hasSentWaitReset = false;

        String rank = calculateRankLightning(reactionMs);
        if (reactionMs <= 220)
          playAsyncTone(1760, 200);
        else
          playAsyncTone(1000, 150);

        String json =
            "{\"type\":\"STOP\",\"mode\":2,\"fault\":false,\"time\":" +
            String(reactionMs) + ",\"rank\":\"" + rank + "\"" +
            ",\"cooldown\":" + String(CELEBRATE_MS) + "}";
        broadcastSSE(json);
        Serial.printf("[LIGHTNING] 拔槍命中！反應時間: %lu ms, 評價: %s\n",
                      reactionMs, rank.c_str());
      }
    } else if (currentState == STATE_RESULT) {
      if (now < cooldownUntilMs) {
        Serial.println("[GAME] 1 秒慶祝鎖定中，防連點忽略！");
      } else {
        currentState = STATE_READY;
        hasSignaled = false;
        playAsyncTone(800, 60);
        broadcastSSE("{\"type\":\"RESET\",\"mode\":2}");
        Serial.println("[LIGHTNING] 歸零重置！等待下一次對決。");
      }
    }
  }
  // ---------------- 模式 3：經典離線小恐龍 ----------------
  else if (currentGameMode == MODE_DINO) {
    ecoTapFlashUntilMs = now + 120;
    playAsyncTone(1200, 35); // 經典 8-bit 跳躍短音
    broadcastSSE("{\"type\":\"DINO_JUMP\"}");
    Serial.println("[DINO] 拍擊按鈕！小恐龍跳躍 (JUMP)！");
  }
  // ---------------- 模式 4：懸崖勒馬極限煞車 (方案 A：第 1 拍狂飆、第 2
  // 拍急煞) ----------------
  else if (currentGameMode == MODE_CLIFF) {
    if (currentState == STATE_READY) {
      currentState = STATE_RUNNING;
      startTimeMs = now;
      setLeds(true);
      playAsyncTone(1200, 70); // 起跑轟鳴
      String json =
          "{\"type\":\"START\",\"mode\":4,\"time\":" + String(startTimeMs) +
          "}";
      broadcastSSE(json);
      Serial.println("[CLIFF] 第 1 拍！油門一拜，朝萬丈懸崖極速狂飆！");
    } else if (currentState == STATE_RUNNING) {
      // 🛡️ 僅在起跑後 250ms 內防連點彈跳（避免按鍵觸發當下的機械雜訊誤判為煞車）
      if (now - startTimeMs < 250) {
        return;
      }
      currentState = STATE_RESULT;
      stopTimeMs = now;
      unsigned long elapsed = stopTimeMs - startTimeMs;
      cooldownUntilMs = now + CELEBRATE_MS;
      hasSentWaitReset = false;
      playAsyncTone(2400, 160); // 輪胎尖叫煞車急煞音效
      String json =
          "{\"type\":\"BRAKE\",\"mode\":4,\"time\":" + String(stopTimeMs) +
          ",\"elapsed\":" + String(elapsed) +
          ",\"cooldown\":" + String(CELEBRATE_MS) + "}";
      broadcastSSE(json);
      Serial.printf("[CLIFF] 第 2 拍！緊急死踩煞車 (經過 %lu ms)！！\n",
                    elapsed);
    } else if (currentState == STATE_RESULT) {
      if (now < cooldownUntilMs) {
        Serial.println("[GAME] 1 秒慶祝鎖定中，防連點忽略！");
      } else {
        currentState = STATE_READY;
        playAsyncTone(800, 60);
        broadcastSSE("{\"type\":\"RESET\",\"mode\":4}");
        Serial.println("[CLIFF] 歸零重置！車輛倒車回起點，就緒。");
      }
    }
  }
  // ---------------- 模式 5：極限摩天疊疊樂 (Tower Stacker) ----------------
  else if (currentGameMode == MODE_STACKER) {
    ecoTapFlashUntilMs = now + 120;
    playAsyncTone(1100, 35);
    broadcastSSE("{\"type\":\"STACK_DROP\"}");
    Serial.println("[STACKER] 拍擊按鈕！方塊落下堆疊 (DROP)！");
  }
  // ---------------- 模式 6：噴射背包穿洞 (Jetpack Cave) ----------------
  else if (currentGameMode == MODE_JETPACK) {
    setLeds(true);
    playAsyncTone(920, 30);
    broadcastSSE("{\"type\":\"JETPACK_ON\"}");
    Serial.println("[JETPACK] 按下按鈕！噴射背包點火上升 (ON)！");
  }
  // ---------------- 模式 7 & 8：108課綱英文單字雙競技 ----------------
  else if (currentGameMode == MODE_VOCAB_TF ||
           currentGameMode == MODE_VOCAB_RADAR) {
    ecoTapFlashUntilMs = now + 120;
    playAsyncTone(1080, 32);
    uint32_t seed =
        (uint32_t)((micros() ^ ESP.getCycleCount() ^ random(1, 999999)) &
                   0x7FFFFFFF);
    if (seed == 0)
      seed = 12345;
    String json =
        "{\"type\":\"VOCAB_BTN\",\"mode\":" + String(currentGameMode) +
        ",\"seed\":" + String(seed) + "}";
    broadcastSSE(json);
    Serial.printf("[VOCAB] 拍擊按鈕！(模式 %d, seed=%lu)\n", currentGameMode,
                  (unsigned long)seed);
  }
}

// --------------------------- Web 路由處理 ---------------------------
void handleRoot() {
  // 若為 Apple 系統背景網路驗證 (captive.apple.com)，回傳標準 Success 避免 iPad
  // 誤判斷網而跳回原本 Wi-Fi
  if (server.hostHeader().indexOf("captive.apple.com") >= 0) {
    server.send(
        200, "text/html",
        "<HTML><HEAD><TITLE>Success</TITLE></HEAD><BODY>Success</BODY></HTML>");
    return;
  }
  server.sendHeader("Content-Encoding", "gzip");
  server.sendHeader("Cache-Control", "no-cache");
  server.sendHeader("Connection", "close");
  server.send_P(200, "text/html; charset=utf-8",
                reinterpret_cast<const char *>(PAGE_HTML_GZ), PAGE_HTML_GZ_LEN);
}

void handleVirtualButton() {
  int count = 1;
  if (server.hasArg("count")) {
    count = server.arg("count").toInt();
    if (count < 1)
      count = 1;
    if (count > 50)
      count = 50;
  }
  // ⚡ 手速狂拍批次合併廣播：收到多下時一次累加並僅廣播 1 筆最新 HIT，避免瞬間塞爆 lwIP 記憶體！
  if (currentGameMode == MODE_SPEED_TAPPER && count > 1) {
    if (currentState == STATE_READY) {
      handleActionTrigger(); // 第 1 下啟動計時並廣播 START
      count--;
    }
    if (currentState == STATE_RUNNING && count > 0) {
      tapperHits += (uint32_t)count;
      setLeds(true);
      broadcastSSE("{\"type\":\"HIT\",\"h\":" + String(tapperHits) + "}");
    }
  } else {
    for (int i = 0; i < count; i++) {
      handleActionTrigger();
    }
  }
  server.send(200, "text/plain", "OK");
}

void handleVocabData() {
  server.sendHeader("Content-Encoding", "gzip");
  server.sendHeader("Cache-Control", "public, max-age=86400");
  server.sendHeader("Connection", "close");
  server.send_P(200, "text/plain; charset=utf-8",
                reinterpret_cast<const char *>(VOCAB_2000_GZ),
                VOCAB_2000_GZ_LEN);
}

void handleGetCustomVocab() {
  String out = String(useCustomVocab ? "1|" : "0|") + customVocabTitle + "\n" +
               customVocabPayload;
  server.sendHeader("Cache-Control", "no-cache");
  server.sendHeader("Connection", "close");
  server.send(200, "text/plain; charset=utf-8", out);
}

void handleSetCustomVocab() {
  if (server.hasArg("active")) {
    useCustomVocab = (server.arg("active") == "1");
  }
  if (server.hasArg("title")) {
    String t = server.arg("title");
    t.replace("\r", "");
    t.replace("\n", "");
    if (t.length() > 48)
      t = t.substring(0, 48);
    customVocabTitle = t;
  }
  if (server.hasArg("data")) {
    String d = server.arg("data");
    if (d.length() > 4096)
      d = d.substring(0, 4096);
    customVocabPayload = d;
  }
  broadcastSSE("{\"type\":\"CUSTOM_VOCAB_SYNC\"}");
  server.send(200, "application/json", "{\"ok\":true}");
  Serial.printf("[VOCAB-CUSTOM] 同步更新: active=%d, title=%s, bytes=%u\n",
                useCustomVocab ? 1 : 0, customVocabTitle.c_str(),
                (unsigned)customVocabPayload.length());
}

void handleSetMode() {
  if (server.hasArg("set")) {
    int m = server.arg("set").toInt();
    if (m >= 0 && m <= 8) {
      currentGameMode = (GameMode)m;
    }
    currentState = STATE_READY;
    tapperHits = 0;
    hasSignaled = false;
    String json =
        "{\"type\":\"RESET\",\"mode\":" + String(currentGameMode) + "}";
    broadcastSSE(json);
    const char *modeNames[] = {"十秒停秒",   "十秒手速",   "閃電對決",
                               "離線小恐龍", "懸崖勒馬",   "摩天疊疊樂",
                               "噴射背包",   "單字是非戰", "單字雷達四選一"};
    Serial.printf("[GAME] 切換模式為: %s\n", modeNames[currentGameMode]);
  }
  server.send(200, "application/json",
              "{\"mode\":" + String(currentGameMode) + "}");
}

void handleSSE() {
  WiFiClient client = server.client();
  client.setNoDelay(true);

  int slot = -1;
  // 1. 優先尋找空位或已斷線的槽位
  for (int i = 0; i < MAX_SSE_CLIENTS; i++) {
    if (!sseClients[i] || !sseClients[i].connected()) {
      slot = i;
      break;
    }
  }
  // 2. 若全部槽位看似已滿 (常見於 Wi-Fi
  // 切換頻道後遺留的幽靈半開連線)，主動淘汰最舊連線，絕不回 503 鎖死！
  if (slot == -1) {
    slot = 0;
    unsigned long oldest = sseConnectTime[0];
    for (int i = 1; i < MAX_SSE_CLIENTS; i++) {
      if (sseConnectTime[i] < oldest) {
        oldest = sseConnectTime[i];
        slot = i;
      }
    }
    sseClients[slot].stop();
  }

  sseClients[slot] = client;
  sseClients[slot].setNoDelay(true);
  sseClients[slot].setTimeout(120);
  sseConnectTime[slot] = millis();

  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/event-stream;charset=UTF-8");
  client.println("Cache-Control: no-cache");
  client.println("Connection: keep-alive");
  client.println("Access-Control-Allow-Origin: *");
  client.println();

  if (currentState == STATE_RUNNING) {
    String json = "{\"type\":\"START\",\"mode\":" + String(currentGameMode) +
                  ",\"time\":" + String(startTimeMs) +
                  ",\"h\":" + String(tapperHits) + "}";
    client.print("data: " + json + "\n\n");
  } else if (currentState == STATE_READY) {
    client.print("data: {\"type\":\"RESET\",\"mode\":" +
                 String(currentGameMode) + "}\n\n");
  } else {
    client.print("data: {\"type\":\"WAIT_RESET\",\"mode\":" +
                 String(currentGameMode) + "}\n\n");
  }
}

// --------------------------- Wi-Fi 管理 API ---------------------------
void handleWifiStatus() {
  String safeOtaErr = jsonEscape(lastOtaError);
  String safeSavedSsid = jsonEscape(savedWifiSsid);
  String safeCurSsid = jsonEscape(WiFi.SSID());

  const char *stStr = "IDLE";
  if (wifiAutoState == WAUTO_SCANNING)
    stStr = "SCANNING";
  else if (wifiAutoState == WAUTO_CONNECTING ||
           wifiAutoState == WAUTO_FALLBACK_CONNECT)
    stStr = "CONNECTING";
  else if (wifiAutoState == WAUTO_PROBE_WAIT)
    stStr = "TESTING";

  String savedArr = "[";
  for (int i = 0; i < wifiStore.count; i++) {
    if (i > 0)
      savedArr += ",";
    savedArr += "\"" + jsonEscape(String(wifiStore.slots[i].ssid)) + "\"";
  }
  savedArr += "]";

  bool isConn = (WiFi.status() == WL_CONNECTED);
  String json = "{";
  json += "\"connected\":" + String(isConn ? "true" : "false") + ",";
  json +=
      "\"internet\":" + String((isConn && wifiHasInternet) ? "true" : "false") +
      ",";
  json += "\"wifi_state\":\"" + String(stStr) + "\",";
  json += "\"ssid\":\"" + safeCurSsid + "\",";
  json += "\"ip\":\"" + (isConn ? WiFi.localIP().toString() : "") + "\",";
  json += "\"rssi\":" + String(isConn ? WiFi.RSSI() : 0) + ",";
  json += "\"ap_ip\":\"" + WiFi.softAPIP().toString() + "\",";
  json += "\"ap_name\":\"" + String(apName) + "\",";
  json += "\"chip_id\":\"" + String(chipIdHex) + "\",";
  json += "\"mdns\":\"" + String(mdnsHost) + ".local\",";
  json += "\"flash_kb\":" + String(ESP.getFlashChipRealSize() / 1024) + ",";
  json += "\"sketch_kb\":" + String(ESP.getSketchSize() / 1024) + ",";
  json += "\"free_sketch_kb\":" + String(ESP.getFreeSketchSpace() / 1024) + ",";
  json += "\"heap\":" + String(ESP.getFreeHeap()) + ",";
  json += "\"max_blk\":" + String(ESP.getMaxFreeBlockSize()) + ",";
  json += "\"saved_ssid\":\"" + safeSavedSsid + "\",";
  json += "\"saved_list\":" + savedArr + ",";
  json += "\"bat_ok\":" + String(batDetected ? "true" : "false") + ",";
  json += "\"bat_pct\":" + String(batPct) + ",";
  json += "\"bat_v\":" + String(batVolt, 2) + ",";
  json += "\"bat_raw\":" + String(batRawAdc) + ",";
  json += "\"eco\":" + String(isEcoActive() ? "true" : "false") + ",";
  json += "\"eco_manual\":" + String(devPrefs.ecoManual ? "true" : "false") + ",";
  json += "\"eco_auto\":" + String(ecoAutoActive ? "true" : "false") + ",";
  json += "\"tx_dbm\":" + String(isEcoActive() ? ECO_WIFI_TX_DBM : STD_WIFI_TX_DBM, 1) + ",";
  json += "\"rst_reason\":\"" + jsonEscape(bootResetReason) + "\",";
  json += "\"last_ota_err\":\"" + safeOtaErr + "\"";
  json += "}";
  server.send(200, "application/json", json);
}

void handleWifiScan() {
  if (wifiAutoState == WAUTO_SCANNING) {
    WiFi.scanDelete();
    wifiAutoState = WAUTO_IDLE;
  }
  int n = WiFi.scanNetworks();
  String json = "[";
  for (int i = 0; i < n; ++i) {
    if (i > 0)
      json += ",";
    json += "{\"ssid\":\"" + jsonEscape(WiFi.SSID(i)) +
            "\",\"rssi\":" + String(WiFi.RSSI(i)) + ",\"lock\":" +
            String(WiFi.encryptionType(i) == ENC_TYPE_NONE ? "false" : "true") +
            "}";
  }
  json += "]";
  WiFi.scanDelete();
  server.send(200, "application/json", json);
}

void handleWifiConnect() {
  if (!server.hasArg("ssid")) {
    server.send(400, "text/plain", "Missing SSID");
    return;
  }
  String ssid = server.arg("ssid");
  String pass = server.hasArg("pass") ? server.arg("pass") : "";

  Serial.printf("[WIFI] 收到手動連線要求: SSID=%s\n", ssid.c_str());
  saveWifiToEEPROM(ssid, pass);
  wifiManualSingle = true;
  lanFallbackSlot = -1;
  beginConnectSlot(0, false);

  server.send(200, "application/json", "{\"status\":\"CONNECTING\"}");
}

void handleWifiConnectSaved() {
  int slot = server.hasArg("slot") ? server.arg("slot").toInt() : -1;
  if (slot < 0 || slot >= wifiStore.count) {
    server.send(400, "text/plain", "Invalid slot");
    return;
  }
  String ssid = String(wifiStore.slots[slot].ssid);
  String pass = String(wifiStore.slots[slot].pass);
  // 點選已記憶熱點直接移至第 1 槽並連線
  saveWifiToEEPROM(ssid, pass);
  wifiManualSingle = true;
  lanFallbackSlot = -1;
  beginConnectSlot(0, false);
  server.send(200, "application/json", "{\"status\":\"CONNECTING\"}");
}

void handleWifiForget() {
  int slot = server.hasArg("slot") ? server.arg("slot").toInt() : -1;
  if (!forgetWifiSlot(slot)) {
    server.send(400, "text/plain", "Invalid slot");
    return;
  }
  server.send(200, "application/json", "{\"status\":\"OK\"}");
}

void handleWifiAutoSelect() {
  if (wifiStore.count == 0) {
    server.send(400, "text/plain", "No saved Wi-Fi");
    return;
  }
  startAutoWifiScan();
  server.send(200, "application/json", "{\"status\":\"SCANNING\"}");
}

void handleFindButton() {
  findMeActive = true;
  findMeStartMs = millis();
  findMeLastStep = -1;
  Serial.println("[FIND-ME] 📢 收到網頁呼叫按鈕，啟動非阻塞聲光尋機！");
  server.send(200, "application/json", "{\"status\":\"PINGING\"}");
}

void handleSetEco() {
  if (server.hasArg("eco")) {
    bool wantEco = (server.arg("eco") == "1" || server.arg("eco") == "true");
    if (wantEco) {
      devPrefs.ecoManual = 1;
      ecoAutoDismissed = false;
    } else {
      devPrefs.ecoManual = 0;
      if (ecoAutoActive) {
        ecoAutoActive = false;
        ecoAutoDismissed = true;
      }
    }
    persistPrefsToEEPROM();
    applyEcoPowerPolicy(true);
    // 輕短確認音，讓老師聽得到實體盒已切換完成
    playAsyncTone(isEcoActive() ? 660 : 1046, isEcoActive() ? 45 : 70, true);
    String sseJson = "{\"type\":\"ECO\",\"eco\":" +
                     String(isEcoActive() ? "true" : "false") +
                     ",\"eco_manual\":" +
                     String(devPrefs.ecoManual ? "true" : "false") +
                     ",\"eco_auto\":" +
                     String(ecoAutoActive ? "true" : "false") + "}";
    broadcastSSE(sseJson);
  }
  String resp = "{\"eco\":" + String(isEcoActive() ? "true" : "false") +
                ",\"eco_manual\":" +
                String(devPrefs.ecoManual ? "true" : "false") +
                ",\"eco_auto\":" +
                String(ecoAutoActive ? "true" : "false") +
                ",\"tx_dbm\":" +
                String(isEcoActive() ? ECO_WIFI_TX_DBM : STD_WIFI_TX_DBM, 1) +
                "}";
  server.send(200, "application/json", resp);
}

// --------------------------- 雲端 OTA 更新引擎 ---------------------------
void playBlockingTone(unsigned int freq, unsigned long ms) {
  pinMode(PIN_BUZZER, OUTPUT);
  tone(PIN_BUZZER, freq);
  delay(ms);
  noTone(PIN_BUZZER);
}

String extractHostFromUrl(const String &url) {
  int start = url.indexOf("://");
  start = (start >= 0) ? start + 3 : 0;
  int end = url.indexOf('/', start);
  String host = (end >= 0) ? url.substring(start, end) : url.substring(start);
  int colon = host.indexOf(':');
  if (colon >= 0)
    host = host.substring(0, colon);
  return host;
}

void performCloudOTA(const String &url) {
  Serial.printf("[CLOUD-OTA] 🚀 啟動雲端 OTA 一鍵更新: %s\n", url.c_str());
  lastOtaError = "準備更新中...";

  // 1. 三連升調啟動音效（聽到後即可放開按鈕！）
  playBlockingTone(1000, 90);
  delay(35);
  playBlockingTone(1400, 90);
  delay(35);
  playBlockingTone(2000, 140);

  // 2. 關閉 Wi-Fi 省電休眠與任何進行中的自動探測，並暫時恢復滿功率，確保 HTTPS 高速穩定不斷流！
  stopFindMeAlert();
  inetProbeClient.stop();
  wifiAutoState = WAUTO_IDLE;
  WiFi.setSleepMode(WIFI_NONE_SLEEP);
  WiFi.setOutputPower(STD_WIFI_TX_DBM);
  appliedEcoRf = false;

  // 若外部 Wi-Fi 尚未連上、或目前連到的只是無外網區網，依序從 3
  // 組記憶清單找「真能上外網」的 Wi-Fi！
  auto quickBlockingInetCheck = []() -> bool {
    IPAddress ip;
    if (!WiFi.hostByName("connectivitycheck.gstatic.com", ip) ||
        ip == IPAddress(0, 0, 0, 0))
      return false;
    WiFiClient c;
    c.setTimeout(1500);
    if (!c.connect(ip, 80))
      return false;
    c.print("GET /generate_204 HTTP/1.1\r\nHost: "
            "connectivitycheck.gstatic.com\r\nConnection: close\r\n\r\n");
    unsigned long t0 = millis();
    String line = "";
    while (millis() - t0 < 2000 && (c.connected() || c.available())) {
      if (c.available()) {
        char ch = (char)c.read();
        if (ch == '\r' || ch == '\n')
          break;
        if (line.length() < 48)
          line += ch;
      } else {
        delay(10);
        yield();
      }
    }
    c.stop();
    return line.indexOf(" 204") >= 0;
  };

  bool readyForOta = (WiFi.status() == WL_CONNECTED) &&
                     (wifiHasInternet || quickBlockingInetCheck());
  if (!readyForOta && wifiStore.count > 0) {
    Serial.printf("[CLOUD-OTA] 尚未取得外網，掃描並嘗試 %u 組記憶 Wi-Fi...\n",
                  wifiStore.count);
    int found = WiFi.scanNetworks();
    for (int s = 0; s < wifiStore.count && !readyForOta; s++) {
      // 若掃描成功且現場根本沒此 SSID，直接跳過不浪費時間
      if (found > 0) {
        bool seen = false;
        for (int i = 0; i < found; i++) {
          if (WiFi.SSID(i).equals(wifiStore.slots[s].ssid)) {
            seen = true;
            break;
          }
        }
        if (!seen)
          continue;
      }
      Serial.printf("[CLOUD-OTA] 嘗試補連槽 #%d: %s ...\n", s + 1,
                    wifiStore.slots[s].ssid);
      WiFi.disconnect(false);
      WiFi.begin(wifiStore.slots[s].ssid, wifiStore.slots[s].pass);
      unsigned long waitStart = millis();
      bool blink = false;
      while (WiFi.status() != WL_CONNECTED && millis() - waitStart < 9000) {
        blink = !blink;
        setLeds(blink, true);
        delay(200);
        yield();
      }
      if (WiFi.status() == WL_CONNECTED && quickBlockingInetCheck()) {
        wifiHasInternet = true;
        readyForOta = true;
        Serial.printf("[CLOUD-OTA] ✅ 補連成功且外網暢通: %s\n",
                      wifiStore.slots[s].ssid);
      }
    }
    WiFi.scanDelete();
  }

  if (WiFi.status() != WL_CONNECTED || !readyForOta) {
    if (wifiStore.count == 0) {
      lastOtaError = "未設定外部 Wi-Fi (EEPROM 空白)";
    } else if (WiFi.status() == WL_CONNECTED) {
      lastOtaError = "已連 " + WiFi.SSID() + " 但無外網(可能需網頁登入)";
    } else {
      lastOtaError = "現場無可用記憶 Wi-Fi (" + savedWifiSsid +
                     ") st=" + String(WiFi.status());
    }
    Serial.printf("[CLOUD-OTA] ❌ %s\n", lastOtaError.c_str());
    // ❌ Wi-Fi 未連線專屬音效：2 聲短低音「嘟-嘟」（與下載失敗區分！）
    for (int i = 0; i < 2; i++) {
      setLeds(true, true);
      playBlockingTone(250, 140);
      setLeds(false, true);
      delay(90);
    }
    applyEcoPowerPolicy(true);
    return;
  }

  // 3. 釋放背景連線 RAM（停掉 WebServer/SSE/DNS/mDNS，但不切換 WiFi.mode
  // 以免踢斷外部 STA！） 💡 進入連線階段：按鈕燈「恆亮」，明確告知已連上
  // Wi-Fi、正在連線 GitHub
  setLeds(true, true);
  customVocabPayload = "";
  customVocabTitle = "";
  for (int i = 0; i < MAX_SSE_CLIENTS; i++) {
    if (sseClients[i])
      sseClients[i].stop();
  }
  server.stop();
  dnsServer.stop();
  MDNS.end();
  delay(120);
  Serial.printf("[CLOUD-OTA] 釋放記憶體完成，IP: %s, 可用 Heap: %u bytes, "
                "MaxBlk: %u bytes\n",
                WiFi.localIP().toString().c_str(), ESP.getFreeHeap(),
                ESP.getMaxFreeBlockSize());

  // 4. 設定進度燈號、25秒長逾時與四音凱旋成功音效
  // 💡 真正開始下載寫入 Flash 時：每 80ms 翻轉一次 (每秒約閃 6 次俐落極速急閃)
  ESPhttpUpdate.setClientTimeout(
      25000); // 放寬至 25 秒，杜絕慢速 Wi-Fi 握手超時！
  ESPhttpUpdate.rebootOnUpdate(true);
  ESPhttpUpdate.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  ESPhttpUpdate.onProgress([](int cur, int total) {
    static unsigned long lastBlinkMs = 0;
    static bool otaBlink = false;
    unsigned long nowMs = millis();
    if (nowMs - lastBlinkMs >= 80) {
      lastBlinkMs = nowMs;
      otaBlink = !otaBlink;
      digitalWrite(PIN_LED_EXT, otaBlink ? HIGH : LOW);
    }
  });
  ESPhttpUpdate.onEnd([]() {
    digitalWrite(PIN_LED_EXT, HIGH);
    // 🎉 成功過關凱旋四音 (Do-Mi-Sol-高Do)，一聽就知道 100% 燒錄成功！
    playBlockingTone(1046, 90);
    delay(25);
    playBlockingTone(1318, 90);
    delay(25);
    playBlockingTone(1568, 90);
    delay(25);
    playBlockingTone(2093, 240);
    delay(200);
    digitalWrite(PIN_LED_EXT, LOW);
  });

  // 5. 開始下載並寫入 Flash（內建「晶片錯峰排隊 + 隨機退避重試 5
  // 次」，多顆同時按也不撞車！） 先依晶片 ID 隨機錯開 0.2 ~ 3.6
  // 秒，避免多顆同時按下去瞬間擠爆同一個 2.4GHz 頻道！
  unsigned long initialStaggerMs =
      ((ESP.getChipId() % 4) * 900) + random(200, 900);
  Serial.printf("[CLOUD-OTA] 錯峰排隊等待 %lu ms 後開始連線...\n",
                initialStaggerMs);
  unsigned long staggerStart = millis();
  while (millis() - staggerStart < initialStaggerMs) {
    setLeds(((millis() - staggerStart) / 300) % 2 == 0, true);
    delay(50);
    yield();
  }

  t_httpUpdate_return ret = HTTP_UPDATE_FAILED;
  const int MAX_OTA_ATTEMPTS = 5;
  for (int attempt = 1; attempt <= MAX_OTA_ATTEMPTS; attempt++) {
    if (WiFi.status() != WL_CONNECTED) {
      lastOtaError = "下載途中 Wi-Fi 斷線 (st=" + String(WiFi.status()) + ")";
      Serial.println("[CLOUD-OTA] Wi-Fi 途中斷線，中止重試。");
      break;
    }
    setLeds(true, true); // 連線中全亮恆亮
    uint32_t heapBefore = ESP.getFreeHeap();
    uint32_t blkBefore = ESP.getMaxFreeBlockSize();
    Serial.printf("[CLOUD-OTA] 第 %d/%d 次嘗試下載 (Heap: %u, MaxBlk: %u)...\n",
                  attempt, MAX_OTA_ATTEMPTS, heapBefore, blkBefore);

    String sslDiag = "";
    if (url.startsWith("https://")) {
      WiFiClientSecure secureClient;
      secureClient.setInsecure();
      secureClient.setBufferSizes(16384, 512);
      secureClient.setTimeout(25000);
      ret = ESPhttpUpdate.update(secureClient, url);
      if (ret != HTTP_UPDATE_OK) {
        char sslBuf[64] = {0};
        int sslErr = secureClient.getLastSSLError(sslBuf, sizeof(sslBuf));
        if (sslErr != 0) {
          sslDiag = " SSL(" + String(sslErr) + "):" + String(sslBuf);
        }
      }
    } else {
      WiFiClient plainClient;
      plainClient.setTimeout(25000);
      ret = ESPhttpUpdate.update(plainClient, url);
    }

    if (ret == HTTP_UPDATE_OK || ret == HTTP_UPDATE_NO_UPDATES) {
      lastOtaError = "更新成功";
      break;
    }
    int errCode = ESPhttpUpdate.getLastError();
    String errStr = ESPhttpUpdate.getLastErrorString();
    lastOtaError = "Err(" + String(errCode) + ") " + errStr + sslDiag +
                   " [Heap:" + String(heapBefore / 1024) +
                   "K Blk:" + String(blkBefore / 1024) +
                   "K RSSI:" + String(WiFi.RSSI()) + "]";
    Serial.printf("[CLOUD-OTA] 第 %d 次失敗: %s\n", attempt,
                  lastOtaError.c_str());
    if (attempt < MAX_OTA_ATTEMPTS) {
      // 🔀 隨機指數退避 (2~5s -> 4~8s -> 5~10s ->
      // 6~12s)，自動讓道給正在全速下載的按鈕，錯峰接力過關！
      unsigned long minBackoff = (attempt == 1)   ? 2000
                                 : (attempt == 2) ? 4000
                                 : (attempt == 3) ? 5000
                                                  : 6000;
      unsigned long maxBackoff = (attempt == 1)   ? 5000
                                 : (attempt == 2) ? 8000
                                 : (attempt == 3) ? 10000
                                                  : 12000;
      unsigned long waitMs = random(minBackoff, maxBackoff);
      Serial.printf("[CLOUD-OTA] 頻道忙碌，隨機退避 %lu ms 後重試...\n",
                    waitMs);
      unsigned long bStart = millis();
      while (millis() - bStart < waitMs) {
        setLeds(((millis() - bStart) / 250) % 2 == 0);
        delay(50);
        yield();
      }
    }
  }

  // 6. 若 3 次皆未成功重啟，發出「長低音下滑警報」並恢復 DNS/mDNS 服務
  if (ret == HTTP_UPDATE_OK) {
    Serial.println("[CLOUD-OTA] 更新成功，正在自動重啟！");
    return;
  }

  // ❌ 下載/燒錄失敗專屬音效：長低音下滑「嗡——嗚——」
  setLeds(true, true);
  playBlockingTone(420, 260);
  setLeds(false, true);
  delay(60);
  setLeds(true, true);
  playBlockingTone(220, 420);
  currentLedPwm = 255;
  setLeds(false, true);

  // 自動恢復 WebServer + DNS + mDNS + 節能功率設定，絕不當機！
  applyEcoPowerPolicy(true);
  server.begin();
  dnsServer.setErrorReplyCode(DNSReplyCode::NoError);
  dnsServer.start(DNS_PORT, "*", IPAddress(192, 168, 4, 1));
  if (MDNS.begin(mdnsHost)) {
    MDNS.addService("http", "tcp", 80);
  }
  Serial.println("[CLOUD-OTA] 已自動恢復 WebServer、DNS 與 mDNS 網頁服務。");
}

void handleCloudOTA() {
  String url = server.hasArg("url") && server.arg("url").length() > 5
                   ? server.arg("url")
                   : String(DEFAULT_CLOUD_URL);
  Serial.printf("[CLOUD-OTA] 網頁觸發板子端更新: %s\n", url.c_str());

  if (WiFi.status() != WL_CONNECTED) {
    server.send(400, "text/plain", "請先連線至外部 Wi-Fi 才能進行雲端更新！");
    return;
  }

  server.send(200, "text/plain",
              "雲端更新已啟動！按鈕燈將高速閃爍，完成後會自動重開機...");
  delay(150);

  performCloudOTA(url);
}

// --------------------------- 初始化設定 ---------------------------
void setup() {
  Serial.begin(115200);
  delay(100);
  bootResetReason = ESP.getResetReason();
  Serial.println("\n\n========================================");
  Serial.println("⏱️  十秒挑戰雙競技 (Time Lord & Speed Tapper)");
  Serial.printf("[BOOT] 上次重啟原因: %s\n", bootResetReason.c_str());
  Serial.println("========================================");

  pinMode(PIN_BUTTON, INPUT_PULLUP);
  pinMode(PIN_VIRTUAL_GND, OUTPUT);
  digitalWrite(PIN_VIRTUAL_GND, LOW);
  pinMode(PIN_VIRTUAL_GND2, OUTPUT);
  digitalWrite(PIN_VIRTUAL_GND2, LOW);
  pinMode(PIN_LED_EXT, OUTPUT);
  digitalWrite(PIN_LED_EXT, LOW);
  analogWriteRange(255);
  analogWriteFreq(1000);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);

  uint32_t chipId = ESP.getChipId();
  randomSeed(micros() ^ ESP.getCycleCount());
  snprintf(chipIdHex, sizeof(chipIdHex), "%04X", (uint16_t)(chipId & 0xFFFF));
  snprintf(mdnsHost, sizeof(mdnsHost), "%04x", (uint16_t)(chipId & 0xFFFF));
  snprintf(apName, sizeof(apName), "Timer10s_%s", chipIdHex);

  WiFi.mode(WIFI_AP_STA);
  // ⚡ 關閉 Wi-Fi 省電休眠 (DTIM Sleep)，大幅消除連外部區網 IP 時 30~120ms
  // 的隨機延遲！
  WiFi.setSleepMode(WIFI_NONE_SLEEP);
  WiFi.softAPConfig(IPAddress(192, 168, 4, 1), IPAddress(192, 168, 4, 1),
                    IPAddress(255, 255, 255, 0));
  WiFi.softAP(apName, "", 1); // 固定在 Channel 1，絕不隨外部 Wi-Fi 頻道漂移！

  loadWifiFromEEPROM();
  loadPrefsFromEEPROM();

  Serial.printf("[WIFI] 專屬熱點: %s (http://192.168.4.1/)\n", apName);

  if (MDNS.begin(mdnsHost)) {
    MDNS.addService("http", "tcp", 80);
    Serial.printf("[mDNS] 專屬短網址支援: http://%s.local/\n", mdnsHost);
  }

  dnsServer.setErrorReplyCode(DNSReplyCode::NoError);
  dnsServer.start(DNS_PORT, "*", IPAddress(192, 168, 4, 1));

  server.on("/", HTTP_GET, handleRoot);
  server.on("/events", HTTP_GET, handleSSE);
  server.on("/api/vocab", HTTP_GET, handleVocabData);
  server.on("/api/vocab/custom", HTTP_GET, handleGetCustomVocab);
  server.on("/api/vocab/custom", HTTP_POST, handleSetCustomVocab);
  server.on("/api/button", HTTP_POST, handleVirtualButton);
  server.on("/api/mode", HTTP_POST, handleSetMode);
  server.on("/api/mode", HTTP_GET, []() {
    server.send(200, "application/json",
                "{\"mode\":" + String(currentGameMode) + "}");
  });
  server.on("/api/wifi/status", HTTP_GET, handleWifiStatus);
  server.on("/api/wifi/scan", HTTP_GET, handleWifiScan);
  server.on("/api/wifi/connect", HTTP_POST, handleWifiConnect);
  server.on("/api/wifi/connect_saved", HTTP_POST, handleWifiConnectSaved);
  server.on("/api/wifi/forget", HTTP_POST, handleWifiForget);
  server.on("/api/wifi/auto", HTTP_POST, handleWifiAutoSelect);
  server.on("/api/find", HTTP_POST, handleFindButton);
  server.on("/api/eco", HTTP_POST, handleSetEco);
  server.on("/api/ota/cloud", HTTP_POST, handleCloudOTA);

  // 🛡️ iPadOS / iOS / Android / Windows 防跳走模式：
  // 針對各系統的網路連線探測直接回傳「標準驗證成功訊號」，避免
  // iPad/手機因判定「無網際網路」而自動斷線跳回原本有網路的 SSID！
  server.on("/hotspot-detect.html", HTTP_GET, []() {
    server.send(
        200, "text/html",
        "<HTML><HEAD><TITLE>Success</TITLE></HEAD><BODY>Success</BODY></HTML>");
  });
  server.on("/library/test/success.html", HTTP_GET, []() {
    server.send(
        200, "text/html",
        "<HTML><HEAD><TITLE>Success</TITLE></HEAD><BODY>Success</BODY></HTML>");
  });
  server.on("/success.txt", HTTP_GET,
            []() { server.send(200, "text/plain", "success\n"); });
  server.on("/generate_204", HTTP_GET,
            []() { server.send(204, "text/plain", ""); });
  server.on("/gen_204", HTTP_GET, []() { server.send(204, "text/plain", ""); });
  server.on("/mobile/status.php", HTTP_GET,
            []() { server.send(204, "text/plain", ""); });
  server.on("/canonical.html", HTTP_GET, []() {
    server.send(
        200, "text/html",
        "<meta http-equiv=\"refresh\" "
        "content=\"0;url=https://support.mozilla.org/kb/captive-portal\"/>");
  });
  server.on("/ncsi.txt", HTTP_GET,
            []() { server.send(200, "text/plain", "Microsoft NCSI"); });
  server.on("/connecttest.txt", HTTP_GET,
            []() { server.send(200, "text/plain", "Microsoft Connect Test"); });
  server.on("/fwlink", HTTP_GET,
            []() { server.send(200, "text/plain", "Microsoft Connect Test"); });

  server.onNotFound([]() {
    String uri = server.uri();
    String host = server.hostHeader();
    if (host.indexOf("captive.apple.com") >= 0) {
      server.send(200, "text/html",
                  "<HTML><HEAD><TITLE>Success</TITLE></HEAD><BODY>Success</"
                  "BODY></HTML>");
      return;
    }
    if (host.indexOf("connectivitycheck") >= 0 ||
        host.indexOf("clients3.google.com") >= 0) {
      server.send(204, "text/plain", "");
      return;
    }
    // 靜態資源未命中 (如 favicon.ico, .css, .js, .png, .map, /css2) 一律
    // 404，防止反覆傳送 110KB HTML 耗盡 TCP 記憶體！
    if (uri.endsWith(".ico") || uri.endsWith(".css") || uri.endsWith(".js") ||
        uri.endsWith(".png") || uri.endsWith(".map") || uri.endsWith(".jpg") ||
        uri.startsWith("/css2")) {
      server.send(404, "text/plain", "Not Found");
      return;
    }
    server.sendHeader("Location", "http://192.168.4.1/", true);
    server.send(302, "text/plain", "");
  });

  httpUpdater.setup(&server, "/update");
  Serial.println("[OTA] 本地韌體更新: http://192.168.4.1/update");

  sampleBattery(true);
  applyEcoPowerPolicy(true);
  if (batDetected) {
    Serial.printf("[BAT] 偵測到電池電量: %d%% (%.2fV, ADC=%d)\n", batPct, batVolt,
                  batRawAdc);
  } else {
    Serial.printf("[BAT] 未偵測到 A0 電量電阻 (ADC=%d)，自動隱藏電量顯示。\n",
                  batRawAdc);
  }

  server.begin();
  Serial.println("[WEB] 伺服器啟動完成，進入歸零就緒狀態。");

  // 開機確認音（即使在節能模式仍輕嘀 1 聲，明確辨識已成功開機）
  playAsyncTone(880, isEcoActive() ? 45 : 80, true);
}

// --------------------------- 主循環 ---------------------------
void loop() {
  dnsServer.processNextRequest();
  server.handleClient();
  MDNS.update();
  updateBuzzer();
  updateLeds();

  unsigned long now = millis();
  updateFindMeAlert(now);

  // 🌐 3 組記憶 Wi-Fi
  // 非阻塞智慧選網狀態機（自動優先連「真能上外網」的記憶熱點，無外網則保底區網或
  // 192.168.4.1）
  updateWifiAutoManager(now);

  // 🌐 每當成功連上外部 Wi-Fi 或取得新區網 IP 時，立即重啟並重新廣播 mDNS，確保
  // http://<4碼>.local/ 秒速生效！
  if (WiFi.status() == WL_CONNECTED) {
    IPAddress curIp = WiFi.localIP();
    if (curIp != IPAddress(0, 0, 0, 0) && curIp != lastMdnsStaIp) {
      lastMdnsStaIp = curIp;
      MDNS.end();
      if (MDNS.begin(mdnsHost)) {
        MDNS.addService("http", "tcp", 80);
        Serial.printf("[mDNS] 已於新區網 (%s) 重新廣播: http://%s.local/\n",
                      curIp.toString().c_str(), mdnsHost);
      }
    }
  }

  // 💓 SSE 心跳保活與電量平滑取樣 (每 6 秒發送一次；遊戲進行中跳過 ADC 取樣以免干擾 Wi-Fi 與按鍵)
  if (!(currentGameMode == MODE_SPEED_TAPPER &&
        currentState == STATE_RUNNING)) {
    if (now - lastSsePingMs >= 6000) {
      lastSsePingMs = now;
      if (currentState != STATE_RUNNING) {
        sampleBattery(false);
      }
      if (batDetected) {
        broadcastSSE("{\"type\":\"PING\",\"bat\":" + String(batPct) +
                     ",\"bv\":" + String(batVolt, 2) +
                     ",\"eco\":" + String(isEcoActive() ? 1 : 0) +
                     ",\"ea\":" + String(ecoAutoActive ? 1 : 0) + "}");
      } else {
        broadcastSSE("{\"type\":\"PING\",\"eco\":" +
                     String(isEcoActive() ? 1 : 0) + ",\"ea\":0}");
      }
    }
  }

  // 手速狂拍模式：倒數 10 秒時間到自動結算！
  if (currentGameMode == MODE_SPEED_TAPPER && currentState == STATE_RUNNING) {
    if (now - startTimeMs >= 10000) {
      currentState = STATE_RESULT;
      stopTimeMs = now;
      cooldownUntilMs = now + CELEBRATE_MS;
      hasSentWaitReset = false;

      float cps = (float)tapperHits / 10.0;
      String rank = calculateRankTapper(tapperHits);

      if (tapperHits >= 75)
        playAsyncTone(1760, 200);
      else
        playAsyncTone(880, 150);

      String json =
          "{\"type\":\"STOP\",\"mode\":1,\"hits\":" + String(tapperHits) +
          ",\"cps\":" + String(cps, 1) + ",\"rank\":\"" + rank + "\"" +
          ",\"cooldown\":" + String(CELEBRATE_MS) + "}";
      broadcastSSE(json);
      Serial.printf(
          "[SPEED-TAPPER] 10秒時間到！總點擊: %u 下, CPS: %.1f, 評價: %s\n",
          tapperHits, cps, rank.c_str());
    }
  }

  // 閃電對決模式：隨機信號時間到達，瞬間發射綠光與響亮信號！
  if (currentGameMode == MODE_LIGHTNING && currentState == STATE_RUNNING) {
    if (!hasSignaled && now >= signalTriggerTimeMs) {
      hasSignaled = true;
      signalStartTimeMs = now;
      setLeds(true, true); // 閃電信號瞬間一律 100% 全亮！
      playAsyncTone(1800, 150);
      broadcastSSE("{\"type\":\"LIGHTNING_SIGNAL\"}");
      Serial.println("[LIGHTNING] ⚡ 信號暴閃！BANG！火速拔槍！");
    }
  }

  // 懸崖勒馬模式：若狂飆超過 2.8 秒都未踩煞車，判定衝落懸崖粉身碎骨！
  if (currentGameMode == MODE_CLIFF && currentState == STATE_RUNNING) {
    if (now - startTimeMs >= 2800) {
      currentState = STATE_RESULT;
      stopTimeMs = now;
      cooldownUntilMs = now + CELEBRATE_MS;
      hasSentWaitReset = false;
      playAsyncTone(160, 250); // 墜崖慘叫蜂鳴
      broadcastSSE("{\"type\":\"CLIFF_TIMEOUT\",\"mode\":4}");
      Serial.println("[CLIFF] 超時未踩煞車！直直衝落萬丈懸崖，粉身碎骨！");
    }
  }

  // 1 秒慶祝結束後，提示玩家可拍擊歸零
  if (currentState == STATE_RESULT) {
    if (now >= cooldownUntilMs && !hasSentWaitReset) {
      hasSentWaitReset = true;
      broadcastSSE(
          "{\"type\":\"WAIT_RESET\",\"mode\":" + String(currentGameMode) + "}");
      Serial.println("[GAME] 1 秒慶祝結束，提示玩家按按鈕歸零！");
    }
  }

  // --------------------------- 🎯 電競級 0ms 瞬發 Press-Release 按鍵引擎
  // --------------------------- 按下的瞬間 (Falling Edge) 0ms
  // 零延遲立即響應，毫秒不差！ 手速模式 (Mode 1)：鎖定 25ms (支援高達 40
  // CPS)，放開連續保持 8ms 一般模式 (Mode 0, 2, 3, 4)：鎖定 60ms，放開連續保持
  // 18ms，徹底根除任何連擊彈跳！
  int pinVal = digitalRead(PIN_BUTTON);
  unsigned long lockoutMs =
      (currentGameMode == MODE_SPEED_TAPPER) ? 25
      : (currentGameMode == MODE_JETPACK || currentGameMode == MODE_VOCAB_TF)
          ? 40
          : 60;
  unsigned long releaseMs =
      (currentGameMode == MODE_SPEED_TAPPER) ? 8
      : (currentGameMode == MODE_JETPACK || currentGameMode == MODE_VOCAB_TF)
          ? 12
          : 18;

  if (btnPhysState == BTN_STATE_RELEASED) {
    // 當前處於放開狀態：只要檢測到 LOW 且距上次按下 >= lockoutMs，立即 0ms
    // 觸發！
    if (pinVal == LOW) {
      if (now - lastPressTime >= lockoutMs) {
        btnPhysState = BTN_STATE_PRESSED;
        lastPressTime = now;
        btnPressStartTime = now;
        btnReleaseStartTime = 0;
        longPressTriggered = false;
        otaPressTriggered = false;
        if (findMeActive) {
          stopFindMeAlert();
          Serial.println("[FIND-ME] 實體按鈕被拍下，已停止呼叫提示。");
        } else {
          handleActionTrigger(); // ⚡ 零延遲瞬發！
        }
      }
    }
  } else { // btnPhysState == BTN_STATE_PRESSED
    // 👑 實體大按鈕長按 1.8 秒切換模式（長按 1.8
    // 秒強制切換至下一模式並歸零，手速狂拍期間因快速放開絕不誤觸）
    if (!longPressTriggered && (now - btnPressStartTime >= 1800)) {
      longPressTriggered = true;
      int nextMode = ((int)currentGameMode + 1) % 9;
      currentGameMode = (GameMode)nextMode;
      currentState = STATE_READY;
      tapperHits = 0;
      hasSignaled = false;

      // 純非阻塞音效，無 delay()，絕不卡頓主循環！（長按切模式在節能下仍保留關鍵確認音）
      playAsyncTone(1760, isEcoActive() ? 80 : 150, true);
      ecoTapFlashUntilMs = now + 220;
      setLeds(true);
      buzzerOffTime = now + (isEcoActive() ? 80 : 150);

      String json =
          "{\"type\":\"RESET\",\"mode\":" + String(currentGameMode) + "}";
      broadcastSSE(json);

      const char *modeNames[] = {"十秒停秒",   "十秒手速",   "閃電對決",
                                 "離線小恐龍", "懸崖勒馬",   "摩天疊疊樂",
                                 "噴射背包",   "單字是非戰", "單字雷達四選一"};
      Serial.printf("[BUTTON] 實體按鈕長按 1.8s 切換模式為: %s\n",
                    modeNames[currentGameMode]);
    }

    // 🚀 實體大按鈕持續長按 8.0 秒：免開網頁直接觸發 GitHub 雲端 OTA 一鍵更新！
    if (!otaPressTriggered && (now - btnPressStartTime >= 8000)) {
      otaPressTriggered = true;
      Serial.println("[BUTTON] 實體按鈕長按 8.0s！啟動免開網頁 GitHub 雲端 OTA "
                     "一鍵更新！");
      performCloudOTA(String(DEFAULT_CLOUD_URL));
      lastPressTime = millis();
      if (digitalRead(PIN_BUTTON) == HIGH) {
        btnPhysState = BTN_STATE_RELEASED;
        btnReleaseStartTime = 0;
        longPressTriggered = false;
        otaPressTriggered = false;
      }
      return;
    }

    // 嚴格釋放確認：必須完全放開連續保持 HIGH 達 releaseMs，任何 LOW
    // 都會重置釋放計時！
    if (pinVal == HIGH) {
      if (btnReleaseStartTime == 0) {
        btnReleaseStartTime = now;
      }
      if (now - btnReleaseStartTime >= releaseMs) {
        btnPhysState = BTN_STATE_RELEASED;
        btnReleaseStartTime = 0;
        longPressTriggered = false;
        otaPressTriggered = false;

        // 🦖 模式 3 (經典小恐龍)：實體按鍵放開時廣播
        // DINO_RELEASE，達成短按小跳、按住大跳！
        if (currentGameMode == MODE_DINO) {
          broadcastSSE("{\"type\":\"DINO_RELEASE\"}");
        }
        // 🚀 模式 6 (噴射背包)：實體按鍵放開時廣播 JETPACK_OFF，關閉噴射引擎！
        else if (currentGameMode == MODE_JETPACK) {
          setLeds(false);
          broadcastSSE("{\"type\":\"JETPACK_OFF\"}");
        }
      }
    } else {
      btnReleaseStartTime = 0;
    }
  }
}
