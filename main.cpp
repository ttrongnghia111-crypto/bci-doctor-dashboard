#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <WiFiMulti.h>
#include <WiFiUdp.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <WebServer.h>
#include <WebSocketsServer.h>
#include <ESPmDNS.h>
#include <NetBIOS.h>
#include <DNSServer.h>
#include <esp_wifi.h>
#include <math.h>
#include <Preferences.h>
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"
#include <ArduinoOTA.h>
#include <Update.h>

volatile bool isOtaUpdating = false;
volatile bool isOtaReady = false;
void initArduinoOta();

#if __has_include("web_ui.h")
  #include "web_ui.h"
#else
  #include "include/web_ui.h"
#endif

#define USE_INA226       0
#define USE_BATTERY_ADC  1
#define GW_UDP_PORT      4210
#define AP_FIXED_CHANNEL 6

#if __has_include("secrets.h")
  #include "secrets.h"
#else
  const char* WIFI_SSID_1 = "Bộ Môn 78";
  const char* WIFI_PASS_1 = "77889900";
  const char* WIFI_SSID_2 = "Trong Nghia";
  const char* WIFI_PASS_2 = "109876543";
  const char* WIFI_SSID_3 = "Tuyet Nghia";
  const char* WIFI_PASS_3 = "@tuyet1003@";
  const char* AP_SSID     = "kinh-ir";
  const char* AP_PASS     = "12345678";
#endif

enum SensorInputMode : uint8_t {
  INPUT_HYBRID_BOTH = 0,
  INPUT_IR_ONLY     = 1,
  INPUT_NOD_ONLY    = 2
};

enum GlassesNetMode : uint8_t {
  NET_TRY_ROUTER = 0,
  NET_ROUTER     = 1,
  NET_LOCAL_AP   = 2
};

enum CloudCmdAction : uint8_t {
  CLOUD_CMD_NONE           = 0,
  CLOUD_CMD_LOCK_REST      = 1,
  CLOUD_CMD_UNLOCK_REST    = 2,
  CLOUD_CMD_LOCK_CONTROL   = 3,
  CLOUD_CMD_UNLOCK_CONTROL = 4,
  CLOUD_CMD_INPUT_HYBRID   = 5,
  CLOUD_CMD_INPUT_IR       = 6,
  CLOUD_CMD_INPUT_NOD      = 7,
  CLOUD_CMD_R1_ON          = 8,
  CLOUD_CMD_R1_OFF         = 9,
  CLOUD_CMD_R2_ON          = 10,
  CLOUD_CMD_R2_OFF         = 11,
  CLOUD_CMD_SENS_LIGHT     = 12,
  CLOUD_CMD_SENS_HEAVY     = 13,
  CLOUD_CMD_SENS_DUAL      = 14,
  CLOUD_CMD_SPEED_SLOW     = 15,
  CLOUD_CMD_SPEED_MEDIUM   = 16,
  CLOUD_CMD_SPEED_FAST     = 17,
  CLOUD_CMD_RESET_BEDSORE  = 18,
  CLOUD_CMD_AUTO_LOCK_ON   = 19,
  CLOUD_CMD_AUTO_LOCK_OFF  = 20,
  CLOUD_CMD_GW_PWM_L       = 24,
  CLOUD_CMD_GW_PWM_F       = 25,
  CLOUD_CMD_GW_TIMER       = 26,
  CLOUD_CMD_RECONNECT_RTR  = 27,
  CLOUD_CMD_IR_AUTOTUNE    = 28,
  CLOUD_CMD_IMU_AUTOTUNE   = 29,
  CLOUD_CMD_SPEED_VFAST    = 30,
  CLOUD_CMD_REMOTE_UNDO    = 31,
  CLOUD_CMD_RGB_ON         = 32,
  CLOUD_CMD_RGB_OFF        = 33,
  CLOUD_CMD_FORCE_LOCAL_AP = 34
};

void triggerBuzzer(uint8_t pattern);
void updateBuzzer();
void processTCRT5000();
void setInputMode(SensorInputMode mode);
void broadcastInputMode();
void broadcastRelayState();
void sendNetStatusTo(uint8_t num);
void sendGatewayStatusTo(uint8_t num);
void broadcastNetStatus();
void broadcastGatewayStatus();
void applyRelayLocalAndGateway(uint8_t channel, bool state, bool notifyCloud);
bool checkTripleNodToUnlock(unsigned long nowMs);
void loadIrSettings();
void saveIrMinThreshold(float val);
void saveAutoLockSetting(bool en);
void saveIrGazeDirMode(uint8_t mode);
void recalibrateIrBaseline();
void autoTuneIrThreshold();
void sendIrEvent(const char* status, float peak, float thresh, unsigned long durMs, bool veto);
void loadImuSettings();
void saveImuMinDps(float val);
void recalibrateImuBaseline();
void autoTuneImuThreshold();
void sendImuEvent(const char* status, float peakDps, float threshDps, float angleDeg, unsigned long durMs);

void triggerLocalFatigueLock(unsigned long durationSec, String source);
void releaseLocalFatigueLock();
void writeI2CRegister(uint8_t devAddr, uint8_t regAddr, uint8_t val);
uint8_t readI2CRegister(uint8_t devAddr, uint8_t regAddr);
void initLSM6DS3();
void processLSM6DS3();
void setNodMode(uint8_t newMode);
void broadcastNodMode();
void setControlLock(bool lockState);
void broadcastControlLock();
void fireInstantNodEvent(bool isHeavyNod, float angleDeg, float peakDps, float peakTkeo, unsigned long latencyMs);
void initPowerMonitor();
void readPowerMonitor();
void enqueueCloudSentence(const String& sentence, bool highPriority = false);
void syncSentenceToCloud(const String& sentence);
void syncCommandToCloud(const String& cmd);
void syncTelemetryToCloud();
void enqueueCloudAction(CloudCmdAction act, unsigned long durationSec = 0, uint16_t extraVal = 0);
bool dequeueCloudAction(CloudCmdAction &act, unsigned long &durationSec, uint16_t &extraVal);
void parseTelemetryResponseForCmd(const String& resp);
void sanitizeJsonString(const String& in, char* out, size_t outSize);
IPAddress getStaSubnetBroadcast();
void sendUdpRaw(const IPAddress& ip, const char* msg);
void queueGatewayRelayCmd(uint8_t channel, bool state);
void sendSyncToGateway();
void sendRejoinRouterToGateway();
void announceGlassesOnLan();
void processGatewayUdp();
void startGlassesMdns();
void refreshGlassesMdns();
void activateLocalApFallback();
bool probeRouterRecovery();
void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length);
void handleRoot();
void cloudSyncTask(void * parameter);
String urlDecode(const String& in);
void loadWifiSettings();
void saveWifiSettingsToNvs();
void saveOrUpdateWifiEntry(const char* ssid, const char* pass, bool setAsPreferred);
void forgetWifiEntry(const char* ssid);
bool lookupKnownWifiPassword(const char* ssid, char* passOut, size_t passSize);
void rebuildWifiMulti();
void sendWifiManagerSyncTo(uint8_t num);
void broadcastWifiManagerSync();
void enqueueCloudSentenceWithRetry(const String& sentence, bool highPriority, uint8_t retriesLeft);

WiFiMulti* wifiMultiPtr = nullptr;

#define MAX_SAVED_WIFIS 5
struct SavedWifiEntry {
  char ssid[33];
  char pass[65];
};
Preferences wifiPrefs;
SavedWifiEntry savedWifis[MAX_SAVED_WIFIS];
uint8_t savedWifiCount = 0;
char preferredWifiSsid[33] = "";
char preferredWifiPass[65] = "";
uint8_t forgetDefaultWifiMask = 0;

volatile bool pendingWifiScan = false;
volatile bool pendingWifiScanBroadcast = false;
volatile bool pendingWifiRebuild = false;
volatile bool pendingWifiConnectNow = false;
volatile bool pendingWifiMgrStatusBroadcast = false;
volatile bool pendingWifiListBroadcast = false;
char connectTargetSsid[33] = "";
char connectTargetPass[65] = "";
char wifiScanJsonBuf[1400] = "[]";
char wifiMgrStatusBuf[160] = "";
WiFiClientSecure secureClient;
WiFiUDP gwUdp;
DNSServer dnsServer;

const char* CLOUD_SERVER_URL    = "https://kinh-ir.onrender.com/api/logs";
const char* CLOUD_TELEMETRY_URL = "https://kinh-ir.onrender.com/api/telemetry";
const char* CLOUD_COMMAND_URL   = "https://kinh-ir.onrender.com/api/command";

volatile bool enableAutoLock = false;
volatile bool isFatigueLocked = false;
unsigned long fatigueLockStartTime = 0;
unsigned long fatigueLockDurationMs = 30UL * 60UL * 1000UL;
String fatigueLockSource = "GLOBAL";
unsigned long ignoreLockUntil = 0;

volatile GlassesNetMode currentNetMode = NET_TRY_ROUTER;
volatile bool pendingNetBroadcast = false;
volatile bool pendingUdpRebind = false;
volatile bool pendingLanAnnounce = false;
volatile bool pendingRouterBuzzer = false;
volatile bool forceRouterRetry = false;
volatile bool lockLocalApOnly = false;
volatile bool pendingForceLocalAp = false;
volatile bool pendingSerialNetReport = false;
volatile uint8_t activeWsClientCount = 0;
void printNetStatusToSerial(const char* tag = "NET");
char currentNetIpBuf[24] = "0.0.0.0";
bool mdnsIsRunning = false;
unsigned long lastMdnsRefreshMs = 0;

volatile uint8_t pendingRejoinRepeats = 0;
unsigned long lastRejoinRepeatMs = 0;

struct GatewayCmdSlot {
  bool active;
  bool targetState;
  uint16_t cmdId;
  uint8_t retries;
  unsigned long lastSentMs;
};

GatewayCmdSlot gwCmdSlots[2] = {
  { false, false, 0, 0, 0 },
  { false, false, 0, 0, 0 }
};
uint16_t gwCmdSeq = 1;
IPAddress gatewayIP(0, 0, 0, 0);
volatile bool gatewayOnline = false;
unsigned long lastGatewaySeenMs = 0;
bool relayDirtyForGateway = false;

volatile uint8_t gwLightPct = 100;
volatile uint8_t gwFanPct   = 100;
volatile unsigned long gwTimerSec = 0;
volatile float gwC3Temp = 38.0f;
volatile int gwC3Rssi   = -55;

volatile bool isControlLocked = false;
unsigned long unlockNodTimestamps[3] = {0, 0, 0};
uint8_t unlockNodCount = 0;
const unsigned long UNLOCK_TRIPLE_WINDOW_MS = 3500UL;

unsigned long nodHoldStartMs = 0;
bool nodHoldTriggered = false;
float walkingShockEnv = 0.0f;

SemaphoreHandle_t cloudMutex = NULL;

#define CLOUD_LOG_QUEUE_SIZE 8
struct CloudLogItem {
  char sentence[200];
  bool highPriority;
  uint8_t retriesLeft;
};
CloudLogItem cloudLogQueue[CLOUD_LOG_QUEUE_SIZE];
uint8_t cloudLogHead = 0;
uint8_t cloudLogCount = 0;

String lastSentCommunication = "";

#define CLOUD_ACT_QUEUE_SIZE 10
struct CloudActionItem {
  CloudCmdAction action;
  unsigned long durationSec;
  uint16_t extraVal;
};
CloudActionItem cloudActQueue[CLOUD_ACT_QUEUE_SIZE];
uint8_t cloudActHead = 0;
uint8_t cloudActCount = 0;

String pendingCloudCommand = "";
volatile bool pendingTelemetry = false;

void enqueueCloudSentenceWithRetry(const String& sentence, bool highPriority, uint8_t retriesLeft) {
  if (sentence.length() == 0 || !cloudMutex) return;
  if (xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(25)) == pdTRUE) {
    lastSentCommunication = sentence;
    uint8_t slotIdx;
    if (cloudLogCount < CLOUD_LOG_QUEUE_SIZE) {
      slotIdx = (cloudLogHead + cloudLogCount) % CLOUD_LOG_QUEUE_SIZE;
      cloudLogCount++;
    } else {
      int replacePos = -1;
      for (uint8_t i = 0; i < CLOUD_LOG_QUEUE_SIZE; i++) {
        uint8_t idx = (cloudLogHead + i) % CLOUD_LOG_QUEUE_SIZE;
        if (!cloudLogQueue[idx].highPriority) { replacePos = idx; break; }
      }
      if (replacePos >= 0) slotIdx = (uint8_t)replacePos;
      else if (highPriority) { slotIdx = cloudLogHead; cloudLogHead = (cloudLogHead + 1) % CLOUD_LOG_QUEUE_SIZE; }
      else { xSemaphoreGive(cloudMutex); return; }
    }
    strncpy(cloudLogQueue[slotIdx].sentence, sentence.c_str(), sizeof(cloudLogQueue[slotIdx].sentence) - 1);
    cloudLogQueue[slotIdx].sentence[sizeof(cloudLogQueue[slotIdx].sentence) - 1] = '\0';
    cloudLogQueue[slotIdx].highPriority = highPriority;
    cloudLogQueue[slotIdx].retriesLeft = retriesLeft;
    xSemaphoreGive(cloudMutex);
  }
}

void enqueueCloudSentence(const String& sentence, bool highPriority) {
  enqueueCloudSentenceWithRetry(sentence, highPriority, highPriority ? 5 : 1);
}

void syncSentenceToCloud(const String& sentence) {
  bool isEmerg = (sentence.indexOf("SOS") >= 0 || sentence.indexOf("CO GIẬT") >= 0 || sentence.indexOf("KHẨN CẤP") >= 0);
  enqueueCloudSentence(sentence, isEmerg);
}

void syncCommandToCloud(const String& cmd) {
  if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(20)) == pdTRUE) {
    pendingCloudCommand = cmd;
    xSemaphoreGive(cloudMutex);
  }
}

void syncTelemetryToCloud() { pendingTelemetry = true; }

void enqueueCloudAction(CloudCmdAction act, unsigned long durationSec, uint16_t extraVal) {
  if (act == CLOUD_CMD_NONE || !cloudMutex) return;
  if (xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(20)) == pdTRUE) {
    if (cloudActCount < CLOUD_ACT_QUEUE_SIZE) {
      uint8_t idx = (cloudActHead + cloudActCount) % CLOUD_ACT_QUEUE_SIZE;
      cloudActQueue[idx].action = act;
      cloudActQueue[idx].durationSec = durationSec;
      cloudActQueue[idx].extraVal = extraVal;
      cloudActCount++;
    }
    xSemaphoreGive(cloudMutex);
  }
}

bool dequeueCloudAction(CloudCmdAction &act, unsigned long &durationSec, uint16_t &extraVal) {
  bool ok = false;
  if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(10)) == pdTRUE) {
    if (cloudActCount > 0) {
      act = cloudActQueue[cloudActHead].action;
      durationSec = cloudActQueue[cloudActHead].durationSec;
      extraVal = cloudActQueue[cloudActHead].extraVal;
      cloudActHead = (cloudActHead + 1) % CLOUD_ACT_QUEUE_SIZE;
      cloudActCount--;
      ok = true;
    }
    xSemaphoreGive(cloudMutex);
  }
  return ok;
}

void sanitizeJsonString(const String& in, char* out, size_t outSize) {
  size_t j = 0;
  for (size_t i = 0; i < in.length() && j + 2 < outSize; i++) {
    char c = in[i];
    if (c == '"' || c == '\\') { out[j++] = '\\'; out[j++] = c; }
    else if ((uint8_t)c >= 0x20) out[j++] = c;
  }
  out[j] = '\0';
}

#define I2C_SDA_PIN 8
#define I2C_SCL_PIN 9

#if USE_INA226
  #define INA226_I2C_ADDR 0x40
#endif

uint8_t LSM6DS3_ADDR = 0x6A;
#define LSM6DS3_WHO_AM_I   0x0F
#define LSM6DS3_CTRL1_XL   0x10
#define LSM6DS3_CTRL2_G    0x11
#define LSM6DS3_CTRL3_C    0x12
#define LSM6DS3_CTRL7_G    0x16
#define LSM6DS3_CTRL8_XL   0x17
#define LSM6DS3_OUT_TEMP_L 0x20

// GPIO 10, 11 chỉ giữ logic 3.3V dự phòng; tải công suất đã cách ly 100% sang Gateway ESP32-C3 (UDP 4210)
#define RELAY1_PIN 10
#define RELAY2_PIN 11
#if USE_BATTERY_ADC
  #define BATTERY_PIN       7
  #define BAT_CALIB_FACTOR  1.019f
#endif

#define IR_LED_PULSE_PIN  5
#define IR_SENSOR_ADC_PIN 2
#define BUZZER_PIN        4

#ifndef RGB_LED_PIN
  #define RGB_LED_PIN 48
#endif

bool enableIrDebug = false;
bool enableImuDebug = false;
bool enableDevSerial = false;
void executeDevSerialCommand(char c);

enum NodMode : uint8_t {
  NOD_MODE_LIGHT = 0,
  NOD_MODE_HEAVY = 1,
  NOD_MODE_DUAL  = 2
};

struct NodModeProfile {
  float triggerDps;
  float commitDps;
  float commitAngleDeg;
  float minJerk;
  float minTkeo;
  float yawVetoRatio;
  float shockVetoG;
  unsigned long minCommitMs;
  unsigned long maxWindowMs;
  unsigned long cooldownMs;
};

const NodModeProfile PROFILE_LIGHT = { 9.5f, 12.0f, 1.05f, 0.25f, 3.8f, 0.78f, 0.30f, 18, 360, 180 };
const NodModeProfile PROFILE_HEAVY = { 22.0f, 30.0f, 2.80f, 1.10f, 32.0f, 0.65f, 0.26f, 24, 380, 220 };

volatile uint8_t currentNodMode = NOD_MODE_DUAL;
volatile uint8_t currentScanSpeed = 1; // 0=SLOW, 1=MEDIUM, 2=FAST, 3=VFAST

enum NodStateMachine : uint8_t {
  PHASE_IDLE          = 0,
  PHASE_COMMITTING    = 1,
  PHASE_WAIT_REBOUND  = 2,
  PHASE_RECOIL_ABSORB = 3,
  PHASE_COOLDOWN      = 4
};

NodStateMachine nodPhase = PHASE_IDLE;
unsigned long recoilQuietStartMs = 0;
unsigned long reboundWaitStartMs = 0;
bool hasLSM6DS3 = false;
bool gravInitialized = false;
float accX = 0.0f, accY = 0.0f, accZ = 1.0f;
float gyroX = 0.0f, gyroY = 0.0f, gyroZ = 0.0f;
float totalRawGyro = 0.0f;
float accMag = 1.0f;
float sensorTempC = 34.5f;

float gravX = 0.0f, gravY = 0.0f, gravZ = 1.0f;
float baseGyroX = 0.0f, baseGyroY = 0.0f, baseGyroZ = 0.0f;
float compPitchAngle = 0.0f;
float compRollAngle  = 0.0f;
float headTiltFromRestDeg = 0.0f;
int lockedAxisIdx = 0;

float hpPitchState = 0.0f, prevRawPitch = 0.0f, lpStage1 = 0.0f, lpStage2 = 0.0f;
float omegaHist1 = 0.0f, omegaHist2 = 0.0f, currentTkeo = 0.0f, currentJerk = 0.0f, baselineTkeo = 2.0f;
float yawRollNoiseEnv = 0.0f, linearShockEnv = 0.0f;

int activeNodSign = 1;
unsigned long phaseStartMs = 0, lastNodTriggerMs = 0;
float nodIntegratedAngle = 0.0f, nodPeakDps = 0.0f, nodPeakTkeo = 0.0f;
float nodPeakReboundDps = 0.0f, nodReboundAngle = 0.0f, nodAxialPuritySum = 0.0f;
uint16_t nodSampleCount = 0;
float tremorBandEnergy = 0.0f, cfiScore = 12.0f, baselinePeakDps = 32.0f;

uint8_t spasmConfirmCount = 0;
unsigned long lastSpasmAlertMs = 0;

float anchorGravX = 0.0f, anchorGravY = 0.0f, anchorGravZ = 0.0f;
unsigned long postureStaticStartMs = 0, lastBedsoreAlertMs = 0;
const unsigned long BEDSORE_LIMIT_MS = 120UL * 60UL * 1000UL;
volatile uint16_t staticPostureMinutes = 0;

volatile int signalQuality = 0, attention = 0, meditation = 95, blinkStrength = 0;
volatile float lastIrDelta = 0.0f;
String lastNodTypeStr = "NONE";
unsigned long delta = 0, theta = 0;

WebServer server(80);
WebSocketsServer webSocket(81);

bool hasINA226 = false;
float inaBusVoltage = 5.00f, inaCurrent_mA = 110.0f, inaPower_mW = 550.0f, inaShunt_mV = 0.0f;
int batteryPercent = 100;
float batPinMv = 0.0f;
uint8_t batPowerMode = 0;

volatile bool relay1State = false;
volatile bool relay2State = false;

#define BAT_FIXED_CAPACITY_MAH 600.0f

enum PowerSaveStage : uint8_t {
  PWR_STAGE_ACTIVE = 0,
  PWR_STAGE_DOZE   = 1,
  PWR_STAGE_SLEEP  = 2
};

volatile bool isSleeping = false;
extern bool isThermalThrottled;
volatile PowerSaveStage currentPwrStage = PWR_STAGE_ACTIVE;
unsigned long lastActivityTime = 0;
unsigned long autoSleepTimeoutMs = 5UL * 60UL * 1000UL;
const unsigned long ECO_DOZE_TIMEOUT_MS = 45000UL;
unsigned long lastTelemetrySyncTime = 0;
const unsigned long TELEMETRY_INTERVAL_ACTIVE = 5000UL;
const unsigned long TELEMETRY_INTERVAL_DOZE   = 15000UL;
const unsigned long TELEMETRY_INTERVAL_SLEEP  = 30000UL;

void applyPowerStage(PowerSaveStage newStage);
void loadSystemSettings();
void saveSystemSettings();
void setScanSpeed(uint8_t sp, bool broadcastWs = true, bool saveNvs = true);
void setRgbLedEnabled(bool en, bool saveNvs = true);
void flashStatusLedOnce(uint8_t r, uint8_t g, uint8_t b, unsigned long durationMs = 350);
void updateStatusLed();

struct BuzzerStep { bool pinState; uint16_t durationMs; };
const BuzzerStep BUZZER_PATTERN_1[] = { { true, 35 }, { false, 0 } };
const BuzzerStep BUZZER_PATTERN_2[] = { { true, 40 }, { false, 40 }, { true, 60 }, { false, 0 } };
const BuzzerStep BUZZER_PATTERN_3[] = { { true, 180 }, { false, 100 }, { true, 180 }, { false, 100 }, { true, 250 }, { false, 0 } };

uint8_t buzzerCurrentPattern = 0, buzzerStepIndex = 0, buzzerStepCount = 0;
unsigned long buzzerStepStartMs = 0;
const BuzzerStep* buzzerActiveSteps = nullptr;

void triggerBuzzer(uint8_t pattern) {
  if (pattern == 0) {
    buzzerCurrentPattern = 0; buzzerActiveSteps = nullptr;
    digitalWrite(BUZZER_PIN, LOW); return;
  }
  if (buzzerCurrentPattern == 3 && pattern < 3) return;
  buzzerCurrentPattern = pattern; buzzerStepIndex = 0; buzzerStepStartMs = millis();
  if (pattern == 1) { buzzerActiveSteps = BUZZER_PATTERN_1; buzzerStepCount = 2; }
  else if (pattern == 2) { buzzerActiveSteps = BUZZER_PATTERN_2; buzzerStepCount = 4; }
  else if (pattern == 3) { buzzerActiveSteps = BUZZER_PATTERN_3; buzzerStepCount = 6; }
  else { buzzerCurrentPattern = 0; buzzerActiveSteps = nullptr; digitalWrite(BUZZER_PIN, LOW); return; }
  digitalWrite(BUZZER_PIN, buzzerActiveSteps[0].pinState ? HIGH : LOW);
}

void updateBuzzer() {
  if (buzzerCurrentPattern == 0 || buzzerActiveSteps == nullptr) return;
  unsigned long now = millis();
  uint16_t duration = buzzerActiveSteps[buzzerStepIndex].durationMs;
  if (duration == 0 || (now - buzzerStepStartMs >= duration)) {
    buzzerStepIndex++;
    if (buzzerStepIndex >= buzzerStepCount || buzzerActiveSteps[buzzerStepIndex].durationMs == 0) {
      buzzerCurrentPattern = 0; buzzerActiveSteps = nullptr; buzzerStepIndex = 0;
      digitalWrite(BUZZER_PIN, LOW);
    } else {
      buzzerStepStartMs = now;
      digitalWrite(BUZZER_PIN, buzzerActiveSteps[buzzerStepIndex].pinState ? HIGH : LOW);
    }
  }
}

volatile SensorInputMode currentInputMode = INPUT_HYBRID_BOTH;

void broadcastRelayState() {
  char buf[20];
  snprintf(buf, sizeof(buf), "RELAY:%u,%u", relay1State ? 1 : 0, relay2State ? 1 : 0);
  webSocket.broadcastTXT(buf);
}

void applyRelayLocalAndGateway(uint8_t channel, bool state, bool notifyCloud) {
  if (channel == 1) { relay1State = state; digitalWrite(RELAY1_PIN, relay1State ? HIGH : LOW); }
  else if (channel == 2) { relay2State = state; digitalWrite(RELAY2_PIN, relay2State ? HIGH : LOW); }
  else return;
  relayDirtyForGateway = true;
  queueGatewayRelayCmd(channel, state);
  broadcastRelayState();
  if (notifyCloud) syncTelemetryToCloud();
}

static void buildNetStatusPayload(char* buf, size_t bufSize) {
  char ipCopy[24] = "0.0.0.0";
  if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(10)) == pdTRUE) {
    strncpy(ipCopy, currentNetIpBuf, sizeof(ipCopy) - 1);
    ipCopy[sizeof(ipCopy) - 1] = '\0';
    xSemaphoreGive(cloudMutex);
  }
  const char* modeStr = (currentNetMode == NET_ROUTER) ? "ROUTER" : (currentNetMode == NET_LOCAL_AP) ? "LOCAL_AP" : "CONNECTING";
  snprintf(buf, bufSize, "NET:%s,%s", modeStr, ipCopy);
}

static void buildGatewayStatusPayload(char* buf, size_t bufSize) {
  if (gatewayOnline) {
    snprintf(buf, bufSize, "GW:ONLINE,%s,%u,%u,%lu,%.1f,%d",
             gatewayIP.toString().c_str(),
             (unsigned)gwLightPct, (unsigned)gwFanPct,
             gwTimerSec, gwC3Temp, gwC3Rssi);
  } else {
    snprintf(buf, bufSize, "GW:OFFLINE");
  }
}

void sendNetStatusTo(uint8_t num) { char buf[64]; buildNetStatusPayload(buf, sizeof(buf)); webSocket.sendTXT(num, buf); }
void sendGatewayStatusTo(uint8_t num) { char buf[96]; buildGatewayStatusPayload(buf, sizeof(buf)); webSocket.sendTXT(num, buf); }
void broadcastNetStatus() { char buf[64]; buildNetStatusPayload(buf, sizeof(buf)); webSocket.broadcastTXT(buf); }
void broadcastGatewayStatus() { char buf[96]; buildGatewayStatusPayload(buf, sizeof(buf)); webSocket.broadcastTXT(buf); }

void sendGatewayCustomCmd(const char* cmdStr) {
  if (gatewayOnline && gatewayIP[0] != 0) sendUdpRaw(gatewayIP, cmdStr);
  else {
    if (currentNetMode == NET_ROUTER && WiFi.status() == WL_CONNECTED) sendUdpRaw(getStaSubnetBroadcast(), cmdStr);
    if (currentNetMode == NET_LOCAL_AP) sendUdpRaw(IPAddress(192, 168, 4, 255), cmdStr);
    sendUdpRaw(IPAddress(255, 255, 255, 255), cmdStr);
  }
}

void broadcastInputMode() {
  const char* modeStr = (currentInputMode == INPUT_IR_ONLY) ? "INPUT_MODE:IR_ONLY" :
                        (currentInputMode == INPUT_NOD_ONLY) ? "INPUT_MODE:NOD_ONLY" : "INPUT_MODE:HYBRID";
  webSocket.broadcastTXT(modeStr);
}

void setInputMode(SensorInputMode mode) {
  currentInputMode = mode;
  if (mode != INPUT_IR_ONLY) {
    cfiScore = 12.0f;
    ignoreLockUntil = millis() + 120000UL;
  }
  saveSystemSettings();
  broadcastInputMode();
  syncTelemetryToCloud();
}

void triggerLocalFatigueLock(unsigned long durationSec, String source) {
  if (!enableAutoLock && source != "GLOBAL" && source != "SIMULATE") return;
  isFatigueLocked = true;
  fatigueLockStartTime = millis();
  fatigueLockDurationMs = (durationSec > 0 ? durationSec : 1800UL) * 1000UL;
  fatigueLockSource = source;
  triggerBuzzer(3);
  webSocket.broadcastTXT("FATIGUE_LOCK:" + String(fatigueLockDurationMs / 1000UL) + "," + source);
  syncTelemetryToCloud();
}

void releaseLocalFatigueLock() {
  if (isFatigueLocked) {
    isFatigueLocked = false;
    cfiScore = 18.0f;
    ignoreLockUntil = millis() + 30000;
    webSocket.broadcastTXT("FATIGUE_UNLOCK");
    syncTelemetryToCloud();
  }
}

void broadcastNodMode() {
  const char* modeStr = (currentNodMode == NOD_MODE_LIGHT) ? "MODE:LIGHT" :
                        (currentNodMode == NOD_MODE_HEAVY) ? "MODE:HEAVY" : "MODE:DUAL";
  webSocket.broadcastTXT(modeStr);
}

void setNodMode(uint8_t newMode) {
  currentNodMode = newMode % 3;
  nodPhase = PHASE_IDLE;
  recoilQuietStartMs = 0;
  saveSystemSettings();
  broadcastNodMode();
  syncTelemetryToCloud();
}

void broadcastControlLock() {
  webSocket.broadcastTXT(isControlLocked ? "LOCK_CONTROL:ON" : "LOCK_CONTROL:OFF");
}

void setControlLock(bool lockState) {
  isControlLocked = lockState;
  unlockNodCount = 0;
  // Khi Khóa Nghỉ: hạ xung CPU xuống 80MHz tiết kiệm pin (chuẩn Poster); khi Mở: lên lại 160MHz
  if (!isSleeping && !isThermalThrottled) {
    setCpuFrequencyMhz(isControlLocked ? 80 : 160);
  }
  broadcastControlLock();
  syncTelemetryToCloud();
  triggerBuzzer(isControlLocked ? 3 : 2);
}

bool checkTripleNodToUnlock(unsigned long nowMs) {
  if (!isControlLocked && !isSleeping) return false;
  uint8_t validIdx = 0;
  for (uint8_t i = 0; i < unlockNodCount; i++) {
    if (nowMs - unlockNodTimestamps[i] <= UNLOCK_TRIPLE_WINDOW_MS) {
      unlockNodTimestamps[validIdx++] = unlockNodTimestamps[i];
    }
  }
  unlockNodCount = validIdx;
  if (unlockNodCount < 3) unlockNodTimestamps[unlockNodCount++] = nowMs;
  if (isControlLocked) webSocket.broadcastTXT("UNLOCK_PROGRESS:" + String(unlockNodCount));
  if (unlockNodCount >= 3 && (nowMs - unlockNodTimestamps[0] <= UNLOCK_TRIPLE_WINDOW_MS)) {
    unlockNodCount = 0;
    if (isControlLocked) setControlLock(false);
    return true;
  }
  return false;
}

IPAddress getStaSubnetBroadcast() {
  IPAddress ip = WiFi.localIP(), mask = WiFi.subnetMask();
  if (ip[0] == 0) return IPAddress(255, 255, 255, 255);
  return IPAddress((ip[0] & mask[0]) | (~mask[0] & 0xFF), (ip[1] & mask[1]) | (~mask[1] & 0xFF),
                   (ip[2] & mask[2]) | (~mask[2] & 0xFF), (ip[3] & mask[3]) | (~mask[3] & 0xFF));
}

void sendUdpRaw(const IPAddress& ip, const char* msg) {
  if (ip[0] == 0) return;
  gwUdp.beginPacket(ip, GW_UDP_PORT);
  gwUdp.write((const uint8_t*)msg, strlen(msg));
  gwUdp.endPacket();
}

void queueGatewayRelayCmd(uint8_t channel, bool state) {
  if (channel < 1 || channel > 2) return;
  uint8_t idx = channel - 1;
  if (++gwCmdSeq == 0) gwCmdSeq = 1;
  gwCmdSlots[idx] = { true, state, gwCmdSeq, 0, 0 };
}

void sendSyncToGateway() {
  if (gatewayIP[0] == 0) return;
  char buf[24];
  snprintf(buf, sizeof(buf), "CMD:SYNC:%u,%u", relay1State ? 1 : 0, relay2State ? 1 : 0);
  sendUdpRaw(gatewayIP, buf);
}

void sendRejoinRouterToGateway() {
  const char* msg = "CMD:REJOIN_ROUTER";
  if (gatewayIP[0] != 0) sendUdpRaw(gatewayIP, msg);
  sendUdpRaw(IPAddress(192, 168, 4, 255), msg);
  sendUdpRaw(IPAddress(255, 255, 255, 255), msg);
}

void announceGlassesOnLan() {
  char buf[32];
  snprintf(buf, sizeof(buf), "IR_HELLO:%u,%u", relay1State ? 1 : 0, relay2State ? 1 : 0);
  if (currentNetMode == NET_ROUTER && WiFi.status() == WL_CONNECTED) {
    sendUdpRaw(getStaSubnetBroadcast(), buf);
    sendUdpRaw(IPAddress(255, 255, 255, 255), buf);
  } else if (currentNetMode == NET_LOCAL_AP) {
    sendUdpRaw(IPAddress(192, 168, 4, 255), buf);
  }
}

void processGatewayUdp() {
  unsigned long now = millis();
  if (pendingRejoinRepeats > 0 && (now - lastRejoinRepeatMs >= 250)) {
    lastRejoinRepeatMs = now;
    pendingRejoinRepeats = pendingRejoinRepeats - 1;
    sendRejoinRouterToGateway();
  }

  for (uint8_t i = 0; i < 2; i++) {
    if (gwCmdSlots[i].active && (gwCmdSlots[i].lastSentMs == 0 || (now - gwCmdSlots[i].lastSentMs >= 120))) {
      if (gwCmdSlots[i].retries >= 4) {
        gwCmdSlots[i].active = false;
      } else {
        char cmdBuf[36];
        snprintf(cmdBuf, sizeof(cmdBuf), "CMD:R%u:%u,%u", i + 1, gwCmdSlots[i].targetState ? 1 : 0, gwCmdSlots[i].cmdId);
        if (gatewayOnline && gatewayIP[0] != 0) sendUdpRaw(gatewayIP, cmdBuf);
        else {
          if (currentNetMode == NET_ROUTER && WiFi.status() == WL_CONNECTED) sendUdpRaw(getStaSubnetBroadcast(), cmdBuf);
          if (currentNetMode == NET_LOCAL_AP) sendUdpRaw(IPAddress(192, 168, 4, 255), cmdBuf);
          sendUdpRaw(IPAddress(255, 255, 255, 255), cmdBuf);
        }
        gwCmdSlots[i].lastSentMs = now;
        gwCmdSlots[i].retries++;
      }
    }
  }

  int pktSize = gwUdp.parsePacket();
  while (pktSize > 0) {
    char rxBuf[96];
    int len = gwUdp.read(rxBuf, sizeof(rxBuf) - 1);
    if (len > 0) {
      rxBuf[len] = '\0';
      IPAddress senderIP = gwUdp.remoteIP();
      if (senderIP == WiFi.localIP() || senderIP == WiFi.softAPIP()) { pktSize = gwUdp.parsePacket(); continue; }
      if (currentNetMode == NET_ROUTER && senderIP[0] == 192 && senderIP[1] == 168 && senderIP[2] == 4) {
        sendUdpRaw(senderIP, "CMD:REJOIN_ROUTER");
      }
      if (strncmp(rxBuf, "ACK:", 4) == 0) {
        unsigned int ackId = 0; int lVal = 0, fVal = 0;
        int lPct = gwLightPct, fPct = gwFanPct, c3Rssi = gwC3Rssi;
        unsigned long tSec = gwTimerSec; float c3T = gwC3Temp;
        int nRead = sscanf(rxBuf + 4, "%u,%d,%d,%d,%d,%lu,%f,%d",
                           &ackId, &lVal, &fVal, &lPct, &fPct, &tSec, &c3T, &c3Rssi);
        if (nRead >= 3) {
          gatewayIP = senderIP; lastGatewaySeenMs = now;
          if (nRead >= 5) { gwLightPct = constrain(lPct, 15, 100); gwFanPct = constrain(fPct, 35, 100); }
          if (nRead >= 8) { gwTimerSec = tSec; gwC3Temp = c3T; gwC3Rssi = c3Rssi; }
          gatewayOnline = true;
          for (uint8_t i = 0; i < 2; i++) {
            if (gwCmdSlots[i].active && gwCmdSlots[i].cmdId == (uint16_t)ackId) gwCmdSlots[i].active = false;
          }
          if (!gwCmdSlots[0].active && !gwCmdSlots[1].active) relayDirtyForGateway = false;
          bool changed = false;
          if (!gwCmdSlots[0].active && relay1State != (lVal != 0)) { relay1State = (lVal != 0); digitalWrite(RELAY1_PIN, relay1State ? HIGH : LOW); changed = true; }
          if (!gwCmdSlots[1].active && relay2State != (fVal != 0)) { relay2State = (fVal != 0); digitalWrite(RELAY2_PIN, relay2State ? HIGH : LOW); changed = true; }
          broadcastGatewayStatus();
          if (changed) { broadcastRelayState(); syncTelemetryToCloud(); }
        }
      } else if (strncmp(rxBuf, "GW_HELLO:", 9) == 0 || strncmp(rxBuf, "GW_STATE:", 9) == 0) {
        int lVal = 0, fVal = 0;
        int lPct = gwLightPct, fPct = gwFanPct, c3Rssi = gwC3Rssi;
        unsigned long tSec = gwTimerSec; float c3T = gwC3Temp;
        int nRead = sscanf(rxBuf + 9, "%d,%d,%d,%d,%lu,%f,%d",
                           &lVal, &fVal, &lPct, &fPct, &tSec, &c3T, &c3Rssi);
        if (nRead >= 2) {
          bool wasOffline = !gatewayOnline || (gatewayIP != senderIP);
          bool metaChanged = false;
          if (nRead >= 4) {
            if (gwLightPct != constrain(lPct, 15, 100) || gwFanPct != constrain(fPct, 35, 100)) metaChanged = true;
            gwLightPct = constrain(lPct, 15, 100); gwFanPct = constrain(fPct, 35, 100);
          }
          if (nRead >= 7) {
            if (gwTimerSec != tSec || abs(gwC3Rssi - c3Rssi) >= 3) metaChanged = true;
            gwTimerSec = tSec; gwC3Temp = c3T; gwC3Rssi = c3Rssi;
          }
          gatewayIP = senderIP; gatewayOnline = true; lastGatewaySeenMs = now;
          char pongBuf[32];
          snprintf(pongBuf, sizeof(pongBuf), "IR_PONG:%u,%u", relay1State ? 1 : 0, relay2State ? 1 : 0);
          sendUdpRaw(senderIP, pongBuf);
          if (wasOffline || metaChanged || strncmp(rxBuf, "GW_STATE:", 9) == 0) {
            broadcastGatewayStatus();
            if (wasOffline && relayDirtyForGateway) { sendSyncToGateway(); relayDirtyForGateway = false; }
            if (wasOffline) syncTelemetryToCloud();
          }
          bool changed = false;
          if (!gwCmdSlots[0].active && !relayDirtyForGateway && relay1State != (lVal != 0)) { relay1State = (lVal != 0); digitalWrite(RELAY1_PIN, relay1State ? HIGH : LOW); changed = true; }
          if (!gwCmdSlots[1].active && !relayDirtyForGateway && relay2State != (fVal != 0)) { relay2State = (fVal != 0); digitalWrite(RELAY2_PIN, relay2State ? HIGH : LOW); changed = true; }
          if (changed) { broadcastRelayState(); syncTelemetryToCloud(); }
        }
      }
    }
    pktSize = gwUdp.parsePacket();
  }

  if (gatewayOnline && (now - lastGatewaySeenMs > 7500)) {
    gatewayOnline = false;
    broadcastGatewayStatus();
    syncTelemetryToCloud();
  }
}

void writeI2CRegister(uint8_t devAddr, uint8_t regAddr, uint8_t val) {
  Wire.beginTransmission(devAddr); Wire.write(regAddr); Wire.write(val); Wire.endTransmission();
}

uint8_t readI2CRegister(uint8_t devAddr, uint8_t regAddr) {
  Wire.beginTransmission(devAddr); Wire.write(regAddr);
  if (Wire.endTransmission(false) != 0) return 0;
  Wire.requestFrom((uint8_t)devAddr, (uint8_t)1);
  return Wire.available() ? Wire.read() : 0;
}

void initLSM6DS3() {
  LSM6DS3_ADDR = 0x6A;
  Wire.beginTransmission(LSM6DS3_ADDR);
  if (Wire.endTransmission() != 0) {
    LSM6DS3_ADDR = 0x6B;
    Wire.beginTransmission(LSM6DS3_ADDR);
    if (Wire.endTransmission() != 0) { hasLSM6DS3 = false; gravInitialized = false; signalQuality = 200; return; }
  }
  uint8_t whoAmI = readI2CRegister(LSM6DS3_ADDR, LSM6DS3_WHO_AM_I);
  if (whoAmI == 0x69 || whoAmI == 0x6A || whoAmI == 0x6C) {
    hasLSM6DS3 = true; gravInitialized = false; signalQuality = 0;
    writeI2CRegister(LSM6DS3_ADDR, LSM6DS3_CTRL1_XL, 0x5B);
    writeI2CRegister(LSM6DS3_ADDR, LSM6DS3_CTRL2_G, 0x54);
    writeI2CRegister(LSM6DS3_ADDR, LSM6DS3_CTRL3_C, 0x44);
    writeI2CRegister(LSM6DS3_ADDR, LSM6DS3_CTRL7_G, 0x40);
    writeI2CRegister(LSM6DS3_ADDR, LSM6DS3_CTRL8_XL, 0x88);
  } else { hasLSM6DS3 = false; gravInitialized = false; signalQuality = 200; }
}

void fireInstantNodEvent(bool isHeavyNod, float angleDeg, float peakDps, float peakTkeo, unsigned long latencyMs) {
  unsigned long nowMs = millis();
  lastNodTriggerMs = nowMs;

  if (isSleeping) {
    // Cho phép đánh thức bằng 1 nhịp mạnh HOẶC gật/nháy 3 nhịp liên tiếp
    if (isHeavyNod || checkTripleNodToUnlock(nowMs)) {
      lastActivityTime = nowMs; unlockNodCount = 0;
      applyPowerStage(PWR_STAGE_ACTIVE); triggerBuzzer(2);
    }
    return;
  }
  if (currentPwrStage != PWR_STAGE_ACTIVE && !isControlLocked) applyPowerStage(PWR_STAGE_ACTIVE);
  lastActivityTime = nowMs;

  if (isHeavyNod) {
    blinkStrength = constrain((int)(75.0f + (peakDps - 35.0f) * 0.45f), 78, 100);
    lastNodTypeStr = "HEAVY";
  } else {
    blinkStrength = constrain((int)(50.0f + (peakDps - 13.5f) * 0.90f), 52, 77);
    lastNodTypeStr = "LIGHT";
  }

  attention = blinkStrength;
  delta = (unsigned long)(angleDeg * 100.0f);
  theta = (unsigned long)(peakTkeo);

  if (!enableDevSerial && currentInputMode != INPUT_IR_ONLY) {
    if (peakDps < baselinePeakDps * 0.72f) cfiScore = constrain(cfiScore + 1.5f, 0.0f, 100.0f);
    else {
      baselinePeakDps = 0.95f * baselinePeakDps + 0.05f * peakDps;
      cfiScore = constrain(cfiScore + 0.6f, 0.0f, 100.0f);
    }
  }

  if (!enableDevSerial && currentInputMode == INPUT_HYBRID_BOTH && cfiScore >= 75.0f && millis() > ignoreLockUntil) {
    setInputMode(INPUT_IR_ONLY);
    webSocket.broadcastTXT("ALERT:CFI_SWITCH_IR," + String((int)cfiScore));
    enqueueCloudSentence("CẢNH BÁO MỎI CỔ (CFI=" + String((int)cfiScore) + "%): Đã tự động chuyển sang chế độ Chỉ Dùng Mắt để bảo vệ cơ cổ", true);
    if (enableAutoLock && !isFatigueLocked) {
      triggerLocalFatigueLock(1800, "CFI_OVER_75%");
      return;
    }
  }

  if (isControlLocked) {
    if (checkTripleNodToUnlock(nowMs)) return;
    triggerBuzzer(1);
    return;
  }

  triggerBuzzer(isHeavyNod ? 2 : 1);
  char wsPayload[80];
  snprintf(wsPayload, sizeof(wsPayload), "BLINK:%d,%s,%.1f,%.0f,%lu",
           (int)blinkStrength, lastNodTypeStr.c_str(), angleDeg, peakDps, latencyMs);
  webSocket.broadcastTXT(wsPayload);
}

Preferences imuPrefs;
float imuMinTriggerDps = 18.0f;
int8_t imuNodSign = 0;
float lastStrongNodDps = 0.0f;
int8_t lastStrongNodSign = 0;
unsigned long lastValidNodEndMs = 0;
int8_t lastValidNodSign = 0;
bool nodHoldArmed = false;

float imuPeakBuckets[10] = {0};
uint8_t imuPeakBucketIdx = 0;
unsigned long imuPeakBucketStartMs = 0;
bool imuMonActive = false, imuMonClaimed = false;

void sendImuEvent(const char* status, float peakDps, float threshDps, float angleDeg, unsigned long durMs) {
  unsigned long nowMs = millis();

  if (nowMs - lastValidNodEndMs < 1200UL &&
      (strcmp(status, "TOO_WEAK") == 0 || strcmp(status, "TOO_SHORT") == 0 ||
       strcmp(status, "RECOIL_VETO") == 0 || strcmp(status, "GAZE_SHIFT") == 0)) {
    return;
  }
  if (webSocket.connectedClients() > 0) {
    char evBuf[104];
    snprintf(evBuf, sizeof(evBuf), "IMU_EVENT:%s,%.1f,%.1f,%.2f,%lu", status, peakDps, threshDps, angleDeg, durMs);
    webSocket.broadcastTXT(evBuf);
  }
}

void loadImuSettings() {
  if (imuPrefs.begin("imu_cfg", true)) {
    imuMinTriggerDps = constrain(imuPrefs.getFloat("minDps24", 12.5f), 9.0f, 32.0f);
    imuNodSign = (int8_t)imuPrefs.getChar("nSign21", 0);
    if (imuNodSign < -1 || imuNodSign > 1) imuNodSign = 0;
    imuPrefs.end();
  }
}

void saveImuMinDps(float val) {
  imuMinTriggerDps = constrain(val, 9.0f, 45.0f);
  if (imuPrefs.begin("imu_cfg", false)) {
    imuPrefs.putFloat("minDps24", imuMinTriggerDps);
    imuPrefs.putChar("nSign21", (int8_t)imuNodSign);
    imuPrefs.end();
  }
  char cfgBuf[40];
  snprintf(cfgBuf, sizeof(cfgBuf), "IMU_CFG:%.1f,%d", imuMinTriggerDps, enableImuDebug ? 1 : 0);
  webSocket.broadcastTXT(cfgBuf);
}

void recalibrateImuBaseline() {
  gravInitialized = false; nodPhase = PHASE_IDLE; imuMonActive = false;
  nodHoldStartMs = 0; nodHoldTriggered = false; nodHoldArmed = false;
  imuNodSign = 0; lastStrongNodDps = 0.0f; lastStrongNodSign = 0;
  hpPitchState = 0.0f; prevRawPitch = 0.0f; lpStage1 = 0.0f; lpStage2 = 0.0f;
  omegaHist1 = 0.0f; omegaHist2 = 0.0f;
  for (uint8_t i = 0; i < 10; i++) imuPeakBuckets[i] = 0.0f;
  if (imuPrefs.begin("imu_cfg", false)) { imuPrefs.putChar("nSign21", 0); imuPrefs.end(); }
  sendImuEvent("RECAL_0", 0.0f, imuMinTriggerDps, 0.0f, 0);
}

void autoTuneImuThreshold() {
  if (lastStrongNodDps >= 14.0f) {
    if (lastStrongNodSign != 0) imuNodSign = lastStrongNodSign;
    float optimal = constrain(lastStrongNodDps * 0.52f, 11.5f, 28.0f);
    saveImuMinDps(roundf(optimal * 2.0f) / 2.0f);
    sendImuEvent("AUTO_TUNE", lastStrongNodDps, imuMinTriggerDps, 0.0f, 0);
  } else {
    saveImuMinDps(13.0f);
    sendImuEvent("AUTO_TUNE", 0.0f, imuMinTriggerDps, 0.0f, 0);
  }
}

void processLSM6DS3() {
  static unsigned long lastRetryMs = 0;
  if (!hasLSM6DS3) {
    if (millis() - lastRetryMs > 2000) { lastRetryMs = millis(); initLSM6DS3(); }
    return;
  }

  static unsigned long lastSampleMicros = 0;
  unsigned long nowMicros = micros();
  unsigned long imuIntervalUs = isSleeping ? 25000UL : 5000UL;
  if (nowMicros - lastSampleMicros < imuIntervalUs) return;
  float dt = (nowMicros - lastSampleMicros) * 1e-6f;
  if (dt > 0.05f || dt <= 0.0f) dt = 0.005f;
  lastSampleMicros = nowMicros;

  Wire.beginTransmission(LSM6DS3_ADDR);
  Wire.write(LSM6DS3_OUT_TEMP_L);
  if (Wire.endTransmission(false) != 0) { hasLSM6DS3 = false; gravInitialized = false; signalQuality = 200; return; }

  Wire.requestFrom((uint8_t)LSM6DS3_ADDR, (uint8_t)14);
  if (Wire.available() < 14) return;

  int16_t rawTemp = Wire.read() | (Wire.read() << 8);
  int16_t rawGX   = Wire.read() | (Wire.read() << 8);
  int16_t rawGY   = Wire.read() | (Wire.read() << 8);
  int16_t rawGZ   = Wire.read() | (Wire.read() << 8);
  int16_t rawAX   = Wire.read() | (Wire.read() << 8);
  int16_t rawAY   = Wire.read() | (Wire.read() << 8);
  int16_t rawAZ   = Wire.read() | (Wire.read() << 8);

  sensorTempC = 0.995f * sensorTempC + 0.005f * (25.0f + (rawTemp / 16.0f));
  accX  = rawAX * 0.122f / 1000.0f; accY  = rawAY * 0.122f / 1000.0f; accZ  = rawAZ * 0.122f / 1000.0f;
  gyroX = rawGX * 17.50f / 1000.0f; gyroY = rawGY * 17.50f / 1000.0f; gyroZ = rawGZ * 17.50f / 1000.0f;

  unsigned long now = millis();
  totalRawGyro = sqrtf(gyroX * gyroX + gyroY * gyroY + gyroZ * gyroZ);
  accMag = sqrtf(accX * accX + accY * accY + accZ * accZ);

  if (!gravInitialized && accMag > 0.2f) {
    gravX = accX; gravY = accY; gravZ = accZ;
    anchorGravX = accX / accMag; anchorGravY = accY / accMag; anchorGravZ = accZ / accMag;
    baseGyroX = gyroX; baseGyroY = gyroY; baseGyroZ = gyroZ;
    postureStaticStartMs = now; headTiltFromRestDeg = 0.0f;
    nodHoldStartMs = 0; nodHoldTriggered = false; nodHoldArmed = false;
    imuPeakBucketStartMs = now; gravInitialized = true;
    return;
  }

  static unsigned long lastFreeFallMs = 0;
  static float peakFallAcc = 0.0f;
  if (accMag < 0.72f) lastFreeFallMs = now;

  bool hasFallPrecursor = (now - lastFreeFallMs <= 450UL);
  bool fallSampleHit = (accMag >= 2.45f) || (accMag >= 2.15f && totalRawGyro >= 140.0f) || (hasFallPrecursor && accMag >= 2.20f);

  if (fallSampleHit) {
    spasmConfirmCount++;
    if (accMag > peakFallAcc) peakFallAcc = accMag;
    uint8_t reqSamples = (accMag >= 2.95f) ? 2 : 3;
    if (spasmConfirmCount >= reqSamples && (now - lastSpasmAlertMs > 2000)) {
      lastSpasmAlertMs = now;
      spasmConfirmCount = 0;
      float trigAcc = peakFallAcc;
      peakFallAcc = 0.0f;
      triggerBuzzer(3);
      webSocket.broadcastTXT("ALERT:SPASM_FALL," + String(trigAcc, 2) + "," + String(totalRawGyro, 0));
      enqueueCloudSentence("CẢNH BÁO KHẨN CẤP: PHÁT HIỆN CO GIẬT / TÉ NGÃ (||A||=" + String(trigAcc, 1) + "g)", true);
      syncTelemetryToCloud();
    }
  } else {
    spasmConfirmCount = 0;
    peakFallAcc = 0.0f;
  }

  if (nodPhase == PHASE_IDLE && totalRawGyro < 8.5f && fabsf(accMag - 1.0f) < 0.10f && !nodHoldArmed) {
    baseGyroX = 0.992f * baseGyroX + 0.008f * gyroX;
    baseGyroY = 0.992f * baseGyroY + 0.008f * gyroY;
    baseGyroZ = 0.992f * baseGyroZ + 0.008f * gyroZ;
    gravX = 0.990f * gravX + 0.010f * accX;
    gravY = 0.990f * gravY + 0.010f * accY;
    gravZ = 0.990f * gravZ + 0.010f * accZ;
    cfiScore = constrain(cfiScore - 0.003f, 8.0f, 100.0f);
  }

  float gNorm = sqrtf(gravX * gravX + gravY * gravY + gravZ * gravZ);
  if (gNorm < 0.1f) gNorm = 1.0f;
  float uX = gravX / gNorm, uY = gravY / gNorm, uZ = gravZ / gNorm;

  if (postureStaticStartMs == 0) {
    postureStaticStartMs = now; anchorGravX = uX; anchorGravY = uY; anchorGravZ = uZ; staticPostureMinutes = 0;
  } else {
    float dotPosture = constrain(uX * anchorGravX + uY * anchorGravY + uZ * anchorGravZ, -1.0f, 1.0f);
    if (acosf(dotPosture) * 57.29578f > 8.5f) {
      postureStaticStartMs = now; anchorGravX = uX; anchorGravY = uY; anchorGravZ = uZ; staticPostureMinutes = 0;
    } else {
      staticPostureMinutes = (uint16_t)((now - postureStaticStartMs) / 60000UL);
      if ((now - postureStaticStartMs >= BEDSORE_LIMIT_MS) && (now - lastBedsoreAlertMs > 300000UL)) {
        lastBedsoreAlertMs = now;
        webSocket.broadcastTXT("ALERT:BEDSORE_120M");
        enqueueCloudSentence("NHẮC ĐIỀU DƯỠNG: Bệnh nhân nằm nguyên 1 tư thế quá 120 phút", true);
        syncTelemetryToCloud();
      }
    }
  }

  float dGX = gyroX - baseGyroX, dGY = gyroY - baseGyroY, dGZ = gyroZ - baseGyroZ;
  float totalNetGyroMag = sqrtf(dGX * dGX + dGY * dGY + dGZ * dGZ);
  float dotYaw = dGX * uX + dGY * uY + dGZ * uZ;
  float yawRate = fabsf(dotYaw);
  float pVec[3] = { dGX - dotYaw * uX, dGY - dotYaw * uY, dGZ - dotYaw * uZ };
  float perpGyroMag = sqrtf(pVec[0] * pVec[0] + pVec[1] * pVec[1] + pVec[2] * pVec[2]);

  float verticalPurity = perpGyroMag / max(1.0f, totalNetGyroMag);

  if (nodPhase == PHASE_IDLE && yawRate < 14.0f) {
    int maxIdx = (fabsf(pVec[1]) > fabsf(pVec[0])) ? 1 : 0;
    if (fabsf(pVec[2]) > fabsf(pVec[maxIdx])) maxIdx = 2;
    if (maxIdx != lockedAxisIdx && fabsf(pVec[maxIdx]) > 12.0f && fabsf(pVec[maxIdx]) > fabsf(pVec[lockedAxisIdx]) * 1.45f) {
      lockedAxisIdx = maxIdx;
      prevRawPitch = pVec[lockedAxisIdx];
    }
  }

  float signPitch = (pVec[lockedAxisIdx] >= 0.0f) ? 1.0f : -1.0f;
  float rawPitchRate = (fabsf(pVec[lockedAxisIdx]) >= perpGyroMag * 0.55f) ? (perpGyroMag * signPitch) : pVec[lockedAxisIdx];
  int rollAxisIdx = (lockedAxisIdx == 0) ? 1 : 0;
  float rawRollRate = pVec[rollAxisIdx];
  float secondaryRollRate = 0.0f;
  for (int i = 0; i < 3; i++) { if (i != lockedAxisIdx) secondaryRollRate += fabsf(pVec[i]); }
  secondaryRollRate *= 0.28f;

  float accPitchDeg = atan2f(accY, sqrtf(accX * accX + accZ * accZ)) * 57.29578f;
  float accRollDeg  = atan2f(-accX, accZ) * 57.29578f;
  compPitchAngle = 0.96f * (compPitchAngle + rawPitchRate * dt) + 0.04f * accPitchDeg;
  compRollAngle  = 0.96f * (compRollAngle  + rawRollRate  * dt) + 0.04f * accRollDeg;

  float dotAccGrav = constrain((accX * uX + accY * uY + accZ * uZ) / ((accMag > 0.1f) ? accMag : 1.0f), -1.0f, 1.0f);
  headTiltFromRestDeg = 0.92f * headTiltFromRestDeg + 0.08f * (acosf(dotAccGrav) * 57.29578f);

  // Chỉ dùng Cúi đầu 1.35s để MỞ KHÓA (khi đang khóa/ngủ) hoặc khi chủ động bật enableAutoLock
  if (isControlLocked || isSleeping || enableAutoLock) {
    if (fabsf(rawPitchRate) > 18.0f && yawRate < 15.0f) nodHoldArmed = true;
    if (nodHoldArmed && headTiltFromRestDeg >= 13.5f && totalRawGyro < 20.0f && linearShockEnv < 0.25f) {
      if (nodHoldStartMs == 0) nodHoldStartMs = now;
      else if (!nodHoldTriggered && (now - nodHoldStartMs >= 1350UL)) {
        nodHoldTriggered = true; nodHoldArmed = false;
        gravX = accX; gravY = accY; gravZ = accZ; headTiltFromRestDeg = 0.0f;
        if (currentInputMode != INPUT_IR_ONLY) {
          if (isSleeping) { applyPowerStage(PWR_STAGE_ACTIVE); if (isControlLocked) setControlLock(false); return; }
          sendImuEvent("HOLD_LOCK", headTiltFromRestDeg, 13.5f, headTiltFromRestDeg, now - nodHoldStartMs);
          setControlLock(!isControlLocked);
        }
        nodPhase = PHASE_RECOIL_ABSORB; recoilQuietStartMs = 0; phaseStartMs = now;
        return;
      }
    } else if (headTiltFromRestDeg < 8.5f || (nodHoldStartMs > 0 && now - nodHoldStartMs > 3000UL)) {
      nodHoldStartMs = 0; nodHoldTriggered = false;
      if (headTiltFromRestDeg < 8.5f && totalRawGyro < 10.0f) nodHoldArmed = false;
    }
  } else {
    nodHoldArmed = false; nodHoldStartMs = 0; nodHoldTriggered = false;
  }

  hpPitchState = 0.953f * (hpPitchState + rawPitchRate - prevRawPitch);
  prevRawPitch = rawPitchRate;
  lpStage1 = 0.68f * lpStage1 + 0.32f * hpPitchState;
  lpStage2 = 0.68f * lpStage2 + 0.32f * lpStage1;
  float cleanPitchRate = lpStage2;
  float absPitchRate = fabsf(cleanPitchRate);

  if (currentPwrStage == PWR_STAGE_DOZE && absPitchRate > 12.0f) {
    lastActivityTime = now; applyPowerStage(PWR_STAGE_ACTIVE);
  }

  if (now - imuPeakBucketStartMs >= 500) {
    imuPeakBucketStartMs = now;
    imuPeakBucketIdx = (imuPeakBucketIdx + 1) % 10;
    imuPeakBuckets[imuPeakBucketIdx] = absPitchRate;
  } else if (absPitchRate > imuPeakBuckets[imuPeakBucketIdx]) {
    imuPeakBuckets[imuPeakBucketIdx] = absPitchRate;
  }

  float highFreqTremor = fabsf(hpPitchState - cleanPitchRate);
  tremorBandEnergy = 0.95f * tremorBandEnergy + 0.05f * highFreqTremor;
  if (!enableDevSerial && tremorBandEnergy > 4.5f && !isSleeping) cfiScore = constrain(cfiScore + 0.005f, 0.0f, 100.0f);

  float rawTkeo = (cleanPitchRate * cleanPitchRate) - (omegaHist1 * omegaHist2);
  currentTkeo = (rawTkeo > 0.0f) ? rawTkeo : 0.0f;
  currentJerk = fabsf(cleanPitchRate - omegaHist1);
  omegaHist2 = omegaHist1; omegaHist1 = cleanPitchRate;

  if (nodPhase == PHASE_IDLE && absPitchRate < 8.0f) {
    baselineTkeo = constrain(0.992f * baselineTkeo + 0.008f * currentTkeo, 1.5f, 14.0f);
  }

  yawRollNoiseEnv = 0.76f * yawRollNoiseEnv + 0.24f * (yawRate + 0.35f * secondaryRollRate);
  float instantLinearShock = fabsf(accMag - gNorm);
  linearShockEnv  = 0.72f * linearShockEnv  + 0.28f * instantLinearShock;
  walkingShockEnv = 0.96f * walkingShockEnv + 0.04f * instantLinearShock;

  const NodModeProfile& activeProf = (isSleeping || currentNodMode == NOD_MODE_HEAVY) ? PROFILE_HEAVY : PROFILE_LIGHT;
  float userThreshScale = imuMinTriggerDps / 12.5f;
  float fatigueAssistScale = (!isSleeping && currentNodMode != NOD_MODE_HEAVY && cfiScore > 35.0f)
                             ? constrain(1.0f - ((cfiScore - 35.0f) / 160.0f), 0.80f, 1.0f) : 1.0f;
  float totalScale        = userThreshScale * fatigueAssistScale;
  float dynTriggerDps     = activeProf.triggerDps * totalScale;
  float dynCommitDps      = activeProf.commitDps * totalScale;
  float dynCommitAngleDeg = activeProf.commitAngleDeg * constrain(totalScale, 0.80f, 1.50f);
  float dynMinTkeo        = min(activeProf.minTkeo * 2.2f, max(activeProf.minTkeo * totalScale * 0.75f, baselineTkeo * 1.8f));

  switch (nodPhase) {
    case PHASE_IDLE: {
      if (now - lastValidNodEndMs < 420UL) break;
      if (absPitchRate >= dynTriggerDps) {
        int8_t candidateSign = (cleanPitchRate >= 0.0f) ? 1 : -1;
        bool isRecoilBounce = (lastValidNodSign != 0 && candidateSign != lastValidNodSign && (now - lastValidNodEndMs < 620UL));
        if (isRecoilBounce) {
          sendImuEvent("RECOIL_VETO", absPitchRate, dynTriggerDps, 0.0f, 0);
          nodPhase = PHASE_IDLE; break;
        }
        if (verticalPurity < 0.52f || yawRollNoiseEnv >= (absPitchRate * activeProf.yawVetoRatio)) {
          sendImuEvent("YAW_VETO", absPitchRate, dynTriggerDps, 0.0f, 0);
          nodPhase = PHASE_IDLE; break;
        }
        if (linearShockEnv >= activeProf.shockVetoG) {
          sendImuEvent("SHOCK_VETO", absPitchRate, dynTriggerDps, 0.0f, 0);
          nodPhase = PHASE_IDLE; break;
        }
        if (currentJerk >= activeProf.minJerk && currentTkeo >= (dynMinTkeo * 0.50f)) {
          nodPhase = PHASE_COMMITTING;
          activeNodSign = candidateSign;
          phaseStartMs = now;
          nodIntegratedAngle = absPitchRate * dt;
          nodPeakDps = absPitchRate;
          nodPeakTkeo = currentTkeo;
          nodAxialPuritySum = verticalPurity;
          nodSampleCount = 1;
        }
      }
      break;
    }

    case PHASE_COMMITTING: {
      unsigned long elapsedMs = now - phaseStartMs;
      float signedRate = cleanPitchRate * activeNodSign;
      if (signedRate > 0.0f) {
        nodIntegratedAngle += signedRate * dt;
        if (signedRate > nodPeakDps) nodPeakDps = signedRate;
        if (currentTkeo > nodPeakTkeo) nodPeakTkeo = currentTkeo;
        nodAxialPuritySum += verticalPurity;
        nodSampleCount++;
      }

      float meanPurity = nodAxialPuritySum / max((uint16_t)1, nodSampleCount);
      if (meanPurity < 0.50f || yawRollNoiseEnv > (nodPeakDps * activeProf.yawVetoRatio)) {
        sendImuEvent("YAW_VETO", nodPeakDps, dynCommitDps, nodIntegratedAngle, elapsedMs);
        nodPhase = PHASE_IDLE; break;
      }
      if (linearShockEnv > activeProf.shockVetoG) {
        sendImuEvent("SHOCK_VETO", nodPeakDps, dynCommitDps, nodIntegratedAngle, elapsedMs);
        nodPhase = PHASE_IDLE; break;
      }
      if (nodIntegratedAngle > 18.0f) {
        sendImuEvent("GAZE_SHIFT", nodPeakDps, dynCommitDps, nodIntegratedAngle, elapsedMs);
        nodPhase = PHASE_RECOIL_ABSORB; recoilQuietStartMs = 0; phaseStartMs = now;
        break;
      }

      bool stroke1Qualified = (elapsedMs >= activeProf.minCommitMs) &&
                              (nodIntegratedAngle >= dynCommitAngleDeg) &&
                              (nodPeakDps >= dynCommitDps) &&
                              (nodPeakTkeo >= dynMinTkeo);

      if (stroke1Qualified && (signedRate < (nodPeakDps * 0.65f) || elapsedMs >= 45)) {
        lastStrongNodDps  = nodPeakDps;
        lastStrongNodSign = activeNodSign;
        lastValidNodEndMs = now;
        lastValidNodSign  = activeNodSign;

        if (currentInputMode == INPUT_IR_ONLY) {
          sendImuEvent("IR_ONLY", nodPeakDps, dynCommitDps, nodIntegratedAngle, elapsedMs);
        } else {
          bool isHeavy = isSleeping || (currentNodMode == NOD_MODE_HEAVY) ||
                         (currentNodMode == NOD_MODE_DUAL &&
                          ((nodPeakDps >= PROFILE_HEAVY.commitDps * totalScale && nodPeakTkeo >= PROFILE_HEAVY.minTkeo) ||
                           (nodIntegratedAngle >= PROFILE_HEAVY.commitAngleDeg && nodPeakDps >= 28.0f)));
          sendImuEvent(isHeavy ? "NOD_HEAVY" : "NOD_LIGHT", nodPeakDps, dynCommitDps, nodIntegratedAngle, elapsedMs);
          fireInstantNodEvent(isHeavy, nodIntegratedAngle, nodPeakDps, nodPeakTkeo, elapsedMs);
        }

        nodPhase = PHASE_RECOIL_ABSORB;
        recoilQuietStartMs = 0;
        phaseStartMs = now;
        break;
      }

      if (signedRate < (dynTriggerDps * 0.30f) || elapsedMs > activeProf.maxWindowMs) {
        sendImuEvent((elapsedMs < activeProf.minCommitMs) ? "TOO_SHORT" : "TOO_WEAK",
                     nodPeakDps, dynCommitDps, nodIntegratedAngle, elapsedMs);
        nodPhase = PHASE_IDLE;
      }
      break;
    }
    

    case PHASE_WAIT_REBOUND:
      nodPhase = PHASE_RECOIL_ABSORB;
      break;

    case PHASE_RECOIL_ABSORB: {
      if (absPitchRate < 9.0f) {
        if (recoilQuietStartMs == 0) recoilQuietStartMs = now;
        if (now - recoilQuietStartMs >= 50) {
          recoilQuietStartMs = 0;
          lastValidNodEndMs = now;
          nodPhase = PHASE_COOLDOWN;
          phaseStartMs = now;
        }
      } else {
        recoilQuietStartMs = 0;
      }
      if (now - phaseStartMs > 220) {
        recoilQuietStartMs = 0;
        lastValidNodEndMs = now;
        nodPhase = PHASE_COOLDOWN;
        phaseStartMs = now;
      }
      break;
    }

    case PHASE_COOLDOWN: {
      if (now - lastNodTriggerMs >= 550UL) nodPhase = PHASE_IDLE;
      break;
    }
  }

  if (enableImuDebug) {
    static unsigned long lastImuWebDebugMs = 0;
    if (now - lastImuWebDebugMs >= 75) {
      lastImuWebDebugMs = now;
      if (webSocket.connectedClients() > 0) {
        float peak5s = 0.0f;
        for (uint8_t i = 0; i < 10; i++) { if (imuPeakBuckets[i] > peak5s) peak5s = imuPeakBuckets[i]; }
        char imuMsg[112];
        snprintf(imuMsg, sizeof(imuMsg), "IMU_DEBUG:%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%d",
                 compPitchAngle, compRollAngle, absPitchRate, dynCommitDps,
                 yawRollNoiseEnv, peak5s, imuMinTriggerDps, lockedAxisIdx);
        webSocket.broadcastTXT(imuMsg);
      }
    }
  }
}

Preferences irPrefs;
Preferences sysPrefs;
volatile bool rgbLedEnabled = true;
unsigned long rgbFlashUntilMs = 0;
uint8_t rgbFlashR = 0, rgbFlashG = 0, rgbFlashB = 0;
bool batAdcFallback = true;
float rawMeasuredBatVolt = 0.0f;

void saveSystemSettings() {
  if (sysPrefs.begin("sys_cfg", false)) {
    sysPrefs.putUChar("inMode",  (uint8_t)currentInputMode);
    sysPrefs.putUChar("nodMode", (uint8_t)currentNodMode);
    sysPrefs.putUChar("scanSpd", (uint8_t)currentScanSpeed);
    uint16_t sleepMins = constrain((int)(autoSleepTimeoutMs / 60000UL), 1, 60);
    sysPrefs.putUShort("slpMin", sleepMins);
    sysPrefs.putBool("rgbEn2", rgbLedEnabled);
    sysPrefs.end();
  }
}

void loadSystemSettings() {
  if (sysPrefs.begin("sys_cfg", true)) {
    uint8_t inM = sysPrefs.getUChar("inMode", (uint8_t)INPUT_HYBRID_BOTH);
    currentInputMode = (inM <= INPUT_NOD_ONLY) ? (SensorInputMode)inM : INPUT_HYBRID_BOTH;

    uint8_t nodM = sysPrefs.getUChar("nodMode", (uint8_t)NOD_MODE_DUAL);
    currentNodMode = (nodM <= (uint8_t)NOD_MODE_DUAL) ? nodM : (uint8_t)NOD_MODE_DUAL;

    uint8_t spd = sysPrefs.getUChar("scanSpd", 1);
    currentScanSpeed = (spd <= 3) ? spd : 1;

    uint16_t slpM = sysPrefs.getUShort("slpMin", 5);
    if (slpM < 1 || slpM > 60) slpM = 5;
    autoSleepTimeoutMs = (unsigned long)slpM * 60UL * 1000UL;

    rgbLedEnabled = sysPrefs.getBool("rgbEn2", true); 
    sysPrefs.end();
  }
}

void setScanSpeed(uint8_t sp, bool broadcastWs, bool saveNvs) {
  currentScanSpeed = (sp <= 3) ? sp : 1;
  if (saveNvs) saveSystemSettings();
  if (broadcastWs) {
    const char* s = (currentScanSpeed == 0) ? "SCAN_SPEED:SLOW" :
                    (currentScanSpeed == 2) ? "SCAN_SPEED:FAST" :
                    (currentScanSpeed == 3) ? "SCAN_SPEED:VFAST" : "SCAN_SPEED:MEDIUM";
    webSocket.broadcastTXT(s);
  }
  syncTelemetryToCloud();
}

void setRgbLedEnabled(bool en, bool saveNvs) {
  rgbLedEnabled = en;
  if (saveNvs) saveSystemSettings();
  updateStatusLed();
  webSocket.broadcastTXT(rgbLedEnabled ? "RGB_LED:ON" : "RGB_LED:OFF");
  syncTelemetryToCloud();
}

float irEmaFast = 0.0f;
float centerBaseline = 0.0f;
float irSmoothStep = 1.0f;
float irBaselineNoise = 2.2f;
float irMinThreshold = 34.0f;
float livePeakEnv = 48.0f;
uint8_t irGazeDirMode = 1;
bool irInitDone = false;
unsigned long irWarmupUntilMs = 0;

float irMedBuf[3] = {0.0f, 0.0f, 0.0f};
uint8_t irMedIdx = 0;
float irDeltaHist[3] = {0.0f, 0.0f, 0.0f};

bool irUpGazeActive = false;
unsigned long irUpGazeStartMs = 0;
uint16_t irUpGazeSamples = 0;
float irUpValleyDepthPeak = 0.0f;
float irUpMaxFallSlope = 0.0f;
float irUpMaxPullBackSlope = 0.0f;
float irFrozenBaseAtUpOnset = 0.0f;

float irRecentValley = 0.0f;
unsigned long irRecentValleyMs = 0;

uint16_t irOffsetPersistSamples = 0;
float irAmbSlowA = 0.0f;
unsigned long irImuVetoUntilMs = 0, irAmbVetoUntilMs = 0, lastSunSatLogMs = 0;
unsigned long irPostBlinkSettleUntilMs = 0;

bool irBlinkActive = false, irClickCommitted = false;
uint16_t irConsecutiveAbove = 0;
uint16_t irMesaSamples = 0;
float irPulseEnergy = 0.0f;
float irMaxRiseSlope = 0.0f;
float irMaxFallSlope = 0.0f;
float irFrozenBaseAtOnset = 0.0f;
unsigned long irBlinkStartMs = 0;
float irPeakDelta = 0.0f;
bool irHoldLockTriggered = false;
unsigned long irLastBlinkEndMs = 0, irLastHoldLockMs = 0, irLastAboveThreshMs = 0;

bool irMonActive = false, irMonClaimed = false;
unsigned long irMonStartMs = 0;
float irMonPeak = 0.0f;

float lastStrongBlinkPeak = 0.0f;
float irPeakBuckets[10] = {0};
uint8_t irPeakBucketIdx = 0;
unsigned long irPeakBucketStartMs = 0;

static float irMedian3(float a, float b, float c) {
  if (a > b) { float t = a; a = b; b = t; }
  if (b > c) { float t = b; b = c; c = t; }
  if (a > b) { float t = a; a = b; b = t; }
  return b;
}

void sendIrEvent(const char* status, float peak, float thresh, unsigned long durMs, bool veto) {
  if (enableDevSerial) {
    Serial.printf("[IR V22] %-11s | Peak=%5.1f | Thresh=%5.1f | Dur=%4lums | Base=%.1f\n",
                  status, peak, thresh, durMs, centerBaseline);
  }
  bool isEnvAlert = veto || (strcmp(status, "LIGHT_CHG") == 0) || (strcmp(status, "SUN_SAT") == 0) || (strcmp(status, "IMU_VETO") == 0);
  if ((enableIrDebug || enableDevSerial || isEnvAlert) && webSocket.connectedClients() > 0) {
    char evBuf[96];
    snprintf(evBuf, sizeof(evBuf), "IR_EVENT:%s,%.1f,%.1f,%lu,%d",
             status, peak, thresh, durMs, veto ? 1 : 0);
    webSocket.broadcastTXT(evBuf);
  }
} 

static void broadcastIrConfig() {
  char cfgBuf[56];
  snprintf(cfgBuf, sizeof(cfgBuf), "IR_CFG:%.1f,%d,%d,%u",
           irMinThreshold, enableIrDebug ? 1 : 0, enableAutoLock ? 1 : 0, (unsigned)irGazeDirMode);
  webSocket.broadcastTXT(cfgBuf);
}

void loadIrSettings() {
  if (irPrefs.begin("ir_cfg", true)) {
    irMinThreshold = constrain(irPrefs.getFloat("minTh24", 24.0f), 14.0f, 110.0f);
    enableAutoLock = false;
    irPrefs.end();
  }
  irGazeDirMode = 1;
  if (!enableAutoLock) { isControlLocked = false; isFatigueLocked = false; }
}

void saveIrMinThreshold(float val) {
  irMinThreshold = constrain(val, 14.0f, 110.0f);
  if (irPrefs.begin("ir_cfg", false)) { irPrefs.putFloat("minTh24", irMinThreshold); irPrefs.end(); }
  broadcastIrConfig();
  syncTelemetryToCloud();
}

void saveAutoLockSetting(bool en) {
  enableAutoLock = en;
  if (irPrefs.begin("ir_cfg", false)) { irPrefs.putBool("autoLck21", enableAutoLock); irPrefs.end(); }
  if (!enableAutoLock) {
    if (isControlLocked) setControlLock(false);
    if (isFatigueLocked) releaseLocalFatigueLock();
  }
  broadcastIrConfig();
  syncTelemetryToCloud();
}

void saveIrGazeDirMode(uint8_t mode) {
  (void)mode;
  irGazeDirMode = 1;
  recalibrateIrBaseline();
  broadcastIrConfig();
  syncTelemetryToCloud();
}

void recalibrateIrBaseline() {
  irInitDone = false;
  irBlinkActive = false; irClickCommitted = false;
  irUpGazeActive = false; irUpGazeSamples = 0;
  irConsecutiveAbove = 0; irMesaSamples = 0; irOffsetPersistSamples = 0;
  irPulseEnergy = 0.0f; irMaxRiseSlope = 0.0f; irMaxFallSlope = 0.0f;
  irMonActive = false;
  irRecentValley = 0.0f; irRecentValleyMs = 0;
  irBaselineNoise = 2.2f;
  for (uint8_t i = 0; i < 10; i++) irPeakBuckets[i] = 0.0f;
  sendIrEvent("RECAL", 0.0f, irMinThreshold, 0, false);
}

void autoTuneIrThreshold() {
  if (lastStrongBlinkPeak >= 24.0f) {
    float optimal = constrain(lastStrongBlinkPeak * 0.45f, 18.0f, 36.0f);
    livePeakEnv = lastStrongBlinkPeak;
    saveIrMinThreshold(roundf(optimal * 2.0f) / 2.0f);
    sendIrEvent("AUTO_TUNE", lastStrongBlinkPeak, irMinThreshold, 0, false);
  } else {
    saveIrMinThreshold(24.0f);
    sendIrEvent("AUTO_TUNE", 0.0f, irMinThreshold, 0, false);
  }
}

volatile float lastTinyMlConfidence = 96.5f;
volatile uint32_t lastTinyMlLatencyUs = 32;

float tinyML_InferGestureConfidence(float peakRatio, float riseSlopeRatio, float fillFactor, float pullBackRatio, float motionRatio) {
  uint32_t t0 = micros();
  float x[5] = {
    constrain(peakRatio,      0.0f, 2.5f),
    constrain(riseSlopeRatio, 0.0f, 2.5f),
    constrain(fillFactor,     0.0f, 1.0f),
    constrain(pullBackRatio,  0.0f, 2.5f),
    constrain(motionRatio,    0.0f, 2.0f)
  };

  static const float W1[6][5] = {
    {  1.35f,  1.10f,  0.75f,  1.45f, -1.60f },
    {  1.05f,  0.95f,  0.65f,  1.60f, -1.40f },
    {  1.25f,  0.55f,  1.65f,  0.90f, -1.30f },
    { -0.80f, -0.70f, -0.60f, -1.50f,  1.75f },
    { -0.95f, -0.85f, -0.75f, -0.50f,  1.90f },
    {  0.90f,  0.80f,  0.95f,  1.10f, -1.10f }
  };
  static const float B1[6] = { -1.35f, -1.25f, -1.20f, -0.25f, -0.30f, -1.05f };
  static const float W2[6] = {  1.40f,  1.30f,  1.35f, -1.80f, -2.10f,  1.05f };
  static const float B2    = -1.55f;

  float zOut = B2;
  for (uint8_t i = 0; i < 6; i++) {
    float h = B1[i];
    for (uint8_t j = 0; j < 5; j++) h += W1[i][j] * x[j];
    float reluH = (h > 0.0f) ? h : 0.0f;
    zOut += W2[i] * reluH;
  }

  float prob = 100.0f / (1.0f + expf(-zOut));
  lastTinyMlLatencyUs = micros() - t0;
  lastTinyMlConfidence = prob;
  return prob;
}

void processTCRT5000() {
  static unsigned long lastIrMicros = 0;
  unsigned long nowMicros = micros();
  unsigned long irIntervalUs = isSleeping ? 25000UL : 5000UL;
  if (nowMicros - lastIrMicros < irIntervalUs) return;
  lastIrMicros = nowMicros;

  digitalWrite(IR_LED_PULSE_PIN, HIGH);
  int raw_amb_sample = (analogRead(IR_SENSOR_ADC_PIN) + analogRead(IR_SENSOR_ADC_PIN) +
                        analogRead(IR_SENSOR_ADC_PIN) + analogRead(IR_SENSOR_ADC_PIN)) >> 2;
  static int ambNotchBuf[4] = {0, 0, 0, 0};
  static uint8_t ambNotchIdx = 0;
  if (!irInitDone) {
    ambNotchBuf[0] = ambNotchBuf[1] = ambNotchBuf[2] = ambNotchBuf[3] = raw_amb_sample;
  }
  ambNotchBuf[ambNotchIdx] = raw_amb_sample;
  ambNotchIdx = (ambNotchIdx + 1) & 0x03;
  int adc_ambient = (ambNotchBuf[0] + ambNotchBuf[1] + ambNotchBuf[2] + ambNotchBuf[3]) >> 2;

  digitalWrite(IR_LED_PULSE_PIN, LOW);
  delayMicroseconds(165);
  int adc_on = (analogRead(IR_SENSOR_ADC_PIN) + analogRead(IR_SENSOR_ADC_PIN) +
                analogRead(IR_SENSOR_ADC_PIN) + analogRead(IR_SENSOR_ADC_PIN)) >> 2;
  digitalWrite(IR_LED_PULSE_PIN, HIGH);

  float raw_diff = (float)abs(adc_on - adc_ambient);
  unsigned long nowMs = millis();

  if (!irInitDone) {
    irMedBuf[0] = irMedBuf[1] = irMedBuf[2] = raw_diff;
    irEmaFast = raw_diff;
    centerBaseline = raw_diff;
    irFrozenBaseAtOnset = raw_diff;
    irFrozenBaseAtUpOnset = raw_diff;
    irRecentValley = raw_diff;
    irSmoothStep = 1.0f;
    irDeltaHist[0] = irDeltaHist[1] = irDeltaHist[2] = 0.0f;
    irOffsetPersistSamples = 0;
    irAmbSlowA = (float)adc_ambient; irBaselineNoise = 2.2f;
    irPeakBucketStartMs = nowMs; irWarmupUntilMs = nowMs + 700UL;
    irInitDone = true;
    return;
  }

  irMedBuf[irMedIdx] = raw_diff;
  irMedIdx = (irMedIdx + 1) % 3;
  float ir_diff = irMedian3(irMedBuf[0], irMedBuf[1], irMedBuf[2]);

  if (nowMs < irWarmupUntilMs) {
    irEmaFast = 0.50f * ir_diff + 0.50f * irEmaFast;
    centerBaseline = 0.16f * ir_diff + 0.84f * centerBaseline;
    irFrozenBaseAtOnset = centerBaseline;
    irFrozenBaseAtUpOnset = centerBaseline;
    irRecentValley = centerBaseline;
    irAmbSlowA = 0.10f * (float)adc_ambient + 0.90f * irAmbSlowA;
    lastIrDelta = fabsf(irEmaFast - centerBaseline);
    return;
  }

  bool hardSaturated = (adc_on >= 4040 && adc_ambient >= 3400);
  bool partialClip   = (adc_on >= 3900 || adc_ambient >= 2600);

  float netGX = gyroX - baseGyroX, netGY = gyroY - baseGyroY, netGZ = gyroZ - baseGyroZ;
  float netGyroMag = sqrtf(netGX * netGX + netGY * netGY + netGZ * netGZ);

  bool motionMovingNow = (netGyroMag > 16.5f) || (yawRollNoiseEnv > 11.5f) || (linearShockEnv > 0.20f);
  if (motionMovingNow) irImuVetoUntilMs = nowMs + 220UL;
  bool imuVeto = (nowMs < irImuVetoUntilMs) && !(irBlinkActive && irPeakDelta >= irMinThreshold * 1.8f);

  float dAmb = fabsf((float)adc_ambient - irAmbSlowA);
  bool ambJumpNow = (dAmb > max(150.0f, irAmbSlowA * 0.60f)) && (dAmb > raw_diff * 0.85f);
  if (ambJumpNow) irAmbVetoUntilMs = nowMs + 220UL;
  bool ambVeto = (nowMs < irAmbVetoUntilMs);

  float ambAlpha = (motionMovingNow || ambJumpNow || hardSaturated) ? 0.20f : 0.02f;
  irAmbSlowA = ambAlpha * (float)adc_ambient + (1.0f - ambAlpha) * irAmbSlowA;

  float prevFast = irEmaFast;
  irEmaFast = 0.56f * ir_diff + 0.44f * irEmaFast;
  float signedStep = irEmaFast - prevFast;
  float sampleStep = fabsf(signedStep);
  irSmoothStep = 0.85f * irSmoothStep + 0.15f * sampleStep;

  if (imuVeto || ambVeto || hardSaturated) {
    if ((irBlinkActive && !irClickCommitted) || irUpGazeActive) {
      unsigned long vetoDur = (unsigned long)max(irConsecutiveAbove, irUpGazeSamples) * 5UL;
      if (vetoDur >= 40) sendIrEvent(imuVeto ? "IMU_VETO" : "LIGHT_CHG", max(irPeakDelta, irUpValleyDepthPeak), irMinThreshold, vetoDur, true);
      irBlinkActive = false; irConsecutiveAbove = 0;
      irUpGazeActive = false; irUpGazeSamples = 0;
    }
    centerBaseline = 0.25f * irEmaFast + 0.75f * centerBaseline;
    irFrozenBaseAtOnset = centerBaseline;
    irFrozenBaseAtUpOnset = centerBaseline;
    irRecentValley = centerBaseline;
    irOffsetPersistSamples = 0;
  }

  float agcScale = 1.0f;
  if (centerBaseline < 600.0f) {
    agcScale = constrain(0.68f + 0.32f * ((centerBaseline - 110.0f) / 490.0f), 0.68f, 1.00f);
  }
  float agcThresh = irMinThreshold * agcScale;
  float envGuidedThresh = constrain(livePeakEnv * 0.50f, 22.0f, agcThresh);
  float effectiveMinThresh = max(min(irMinThreshold, 22.0f), 0.65f * agcThresh + 0.35f * envGuidedThresh);

  float snrMult = partialClip ? 2.8f : 2.3f;
  float irThresholdOn  = max(effectiveMinThresh, min(effectiveMinThresh + 4.0f, irBaselineNoise * snrMult));
  float irThresholdOff = irThresholdOn * 0.42f;

  float diffFromCenter = irEmaFast - centerBaseline;
  if (!irBlinkActive && !irUpGazeActive && !imuVeto && !ambVeto && !hardSaturated) {
    bool isRisingOnset  = (signedStep >= 1.6f && diffFromCenter > 4.0f);
    bool isFallingOnset = (signedStep <= -1.6f && diffFromCenter < -4.0f);

    if (!isRisingOnset && !isFallingOnset) {
      if (fabsf(diffFromCenter) < (irThresholdOn * 0.50f)) {
        float trackAlpha = (irSmoothStep < 3.0f) ? 0.032f : 0.010f;
        centerBaseline = trackAlpha * irEmaFast + (1.0f - trackAlpha) * centerBaseline;
        irOffsetPersistSamples = 0;
      } else {
        irOffsetPersistSamples++;
        if (irOffsetPersistSamples > 140) {
          centerBaseline = irEmaFast;
          irOffsetPersistSamples = 0;
        } else if (irOffsetPersistSamples > 45 && irSmoothStep < 2.4f) {
          centerBaseline = 0.08f * irEmaFast + 0.92f * centerBaseline;
        }
      }
    }
    irFrozenBaseAtOnset = centerBaseline;
    irFrozenBaseAtUpOnset = centerBaseline;
  }

  float activeBase = irBlinkActive ? irFrozenBaseAtOnset : (irUpGazeActive ? irFrozenBaseAtUpOnset : centerBaseline);
  float rawDelta   = irEmaFast - activeBase;
  float dirDelta   = (rawDelta > 0.0f) ? rawDelta : 0.0f;
  float upDepth    = (rawDelta < 0.0f) ? (-rawDelta) : 0.0f;

  if (!irUpGazeActive && (nowMs - irRecentValleyMs <= 220UL) && irRecentValley >= (irThresholdOn * 0.65f)) {
    if (rawDelta > 4.0f && signedStep >= 2.2f) {
      dirDelta = max(dirDelta, rawDelta + irRecentValley * 0.45f);
    }
  }

  float currentRiseSlope = dirDelta - irDeltaHist[0];
  irDeltaHist[0] = irDeltaHist[1];
  irDeltaHist[1] = irDeltaHist[2];
  irDeltaHist[2] = dirDelta;

  float displayDelta = max(dirDelta, upDepth);
  lastIrDelta = displayDelta;

  if (nowMs - irPeakBucketStartMs >= 500) {
    irPeakBucketStartMs = nowMs;
    irPeakBucketIdx = (irPeakBucketIdx + 1) % 10;
    irPeakBuckets[irPeakBucketIdx] = displayDelta;
  } else if (displayDelta > irPeakBuckets[irPeakBucketIdx]) {
    irPeakBuckets[irPeakBucketIdx] = displayDelta;
  }

  if (hardSaturated) {
    irBlinkActive = false; irClickCommitted = false; irConsecutiveAbove = 0;
    irUpGazeActive = false; irUpGazeSamples = 0; irMonActive = false;
    if (nowMs - lastSunSatLogMs >= 2500UL) {
      lastSunSatLogMs = nowMs;
      sendIrEvent("SUN_SAT", (float)adc_ambient, 3400.0f, 0, true);
    }
  } else {
    if (!irBlinkActive && !irUpGazeActive && !imuVeto && !ambVeto &&
        (nowMs > irPostBlinkSettleUntilMs) && displayDelta < (irThresholdOn * 0.32f)) {
      irBaselineNoise = constrain(0.990f * irBaselineNoise + 0.010f * displayDelta, 1.4f, 6.8f);
    }

    float upThreshOn  = irThresholdOn * 0.76f;
    float upThreshOff = upThreshOn * 0.38f;
    float minUpFallSlope = max(1.8f, upThreshOn * 0.10f);

    if (!irBlinkActive) {
      if (!irUpGazeActive) {
        if (upDepth >= upThreshOn && (-signedStep) >= minUpFallSlope &&
            !imuVeto && !ambVeto && (nowMs > irPostBlinkSettleUntilMs) && (nowMs - irLastBlinkEndMs >= 220UL)) {
          irUpGazeActive = true;
          irUpGazeStartMs = nowMs;
          irUpGazeSamples = 1;
          irUpValleyDepthPeak = upDepth;
          irUpMaxFallSlope = -signedStep;
          irUpMaxPullBackSlope = 0.0f;
          irRecentValley = upDepth;
          irRecentValleyMs = nowMs;
        }
      } else {
        unsigned long upDurMs = nowMs - irUpGazeStartMs;
        if (upDepth > irUpValleyDepthPeak) {
          irUpValleyDepthPeak = upDepth;
          irRecentValley = upDepth;
          irRecentValleyMs = nowMs;
        }
        if ((-signedStep) > irUpMaxFallSlope) irUpMaxFallSlope = -signedStep;
        if (signedStep > irUpMaxPullBackSlope) irUpMaxPullBackSlope = signedStep;

        if (upDepth >= upThreshOff && !imuVeto && !ambVeto) {
          irUpGazeSamples++;
          if (upDurMs > 290UL) {
            centerBaseline = irEmaFast;
            irFrozenBaseAtUpOnset = centerBaseline;
            irUpGazeActive = false;
            irUpGazeSamples = 0;
            sendIrEvent("GLANCE_HOLD", irUpValleyDepthPeak, upThreshOn, upDurMs, false);
          }
        } else {
          unsigned long actualUpMs = (unsigned long)irUpGazeSamples * 5UL;
          float reqPullBackSlope = max(2.2f, upThreshOn * 0.12f);

          bool validUpPullBack = !isSleeping &&
                                 (actualUpMs >= 40UL && actualUpMs <= 270UL) &&
                                 (irUpValleyDepthPeak >= upThreshOn) &&
                                 (irUpMaxPullBackSlope >= reqPullBackSlope);

          if (validUpPullBack) {
            float aiConf = tinyML_InferGestureConfidence(
              irUpValleyDepthPeak / max(10.0f, upThreshOn),
              irUpMaxFallSlope / max(1.2f, minUpFallSlope),
              0.68f,
              irUpMaxPullBackSlope / reqPullBackSlope,
              (netGyroMag / 16.5f)
            );
            lastStrongBlinkPeak = irUpValleyDepthPeak * 1.25f;
            livePeakEnv = 0.80f * livePeakEnv + 0.20f * constrain(lastStrongBlinkPeak, 24.0f, 110.0f);

            if (webSocket.connectedClients() > 0) {
              char mlBuf[64];
              snprintf(mlBuf, sizeof(mlBuf), "TINYML:%.1f,%lu,%.2f,%.2f,0.68",
                       aiConf, (unsigned long)lastTinyMlLatencyUs,
                       irUpValleyDepthPeak / max(10.0f, upThreshOn),
                       irUpMaxPullBackSlope / reqPullBackSlope);
              webSocket.broadcastTXT(mlBuf);
            }

            if (currentInputMode == INPUT_NOD_ONLY) {
              sendIrEvent("NOD_ONLY", irUpValleyDepthPeak, upThreshOn, actualUpMs, false);
            } else {
              sendIrEvent("GAZE_UP", irUpValleyDepthPeak, upThreshOn, actualUpMs, false);
              fireInstantNodEvent(false, 2.4f, 26.0f, irUpValleyDepthPeak, actualUpMs);
            }
            centerBaseline = 0.30f * irEmaFast + 0.70f * irFrozenBaseAtUpOnset;
            irFrozenBaseAtOnset = centerBaseline;
            irPostBlinkSettleUntilMs = nowMs + 280UL;
            irLastBlinkEndMs = nowMs;
          } else if (actualUpMs >= 25UL) {
            sendIrEvent((actualUpMs < 40UL) ? "TOO_SHORT" : "NO_PULLBACK", irUpValleyDepthPeak, upThreshOn, actualUpMs, false);
          }

          irUpGazeActive = false;
          irUpGazeSamples = 0;
        }
      }
    }

    float minOnsetSlope = max(2.0f, irThresholdOn * 0.10f);

    if (!irUpGazeActive) {
      if (!irBlinkActive) {
        if (dirDelta >= irThresholdOn && currentRiseSlope >= minOnsetSlope &&
            !imuVeto && !ambVeto && (nowMs > irPostBlinkSettleUntilMs) && (nowMs - irLastBlinkEndMs >= 320UL)) {
          irBlinkActive = true;
          irClickCommitted = false;
          irConsecutiveAbove = 1;
          irMesaSamples = (dirDelta >= irThresholdOn * 0.85f) ? 1 : 0;
          irPulseEnergy = dirDelta;
          irMaxRiseSlope = max(currentRiseSlope, dirDelta - irThresholdOff);
          irMaxFallSlope = 0.0f;
          irBlinkStartMs = nowMs;
          irLastAboveThreshMs = nowMs;
          irPeakDelta = dirDelta;
          irHoldLockTriggered = false;
        }
      } else {
        unsigned long pulseDurationMs = nowMs - irBlinkStartMs;

        if (dirDelta > irPeakDelta) irPeakDelta = dirDelta;
        if (currentRiseSlope > irMaxRiseSlope) irMaxRiseSlope = currentRiseSlope;
        if ((-signedStep) > irMaxFallSlope) irMaxFallSlope = -signedStep;

        if (!irClickCommitted) {
          if (dirDelta >= irThresholdOff && !imuVeto && !ambVeto) {
            irConsecutiveAbove++;
            irPulseEnergy += dirDelta;
            if (dirDelta >= max(irThresholdOn * 0.80f, irPeakDelta * 0.52f)) {
              irMesaSamples++;
            }
            irLastAboveThreshMs = nowMs;

            if (isSleeping && irConsecutiveAbove >= 42 && (irPeakDelta >= irThresholdOn)) {
              if (currentInputMode != INPUT_NOD_ONLY) {
                irClickCommitted = true;
                lastStrongBlinkPeak = irPeakDelta;
                sendIrEvent("WAKE_BLINK", irPeakDelta, irThresholdOn, pulseDurationMs, false);
                fireInstantNodEvent(true, 4.8f, 45.0f, irPeakDelta, pulseDurationMs);
              }
            }
            else if (!isSleeping && !enableAutoLock && !isControlLocked && pulseDurationMs > 680UL) {
              centerBaseline = irEmaFast;
              irFrozenBaseAtOnset = centerBaseline;
              irBlinkActive = false;
              irConsecutiveAbove = 0;
              irMesaSamples = 0;
              irPulseEnergy = 0.0f;
              sendIrEvent("GLANCE_HOLD", irPeakDelta, irThresholdOn, pulseDurationMs, false);
              return;
            }
            else if ((enableAutoLock || isControlLocked || isSleeping) && pulseDurationMs >= 2200UL && !irHoldLockTriggered) {
              if (currentInputMode != INPUT_NOD_ONLY &&
                  irPeakDelta >= max(46.0f, irThresholdOn * 1.45f) &&
                  dirDelta >= (irThresholdOn * 0.65f) && (nowMs - irLastHoldLockMs >= 4000UL)) {
                irHoldLockTriggered = true;
                irClickCommitted = true;
                irLastHoldLockMs = nowMs;
                irLastBlinkEndMs = nowMs;
                if (isSleeping) { applyPowerStage(PWR_STAGE_ACTIVE); if (isControlLocked) setControlLock(false); return; }
                sendIrEvent("HOLD_LOCK", irPeakDelta, irThresholdOn, pulseDurationMs, false);
                setControlLock(!isControlLocked);
              }
            }
          } else {
            unsigned long actualMs = (unsigned long)irConsecutiveAbove * 5UL;
            float meanDelta  = (irConsecutiveAbove > 0) ? (irPulseEnergy / (float)irConsecutiveAbove) : 0.0f;
            float fillFactor = meanDelta / max(1.0f, irPeakDelta);

            float reqWhipRise = max(2.0f, irThresholdOn * 0.08f);
            float reqWhipFall = max(1.8f, irThresholdOn * 0.07f);
            bool isFastLeftPullBack = !isSleeping &&
                                      (actualMs >= 40UL && actualMs < 185UL) &&
                                      (irPeakDelta >= irThresholdOn) &&
                                      (irMaxRiseSlope >= reqWhipRise) &&
                                      (irMaxFallSlope >= reqWhipFall) &&
                                      (fillFactor >= 0.32f);

            float reqBlinkOpenSlope = max(1.5f, irThresholdOn * 0.06f);
            bool isStrongPeak = (irPeakDelta >= irThresholdOn * 1.50f);
            bool isIntentionalSlowBlink = !isSleeping &&
                                          (actualMs >= 185UL && actualMs <= 720UL) &&
                                          (irPeakDelta >= irThresholdOn) &&
                                          (irMesaSamples >= (isStrongPeak ? 8 : 12)) &&
                                          (fillFactor >= (isStrongPeak ? 0.25f : 0.35f)) &&
                                          (irMaxFallSlope >= reqBlinkOpenSlope);

            float aiConfidence = tinyML_InferGestureConfidence(
              irPeakDelta / max(10.0f, irThresholdOn),
              irMaxRiseSlope / max(1.2f, reqWhipRise),
              fillFactor,
              irMaxFallSlope / max(1.2f, reqWhipFall),
              (netGyroMag / 16.5f) + (linearShockEnv / 0.20f)
            );

            if (isFastLeftPullBack || isIntentionalSlowBlink) {
              irClickCommitted = true;
              lastStrongBlinkPeak = irPeakDelta;
              livePeakEnv = 0.78f * livePeakEnv + 0.22f * constrain(irPeakDelta, 24.0f, 110.0f);

              if (webSocket.connectedClients() > 0) {
                char mlBuf[64];
                snprintf(mlBuf, sizeof(mlBuf), "TINYML:%.1f,%lu,%.2f,%.2f,%.2f",
                         aiConfidence, (unsigned long)lastTinyMlLatencyUs,
                         irPeakDelta / max(10.0f, irThresholdOn),
                         irMaxFallSlope / max(1.2f, reqWhipFall),
                         fillFactor);
                webSocket.broadcastTXT(mlBuf);
              }

              if (currentInputMode == INPUT_NOD_ONLY) {
                sendIrEvent("NOD_ONLY", irPeakDelta, irThresholdOn, actualMs, false);
              } else {
                const char* evName = isFastLeftPullBack ? "GAZE_LEFT" : "SLOW_BLINK";
                sendIrEvent(evName, irPeakDelta, irThresholdOn, actualMs, false);
                fireInstantNodEvent(false, isFastLeftPullBack ? 2.2f : 3.2f, 26.0f, irPeakDelta, actualMs);
              }

              centerBaseline = 0.25f * irEmaFast + 0.75f * irFrozenBaseAtOnset;
              irFrozenBaseAtOnset = centerBaseline;
              irPostBlinkSettleUntilMs = nowMs + 280UL;
              irLastBlinkEndMs = nowMs;
            } else if (actualMs >= 20UL) {
              const char* rejReason = (actualMs < 40UL) ? "TOO_SHORT" :
                                      (irMaxFallSlope < reqWhipFall) ? "NO_PULLBACK" : "TOO_LOW";
              sendIrEvent(rejReason, irPeakDelta, irThresholdOn, actualMs, false);
            }

            irBlinkActive = false;
            irClickCommitted = false;
            irConsecutiveAbove = 0;
            irMesaSamples = 0;
            irPulseEnergy = 0.0f;
            irHoldLockTriggered = false;
            return;
          }
        } else {
          if (dirDelta >= irThresholdOff) {
            irLastAboveThreshMs = nowMs;
          }
          bool returnedToCenter = (dirDelta <= irThresholdOff) && ((nowMs - irLastAboveThreshMs) >= 35UL);
          if (returnedToCenter || pulseDurationMs > 2600UL) {
            centerBaseline = (pulseDurationMs > 1500UL) ? irEmaFast : (0.25f * irEmaFast + 0.75f * irFrozenBaseAtOnset);
            irFrozenBaseAtOnset = centerBaseline;
            irBlinkActive = false;
            irClickCommitted = false;
            irConsecutiveAbove = 0;
            irMesaSamples = 0;
            irOffsetPersistSamples = 0;
            irPulseEnergy = 0.0f;
            irHoldLockTriggered = false;
            irPostBlinkSettleUntilMs = nowMs + 240UL;
            irLastBlinkEndMs = nowMs;
          }
        }
      }
    }
  }

  if (enableIrDebug && webSocket.connectedClients() > 0) {
    static unsigned long lastIrWebDebugMs = 0;
    if (nowMs - lastIrWebDebugMs >= 75) {
      lastIrWebDebugMs = nowMs;
      float peak5s = 0.0f;
      for (uint8_t i = 0; i < 10; i++) { if (irPeakBuckets[i] > peak5s) peak5s = irPeakBuckets[i]; }
      char irMsg[96];
      snprintf(irMsg, sizeof(irMsg), "IR_DEBUG:%d,%d,%.1f,%.1f,%.1f,%.1f,%.1f",
               adc_ambient, adc_on, displayDelta, irThresholdOn, irBaselineNoise, peak5s, irMinThreshold);
      webSocket.broadcastTXT(irMsg);
    }
  }
}

#define CORE_TEMP_RF_OFFSET_C 14.0f

float espCoreTempC = 48.5f;
bool isThermalThrottled = false;
bool isSimulatedOverheat = false;
unsigned long simulatedOverheatEndMs = 0;
unsigned long lastOverheatAlertMs = 0;

void initPowerMonitor() {
  hasINA226 = false;
  float initT = temperatureRead() - CORE_TEMP_RF_OFFSET_C;
  if (initT > 15.0f && initT < 110.0f) espCoreTempC = initT;
}

static int lipoVoltageToPercent(float v) {
  if (v >= 4.12f) return 100;
  if (v <= 3.38f) return 0;
  // Bảng xả Li-Po 3.7V thực tế dưới tải ESP32-S3 + Wi-Fi (bù sụt áp nội trở)
  static const float vPts[] = { 3.38f, 3.50f, 3.60f, 3.68f, 3.74f, 3.80f, 3.87f, 3.95f, 4.04f, 4.12f };
  static const int   pPts[] = {     0,     5,    12,    22,    34,    48,    64,    78,    91,   100 };
  for (uint8_t i = 0; i < 9; i++) {
    if (v <= vPts[i + 1]) {
      float ratio = (v - vPts[i]) / (vPts[i + 1] - vPts[i]);
      return pPts[i] + (int)roundf(ratio * (pPts[i + 1] - pPts[i]));
    }
  }
  return 100;
}

void flashStatusLedOnce(uint8_t r, uint8_t g, uint8_t b, unsigned long durationMs) {
  if (currentPwrStage == PWR_STAGE_SLEEP) return;
  rgbFlashR = r; rgbFlashG = g; rgbFlashB = b;
  rgbFlashUntilMs = millis() + durationMs;
  rgbLedWrite(RGB_LED_PIN, r, g, b);
}

void updateStatusLed() {
  unsigned long now = millis();
  if (!rgbLedEnabled) {
    rgbFlashUntilMs = 0;
    rgbLedWrite(RGB_LED_PIN, 0, 0, 0);
    return;
  }
  if (currentPwrStage == PWR_STAGE_SLEEP) {
    rgbFlashUntilMs = 0;
    rgbLedWrite(RGB_LED_PIN, 0, 1, 0);
    return;
  }
  if (rgbFlashUntilMs > 0 && now < rgbFlashUntilMs) {
    rgbLedWrite(RGB_LED_PIN, rgbFlashR, rgbFlashG, rgbFlashB);
    return;
  }
  rgbFlashUntilMs = 0;
  if (currentNetMode == NET_ROUTER)        rgbLedWrite(RGB_LED_PIN, 0, 5, 0);
  else if (currentNetMode == NET_LOCAL_AP) rgbLedWrite(RGB_LED_PIN, 5, 3, 0);
  else                                     rgbLedWrite(RGB_LED_PIN, 0, 2, 6);
}

void readPowerMonitor() {
  unsigned long nowMs = millis();

  if (isSimulatedOverheat && nowMs < simulatedOverheatEndMs) {
    espCoreTempC = 74.2f;
  } else {
    isSimulatedOverheat = false;
    float rawCore = temperatureRead() - CORE_TEMP_RF_OFFSET_C;
    if (rawCore > 15.0f && rawCore < 115.0f) {
      espCoreTempC = 0.80f * espCoreTempC + 0.20f * rawCore;
    }
  }

  if (espCoreTempC >= 70.0f) {
    if (!isThermalThrottled || (nowMs - lastOverheatAlertMs >= 8000UL)) {
      lastOverheatAlertMs = nowMs;
      isThermalThrottled = true;
      setCpuFrequencyMhz(80);
      WiFi.setTxPower(WIFI_POWER_8_5dBm);
      if (relay1State) applyRelayLocalAndGateway(1, false, false);
      if (relay2State) applyRelayLocalAndGateway(2, false, false);
      triggerBuzzer(3);
      webSocket.broadcastTXT("ALERT:OVERHEAT," + String(espCoreTempC, 1));
      enqueueCloudSentence("CẢNH BÁO AN TOÀN: Nhiệt độ lõi ESP32-S3 vượt 70°C (" + String(espCoreTempC, 1) + "°C). Đã hạ xung 80MHz và ngắt Relay!", true);
      syncTelemetryToCloud();
    }
  } else if (espCoreTempC <= 62.0f && isThermalThrottled) {
    isThermalThrottled = false;
    if (!isSleeping) setCpuFrequencyMhz((batPowerMode != 0 || enableIrDebug || enableImuDebug) ? 160 : 80);
    WiFi.setTxPower(WIFI_POWER_13dBm);
  }

#if USE_BATTERY_ADC
  uint32_t mvSum = 0;
  for (uint8_t i = 0; i < 16; i++) mvSum += analogReadMilliVolts(BATTERY_PIN);
  batPinMv = mvSum / 16.0f;
  float measuredVolt = (batPinMv * 2.0f * BAT_CALIB_FACTOR) / 1000.0f;
  rawMeasuredBatVolt = measuredVolt;

  float estCur = (currentPwrStage == PWR_STAGE_SLEEP) ? 18.0f : (currentPwrStage == PWR_STAGE_DOZE) ? 38.0f : 52.0f;
  if (currentNetMode == NET_LOCAL_AP) estCur += (currentPwrStage == PWR_STAGE_SLEEP) ? 10.0f : 18.0f;
  if (relay1State) estCur += 10.0f;
  if (relay2State) estCur += 10.0f;
  inaCurrent_mA = estCur;

  static bool batInitDone = false;
  static float filteredVolt = 4.00f;
  static int latchedBatPercent = 100;

  if (measuredVolt >= 2.50f && measuredVolt <= 4.30f) {
    batAdcFallback = false;
    batPowerMode = 0;

    if (!batInitDone) {
      filteredVolt = measuredVolt;
      batInitDone = true;
      latchedBatPercent = lipoVoltageToPercent(filteredVolt);
    } else {
      // Lọc đối xứng chậm để gai dòng Wi-Fi 1-2 giây không kéo tụt % pin
      float alpha = (millis() < 15000UL) ? 0.15f : 0.05f;
      filteredVolt = (1.0f - alpha) * filteredVolt + alpha * measuredVolt;
    }

    int currentCalcPct = lipoVoltageToPercent(filteredVolt);
    // Trong 20 giây đầu khởi động Wi-Fi cho phép cập nhật 2 chiều; sau đó chỉ giảm nhẹ hoặc tăng khi hồi áp rõ (>= 4%)
    if (millis() < 20000UL) {
      latchedBatPercent = currentCalcPct;
    } else if (currentCalcPct < latchedBatPercent) {
      latchedBatPercent = currentCalcPct;
    } else if (currentCalcPct - latchedBatPercent >= 4) {
      latchedBatPercent = currentCalcPct;
    }

    batteryPercent = constrain(latchedBatPercent, 0, 100);
    inaBusVoltage = filteredVolt;

  } else if (measuredVolt > 4.30f && measuredVolt <= 5.50f) {
    batAdcFallback = false;
    batPowerMode = 1;
    inaBusVoltage = measuredVolt;
    batteryPercent = 100;
    latchedBatPercent = 100;
  } else {
    batAdcFallback = true;
    batPowerMode = 0;
    batteryPercent = 50;
    inaBusVoltage = 3.70f;
  }

  inaPower_mW = inaBusVoltage * inaCurrent_mA;
  inaShunt_mV = 0.0f;
#endif
}

void applyPowerStage(PowerSaveStage newStage) {
  if (currentPwrStage == newStage && ((newStage == PWR_STAGE_SLEEP) == isSleeping)) return;
  currentPwrStage = newStage;
  updateStatusLed();

  if (newStage == PWR_STAGE_SLEEP) {
    isSleeping = true;
    if (hasLSM6DS3) {
      writeI2CRegister(LSM6DS3_ADDR, LSM6DS3_CTRL1_XL, 0x3B);
      writeI2CRegister(LSM6DS3_ADDR, LSM6DS3_CTRL2_G,  0x34);
    }
    setCpuFrequencyMhz(80);
    WiFi.setSleep(true);
    esp_wifi_set_ps(WIFI_PS_MIN_MODEM);
    readPowerMonitor();
    webSocket.broadcastTXT("SLEEPING");
    webSocket.broadcastTXT("PWR_STAGE:SLEEP");
    syncTelemetryToCloud();
  } else {
    bool wasSleeping = isSleeping;
    isSleeping = false;
    // Khi chạy pin mà không bật Sóng Debug thì chạy 80MHz tiết kiệm ~20mA, khi cắm USB hoặc bật Debug thì chạy 160MHz
    bool need160Mhz = (batPowerMode != 0) || enableIrDebug || enableImuDebug || isOtaUpdating;
    if (newStage == PWR_STAGE_DOZE || isControlLocked || isThermalThrottled) need160Mhz = false;
    setCpuFrequencyMhz(need160Mhz ? 160 : 80);

    if (hasLSM6DS3) {
      writeI2CRegister(LSM6DS3_ADDR, LSM6DS3_CTRL1_XL, 0x5B);
      writeI2CRegister(LSM6DS3_ADDR, LSM6DS3_CTRL2_G,  0x54);
    }
    bool needFullWifi = !isSleeping || (batPowerMode != 0) || enableIrDebug || enableImuDebug || isOtaUpdating;
    WiFi.setSleep(!needFullWifi);
    esp_wifi_set_ps(needFullWifi ? WIFI_PS_NONE : WIFI_PS_MIN_MODEM);
    readPowerMonitor();
    if (wasSleeping) { webSocket.broadcastTXT("WAKEUP"); syncTelemetryToCloud(); }
    webSocket.broadcastTXT(newStage == PWR_STAGE_DOZE ? "PWR_STAGE:DOZE" : "PWR_STAGE:ACTIVE");
  }
}

void parseTelemetryResponseForCmd(const String& resp) {
  int keyPos = resp.indexOf("\"cmd\":\"");
  int offset = 7;
  if (keyPos < 0) {
    keyPos = resp.indexOf("\"command\":\"");
    offset = 11;
  }
  if (keyPos < 0) return;
  int start = keyPos + offset;
  int end = resp.indexOf('"', start);
  if (end <= start) return;

  String cmd = resp.substring(start, end);
  cmd.trim();
  if (cmd == "NONE" || cmd == "IDLE" || cmd.length() == 0) return;

  unsigned long dur = 1800;
  int durPos = resp.indexOf("\"duration\":");
  if (durPos >= 0) {
    long parsedDur = resp.substring(durPos + 11).toInt();
    if (parsedDur > 0) dur = (unsigned long)parsedDur;
  }

  if (cmd == "LOCK_REST")          enqueueCloudAction(CLOUD_CMD_LOCK_REST, dur);
  else if (cmd == "UNLOCK_REST")    enqueueCloudAction(CLOUD_CMD_UNLOCK_REST, 0);
  else if (cmd == "LOCK_CONTROL")   enqueueCloudAction(CLOUD_CMD_LOCK_CONTROL, 0);
  else if (cmd == "UNLOCK_CONTROL") enqueueCloudAction(CLOUD_CMD_UNLOCK_CONTROL, 0);
  else if (cmd == "INPUT_HYBRID")   enqueueCloudAction(CLOUD_CMD_INPUT_HYBRID, 0);
  else if (cmd == "INPUT_IR")       enqueueCloudAction(CLOUD_CMD_INPUT_IR, 0);
  else if (cmd == "INPUT_NOD")      enqueueCloudAction(CLOUD_CMD_INPUT_NOD, 0);
  else if (cmd == "R1_ON")          enqueueCloudAction(CLOUD_CMD_R1_ON, 0);
  else if (cmd == "R1_OFF")         enqueueCloudAction(CLOUD_CMD_R1_OFF, 0);
  else if (cmd == "R2_ON")          enqueueCloudAction(CLOUD_CMD_R2_ON, 0);
  else if (cmd == "R2_OFF")         enqueueCloudAction(CLOUD_CMD_R2_OFF, 0);
  else if (cmd == "SENS_LIGHT")     enqueueCloudAction(CLOUD_CMD_SENS_LIGHT, 0);
  else if (cmd == "SENS_HEAVY")     enqueueCloudAction(CLOUD_CMD_SENS_HEAVY, 0);
  else if (cmd == "SENS_DUAL")      enqueueCloudAction(CLOUD_CMD_SENS_DUAL, 0);
  else if (cmd == "SPEED_SLOW")     enqueueCloudAction(CLOUD_CMD_SPEED_SLOW, 0);
  else if (cmd == "SPEED_MEDIUM")   enqueueCloudAction(CLOUD_CMD_SPEED_MEDIUM, 0);
  else if (cmd == "SPEED_FAST")     enqueueCloudAction(CLOUD_CMD_SPEED_FAST, 0);
  else if (cmd == "SPEED_VFAST")    enqueueCloudAction(CLOUD_CMD_SPEED_VFAST, 0);
  else if (cmd == "REMOTE_UNDO")    enqueueCloudAction(CLOUD_CMD_REMOTE_UNDO, 0);
  else if (cmd == "RGB_ON")         enqueueCloudAction(CLOUD_CMD_RGB_ON, 0);
  else if (cmd == "RGB_OFF")        enqueueCloudAction(CLOUD_CMD_RGB_OFF, 0);
  else if (cmd == "RESET_BEDSORE")  enqueueCloudAction(CLOUD_CMD_RESET_BEDSORE, 0);
  else if (cmd == "AUTO_LOCK_ON")   enqueueCloudAction(CLOUD_CMD_AUTO_LOCK_ON, 0);
  else if (cmd == "AUTO_LOCK_OFF")  enqueueCloudAction(CLOUD_CMD_AUTO_LOCK_OFF, 0);
  else if (cmd == "RECONNECT_ROUTER") enqueueCloudAction(CLOUD_CMD_RECONNECT_RTR, 0);
  else if (cmd == "IR_AUTO_TUNE")   enqueueCloudAction(CLOUD_CMD_IR_AUTOTUNE, 0);
  else if (cmd == "IMU_AUTO_TUNE")  enqueueCloudAction(CLOUD_CMD_IMU_AUTOTUNE, 0);
  else if (cmd == "FORCE_LOCAL_AP") enqueueCloudAction(CLOUD_CMD_FORCE_LOCAL_AP, 0);
  else if (cmd.startsWith("GW_PWM:")) {
    String sub = cmd.substring(7);
    int ch = sub.toInt();
    int commaIdx = sub.indexOf(',');
    int pct = (commaIdx > 0) ? sub.substring(commaIdx + 1).toInt() : 100;
    if (ch == 1) enqueueCloudAction(CLOUD_CMD_GW_PWM_L, 0, (uint16_t)constrain(pct, 15, 100));
    else if (ch == 2) enqueueCloudAction(CLOUD_CMD_GW_PWM_F, 0, (uint16_t)constrain(pct, 35, 100));
  }
  else if (cmd.startsWith("GW_TIMER:")) {
    int mins = cmd.substring(9).toInt();
    enqueueCloudAction(CLOUD_CMD_GW_TIMER, 0, (uint16_t)max(0, mins));
  }
}

void startGlassesMdns() {
  MDNS.end();
  NBNS.end();
  dnsServer.stop();
  delay(30);

  WiFi.setSleep(false);
  esp_wifi_set_ps(WIFI_PS_NONE);

  if (MDNS.begin("kinh-ir")) {
    MDNS.setInstanceName("kinh-ir");
    MDNS.enableArduino(3232, false);
    MDNS.addService("http", "tcp", 80);
    MDNS.addService("ws", "tcp", 81);
    char upInit[16];
    snprintf(upInit, sizeof(upInit), "%lu", millis() / 1000UL);
    MDNS.addServiceTxt("http", "tcp", "board", "ESP32S3");
    MDNS.addServiceTxt("http", "tcp", "up", (const char*)upInit);
    mdnsIsRunning = true;
  } else {
    mdnsIsRunning = false;
  }

  NBNS.begin("kinh-ir");

  if (currentNetMode == NET_LOCAL_AP) {
    dnsServer.setErrorReplyCode(DNSReplyCode::NoError);
    dnsServer.start(53, "*", WiFi.softAPIP());
  }

  lastMdnsRefreshMs = millis();
  updateStatusLed();
}

void refreshGlassesMdns() {
  unsigned long now = millis();
  if (now - lastMdnsRefreshMs < 15000UL) return;
  lastMdnsRefreshMs = now;

  if (currentNetMode == NET_ROUTER && WiFi.status() == WL_CONNECTED) {
    // Giữ nguyên chế độ tiết kiệm pin WIFI_PS_MIN_MODEM khi đang Sleep/Doze/Khóa
    bool fullPowerWifi = !isSleeping || (batPowerMode != 0) || enableIrDebug || enableImuDebug || isOtaUpdating;
    WiFi.setSleep(!fullPowerWifi);
    esp_wifi_set_ps(fullPowerWifi ? WIFI_PS_NONE : WIFI_PS_MIN_MODEM);
    if (!mdnsIsRunning) {
      startGlassesMdns();
    } else if (!isSleeping) {
      char upBuf[16];
      snprintf(upBuf, sizeof(upBuf), "%lu", now / 1000UL);
      MDNS.addServiceTxt("http", "tcp", "up", (const char*)upBuf);
    }
  } else if (currentNetMode == NET_LOCAL_AP && !mdnsIsRunning) {
    startGlassesMdns();
  }
}

String urlDecode(const String& in) {
  String out;
  out.reserve(in.length());
  for (size_t i = 0; i < in.length(); i++) {
    char c = in[i];
    if (c == '%' && i + 2 < in.length()) {
      auto hexVal = [](char h) -> int {
        if (h >= '0' && h <= '9') return h - '0';
        if (h >= 'A' && h <= 'F') return h - 'A' + 10;
        if (h >= 'a' && h <= 'f') return h - 'a' + 10;
        return -1;
      };
      int hi = hexVal(in[i + 1]), lo = hexVal(in[i + 2]);
      if (hi >= 0 && lo >= 0) {
        out += (char)((hi << 4) | lo);
        i += 2;
        continue;
      }
    }
    out += c;
  }
  return out;
}

void saveWifiSettingsToNvs() {
  if (wifiPrefs.begin("wifi_cfg", false)) {
    wifiPrefs.putUChar("cnt", savedWifiCount);
    for (uint8_t i = 0; i < MAX_SAVED_WIFIS; i++) {
      char kS[6], kP[6];
      snprintf(kS, sizeof(kS), "s%u", i);
      snprintf(kP, sizeof(kP), "p%u", i);
      if (i < savedWifiCount) {
        wifiPrefs.putString(kS, savedWifis[i].ssid);
        wifiPrefs.putString(kP, savedWifis[i].pass);
      } else {
        wifiPrefs.remove(kS);
        wifiPrefs.remove(kP);
      }
    }
    wifiPrefs.putString("prefS", preferredWifiSsid);
    wifiPrefs.putString("prefP", preferredWifiPass);
    wifiPrefs.putUChar("fgDef", forgetDefaultWifiMask);
    wifiPrefs.end();
  }
}

void loadWifiSettings() {
  memset(savedWifis, 0, sizeof(savedWifis));
  savedWifiCount = 0;
  preferredWifiSsid[0] = '\0';
  preferredWifiPass[0] = '\0';
  forgetDefaultWifiMask = 0;

  if (wifiPrefs.begin("wifi_cfg", true)) {
    savedWifiCount = min((uint8_t)MAX_SAVED_WIFIS, wifiPrefs.getUChar("cnt", 0));
    for (uint8_t i = 0; i < savedWifiCount; i++) {
      char kS[6], kP[6];
      snprintf(kS, sizeof(kS), "s%u", i);
      snprintf(kP, sizeof(kP), "p%u", i);
      String s = wifiPrefs.getString(kS, "");
      String p = wifiPrefs.getString(kP, "");
      strncpy(savedWifis[i].ssid, s.c_str(), sizeof(savedWifis[i].ssid) - 1);
      strncpy(savedWifis[i].pass, p.c_str(), sizeof(savedWifis[i].pass) - 1);
    }
    String prefS = wifiPrefs.getString("prefS", "");
    String prefP = wifiPrefs.getString("prefP", "");
    strncpy(preferredWifiSsid, prefS.c_str(), sizeof(preferredWifiSsid) - 1);
    strncpy(preferredWifiPass, prefP.c_str(), sizeof(preferredWifiPass) - 1);
    forgetDefaultWifiMask = wifiPrefs.getUChar("fgDef", 0);
    wifiPrefs.end();
  }
}

void saveOrUpdateWifiEntry(const char* ssid, const char* pass, bool setAsPreferred) {
  if (!ssid || ssid[0] == '\0') return;
  if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(50)) == pdTRUE) {
    int existingIdx = -1;
    for (uint8_t i = 0; i < savedWifiCount; i++) {
      if (strcmp(savedWifis[i].ssid, ssid) == 0) { existingIdx = i; break; }
    }
    if (existingIdx >= 0) {
      for (int i = existingIdx; i > 0; i--) savedWifis[i] = savedWifis[i - 1];
    } else {
      uint8_t limit = (savedWifiCount < MAX_SAVED_WIFIS) ? savedWifiCount : (MAX_SAVED_WIFIS - 1);
      for (int i = limit; i > 0; i--) savedWifis[i] = savedWifis[i - 1];
      if (savedWifiCount < MAX_SAVED_WIFIS) savedWifiCount++;
    }
    memset(&savedWifis[0], 0, sizeof(SavedWifiEntry));
    strncpy(savedWifis[0].ssid, ssid, sizeof(savedWifis[0].ssid) - 1);
    if (pass) strncpy(savedWifis[0].pass, pass, sizeof(savedWifis[0].pass) - 1);

    if (strcmp(ssid, WIFI_SSID_1) == 0) forgetDefaultWifiMask &= ~0x01;
    if (strcmp(ssid, WIFI_SSID_2) == 0) forgetDefaultWifiMask &= ~0x02;
    if (strcmp(ssid, WIFI_SSID_3) == 0) forgetDefaultWifiMask &= ~0x04;

    if (setAsPreferred) {
      memset(preferredWifiSsid, 0, sizeof(preferredWifiSsid));
      memset(preferredWifiPass, 0, sizeof(preferredWifiPass));
      strncpy(preferredWifiSsid, ssid, sizeof(preferredWifiSsid) - 1);
      if (pass) strncpy(preferredWifiPass, pass, sizeof(preferredWifiPass) - 1);
    }
    saveWifiSettingsToNvs();
    pendingWifiRebuild = true;
    xSemaphoreGive(cloudMutex);
  }
}

void forgetWifiEntry(const char* ssid) {
  if (!ssid || ssid[0] == '\0') return;
  if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(250)) == pdTRUE) {
    for (uint8_t i = 0; i < savedWifiCount; i++) {
      if (strcmp(savedWifis[i].ssid, ssid) == 0) {
        for (uint8_t j = i; j + 1 < savedWifiCount; j++) savedWifis[j] = savedWifis[j + 1];
        savedWifiCount--;
        memset(&savedWifis[savedWifiCount], 0, sizeof(SavedWifiEntry));
        break;
      }
    }
    if (strcmp(ssid, WIFI_SSID_1) == 0) forgetDefaultWifiMask |= 0x01;
    if (strcmp(ssid, WIFI_SSID_2) == 0) forgetDefaultWifiMask |= 0x02;
    if (strcmp(ssid, WIFI_SSID_3) == 0) forgetDefaultWifiMask |= 0x04;
    if (strcmp(preferredWifiSsid, ssid) == 0) {
      preferredWifiSsid[0] = '\0';
      preferredWifiPass[0] = '\0';
    }
    saveWifiSettingsToNvs();
    pendingWifiRebuild = true;
    pendingWifiListBroadcast = true;
    xSemaphoreGive(cloudMutex);
  }
}

bool lookupKnownWifiPassword(const char* ssid, char* passOut, size_t passSize) {
  if (!ssid || !passOut || passSize == 0) return false;
  passOut[0] = '\0';
  bool found = false;
  if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(30)) == pdTRUE) {
    for (uint8_t i = 0; i < savedWifiCount; i++) {
      if (strcmp(savedWifis[i].ssid, ssid) == 0) {
        strncpy(passOut, savedWifis[i].pass, passSize - 1);
        passOut[passSize - 1] = '\0';
        found = true;
        break;
      }
    }
    if (!found) {
      if (!(forgetDefaultWifiMask & 0x01) && strcmp(ssid, WIFI_SSID_1) == 0) { strncpy(passOut, WIFI_PASS_1, passSize - 1); found = true; }
      else if (!(forgetDefaultWifiMask & 0x02) && strcmp(ssid, WIFI_SSID_2) == 0) { strncpy(passOut, WIFI_PASS_2, passSize - 1); found = true; }
      else if (!(forgetDefaultWifiMask & 0x04) && strcmp(ssid, WIFI_SSID_3) == 0) { strncpy(passOut, WIFI_PASS_3, passSize - 1); found = true; }
    }
    xSemaphoreGive(cloudMutex);
  }
  return found;
}

void rebuildWifiMulti() {
  if (wifiMultiPtr) { delete wifiMultiPtr; wifiMultiPtr = nullptr; }
  wifiMultiPtr = new WiFiMulti();

  SavedWifiEntry localSaved[MAX_SAVED_WIFIS];
  uint8_t localCnt = 0, localFgMask = 0;
  if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(50)) == pdTRUE) {
    localCnt = savedWifiCount;
    memcpy(localSaved, savedWifis, sizeof(localSaved));
    localFgMask = forgetDefaultWifiMask;
    xSemaphoreGive(cloudMutex);
  }

  auto inSaved = [&](const char* defSsid) -> bool {
    for (uint8_t i = 0; i < localCnt; i++) {
      if (strcmp(localSaved[i].ssid, defSsid) == 0) return true;
    }
    return false;
  };

  for (uint8_t i = 0; i < localCnt; i++) {
    if (localSaved[i].ssid[0] != '\0') wifiMultiPtr->addAP(localSaved[i].ssid, localSaved[i].pass);
  }
  if (!(localFgMask & 0x01) && strlen(WIFI_SSID_1) > 0 && !inSaved(WIFI_SSID_1)) wifiMultiPtr->addAP(WIFI_SSID_1, WIFI_PASS_1);
  if (!(localFgMask & 0x02) && strlen(WIFI_SSID_2) > 0 && !inSaved(WIFI_SSID_2)) wifiMultiPtr->addAP(WIFI_SSID_2, WIFI_PASS_2);
  if (!(localFgMask & 0x04) && strlen(WIFI_SSID_3) > 0 && !inSaved(WIFI_SSID_3)) wifiMultiPtr->addAP(WIFI_SSID_3, WIFI_PASS_3);
}

static bool isKnownWifiSsid(const String& ssid, const SavedWifiEntry* localSaved, uint8_t localCnt, uint8_t localFgMask) {
  for (uint8_t i = 0; i < localCnt; i++) {
    if (ssid == localSaved[i].ssid) return true;
  }
  if (!(localFgMask & 0x01) && ssid == WIFI_SSID_1) return true;
  if (!(localFgMask & 0x02) && ssid == WIFI_SSID_2) return true;
  if (!(localFgMask & 0x04) && ssid == WIFI_SSID_3) return true;
  return false;
}

static void buildWifiCurStatusJson(char* out, size_t outSize) {
  char ipCopy[24] = "0.0.0.0", prefCopy[33] = "";
  if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(15)) == pdTRUE) {
    strncpy(ipCopy, currentNetIpBuf, sizeof(ipCopy) - 1);
    strncpy(prefCopy, preferredWifiSsid, sizeof(prefCopy) - 1);
    xSemaphoreGive(cloudMutex);
  }
  const char* modeStr = (currentNetMode == NET_ROUTER) ? "ROUTER" : (currentNetMode == NET_LOCAL_AP) ? "LOCAL_AP" : "CONNECTING";
  String curSsid = (currentNetMode == NET_ROUTER && WiFi.status() == WL_CONNECTED) ? WiFi.SSID() : String(AP_SSID);
  int curRssi = (currentNetMode == NET_ROUTER && WiFi.status() == WL_CONNECTED) ? WiFi.RSSI() : 0;
  char safeSsid[80], safePref[80];
  sanitizeJsonString(curSsid, safeSsid, sizeof(safeSsid));
  sanitizeJsonString(String(prefCopy), safePref, sizeof(safePref));
  snprintf(out, outSize, "{\"mode\":\"%s\",\"ssid\":\"%s\",\"ip\":\"%s\",\"rssi\":%d,\"pref\":\"%s\"}",
           modeStr, safeSsid, ipCopy, curRssi, safePref);
}

static void buildWifiSavedListJson(char* out, size_t outSize) {
  SavedWifiEntry localSaved[MAX_SAVED_WIFIS];
  uint8_t localCnt = 0, localFgMask = 0;
  char prefCopy[33] = "";
  if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(20)) == pdTRUE) {
    localCnt = savedWifiCount;
    memcpy(localSaved, savedWifis, sizeof(localSaved));
    localFgMask = forgetDefaultWifiMask;
    strncpy(prefCopy, preferredWifiSsid, sizeof(prefCopy) - 1);
    xSemaphoreGive(cloudMutex);
  }
  char safePref[80];
  sanitizeJsonString(String(prefCopy), safePref, sizeof(safePref));
  size_t pos = snprintf(out, outSize, "{\"pref\":\"%s\",\"saved\":[", safePref);
  bool first = true;
  auto appendItem = [&](const char* s, const char* src) {
    if (!s || s[0] == '\0' || pos + 96 >= outSize) return;
    char safeS[80];
    sanitizeJsonString(String(s), safeS, sizeof(safeS));
    pos += snprintf(out + pos, outSize - pos, "%s{\"s\":\"%s\",\"src\":\"%s\"}", first ? "" : ",", safeS, src);
    first = false;
  };
  auto inSaved = [&](const char* defS) -> bool {
    for (uint8_t i = 0; i < localCnt; i++) {
      if (strcmp(localSaved[i].ssid, defS) == 0) return true;
    }
    return false;
  };
  for (uint8_t i = 0; i < localCnt; i++) appendItem(localSaved[i].ssid, "nvs");
  if (!(localFgMask & 0x01) && strlen(WIFI_SSID_1) > 0 && !inSaved(WIFI_SSID_1)) appendItem(WIFI_SSID_1, "def");
  if (!(localFgMask & 0x02) && strlen(WIFI_SSID_2) > 0 && !inSaved(WIFI_SSID_2)) appendItem(WIFI_SSID_2, "def");
  if (!(localFgMask & 0x04) && strlen(WIFI_SSID_3) > 0 && !inSaved(WIFI_SSID_3)) appendItem(WIFI_SSID_3, "def");
  snprintf(out + pos, outSize - pos, "]}");
}

void sendWifiManagerSyncTo(uint8_t num) {
  char curBuf[320], listBuf[1024];
  buildWifiCurStatusJson(curBuf, sizeof(curBuf));
  buildWifiSavedListJson(listBuf, sizeof(listBuf));
  webSocket.sendTXT(num, "WIFI_CUR_STATUS:" + String(curBuf));
  webSocket.sendTXT(num, "WIFI_SAVED_LIST:" + String(listBuf));
}

void broadcastWifiManagerSync() {
  char curBuf[320], listBuf[1024];
  buildWifiCurStatusJson(curBuf, sizeof(curBuf));
  buildWifiSavedListJson(listBuf, sizeof(listBuf));
  webSocket.broadcastTXT("WIFI_CUR_STATUS:" + String(curBuf));
  webSocket.broadcastTXT("WIFI_SAVED_LIST:" + String(listBuf));
}

void printNetStatusToSerial(const char* tag) {
  char ipCopy[24] = "0.0.0.0";
  if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(15)) == pdTRUE) {
    strncpy(ipCopy, currentNetIpBuf, sizeof(ipCopy) - 1);
    ipCopy[sizeof(ipCopy) - 1] = '\0';
    xSemaphoreGive(cloudMutex);
  }
  if (currentNetMode == NET_LOCAL_AP) {
    Serial.printf("[%s] Mode=LOCAL_AP (Lock=%s) | WiFi: \"%s\" (Pass: %s) | http://%s | http://kinh-ir.local | GW=%s\n",
                  tag, lockLocalApOnly ? "ON" : "OFF", AP_SSID, AP_PASS, ipCopy,
                  gatewayOnline ? gatewayIP.toString().c_str() : "OFFLINE");
    Serial.println("      -> Ket noi WiFi \"kinh-ir\" roi mo http://192.168.4.1 | Nhan 'r' de noi lai Router");
  } else if (currentNetMode == NET_ROUTER && WiFi.status() == WL_CONNECTED) {
    Serial.printf("[%s] Mode=ROUTER | SSID=\"%s\" (%d dBm) | http://%s | http://kinh-ir.local (%s) | GW=%s\n",
                  tag, WiFi.SSID().c_str(), (int)WiFi.RSSI(), ipCopy,
                  mdnsIsRunning ? "OK" : "ERR",
                  gatewayOnline ? gatewayIP.toString().c_str() : "OFFLINE");
    Serial.println("      -> Nhan 'x' de NGAT Router & ve ngay Local AP (kinh-ir / 192.168.4.1)");
  } else {
    Serial.printf("[%s] Dang thu ket noi Router... (Nhan 'x' de ngat & ve ngay Local AP)\n", tag);
  }
}

void activateLocalApFallback() {
  WiFi.setAutoReconnect(false);
  WiFi.disconnect(false);
  vTaskDelay(pdMS_TO_TICKS(60));
  WiFi.mode(WIFI_AP_STA);
  WiFi.setHostname("kinh-ir");
  WiFi.setSleep(false);
  esp_wifi_set_ps(WIFI_PS_NONE);
  if (!isThermalThrottled) WiFi.setTxPower(WIFI_POWER_19_5dBm);
  WiFi.softAP(AP_SSID, AP_PASS, AP_FIXED_CHANNEL);
  IPAddress apIp = WiFi.softAPIP();
  if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(20)) == pdTRUE) {
    snprintf(currentNetIpBuf, sizeof(currentNetIpBuf), "%s", apIp.toString().c_str());
    xSemaphoreGive(cloudMutex);
  }
  currentNetMode = NET_LOCAL_AP;
  pendingUdpRebind = true;
  pendingNetBroadcast = true;
  pendingLanAnnounce = true;
  pendingSerialNetReport = true;
}

static bool connectToPreferredOrMulti(uint32_t multiTimeoutMs) {
  SavedWifiEntry localSaved[MAX_SAVED_WIFIS];
  uint8_t localCnt = 0, localFgMask = 0;
  char prefS[33] = "", prefP[65] = "";
  if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(30)) == pdTRUE) {
    localCnt = savedWifiCount;
    memcpy(localSaved, savedWifis, sizeof(localSaved));
    localFgMask = forgetDefaultWifiMask;
    strncpy(prefS, preferredWifiSsid, sizeof(prefS) - 1);
    strncpy(prefP, preferredWifiPass, sizeof(prefP) - 1);
    xSemaphoreGive(cloudMutex);
  }

  WiFi.setHostname("kinh-ir");
  WiFi.setSleep(false);
  esp_wifi_set_ps(WIFI_PS_NONE);
  if (!isThermalThrottled) WiFi.setTxPower(WIFI_POWER_19_5dBm);

  int n = WiFi.scanNetworks(false, false, false, 140);
  bool foundPref = false, foundAnyKnown = false;
  for (int i = 0; i < n; i++) {
    String s = WiFi.SSID(i);
    if (prefS[0] != '\0' && s == prefS) foundPref = true;
    if (isKnownWifiSsid(s, localSaved, localCnt, localFgMask)) foundAnyKnown = true;
  }
  WiFi.scanDelete();

  if (pendingForceLocalAp || lockLocalApOnly) return false;
  if (foundPref) {
    WiFi.begin(prefS, prefP);
    unsigned long st = millis();
    while (WiFi.status() != WL_CONNECTED && (millis() - st < 8500UL) && !pendingForceLocalAp && !lockLocalApOnly) {
      vTaskDelay(pdMS_TO_TICKS(150));
    }
    if (WiFi.status() == WL_CONNECTED && !pendingForceLocalAp && !lockLocalApOnly) return true;
  }
  if (pendingForceLocalAp || lockLocalApOnly || !foundAnyKnown) return false;
  if (!wifiMultiPtr) rebuildWifiMulti();
  return (wifiMultiPtr && wifiMultiPtr->run(multiTimeoutMs) == WL_CONNECTED);
}

bool probeRouterRecovery() {
  if (connectToPreferredOrMulti(10000)) {
    WiFi.setSleep(false);
    esp_wifi_set_ps(WIFI_PS_NONE);
    if (!isThermalThrottled) WiFi.setTxPower(WIFI_POWER_19_5dBm);
    WiFi.setAutoReconnect(true);

    pendingRejoinRepeats = 2;
    vTaskDelay(pdMS_TO_TICKS(600));
    WiFi.softAPdisconnect(true);
    WiFi.mode(WIFI_STA);
    WiFi.setHostname("kinh-ir");
    WiFi.setSleep(false);
    esp_wifi_set_ps(WIFI_PS_NONE);
    if (!isThermalThrottled) WiFi.setTxPower(WIFI_POWER_19_5dBm);

    if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(20)) == pdTRUE) {
      snprintf(currentNetIpBuf, sizeof(currentNetIpBuf), "%s", WiFi.localIP().toString().c_str());
      xSemaphoreGive(cloudMutex);
    }
    currentNetMode = NET_ROUTER;
    pendingUdpRebind = true;
    pendingNetBroadcast = true;
    pendingLanAnnounce = true;
    pendingRouterBuzzer = true;
    syncTelemetryToCloud();
    return true;
  }
  return false;
}

volatile int lastCloudHttpCode = 0;
void cloudSyncTask(void * parameter) {
  vTaskDelay(pdMS_TO_TICKS(500));
  rebuildWifiMulti();

  WiFi.setHostname("kinh-ir");
  WiFi.setSleep(false);
  esp_wifi_set_ps(WIFI_PS_NONE);
  if (!isThermalThrottled) WiFi.setTxPower(WIFI_POWER_19_5dBm);
  WiFi.setAutoReconnect(true);

  unsigned long routerBootStartMs = millis(), routerLostStartMs = 0, lastRecoveryProbeMs = 0;
  unsigned long routerConnectedAtMs = 0;

  while (millis() - routerBootStartMs < 25000UL) {
    if (pendingWifiConnectNow || pendingWifiScan || pendingForceLocalAp || lockLocalApOnly) break;
    if (connectToPreferredOrMulti(10000)) {
      WiFi.setSleep(false);
      esp_wifi_set_ps(WIFI_PS_NONE);
      if (!isThermalThrottled) WiFi.setTxPower(WIFI_POWER_19_5dBm);
      WiFi.setAutoReconnect(true);

      if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(20)) == pdTRUE) {
        snprintf(currentNetIpBuf, sizeof(currentNetIpBuf), "%s", WiFi.localIP().toString().c_str());
        xSemaphoreGive(cloudMutex);
      }
      currentNetMode = NET_ROUTER;
      routerConnectedAtMs = millis();
      pendingUdpRebind = true;
      pendingNetBroadcast = true;
      pendingLanAnnounce = true;
      pendingRouterBuzzer = true;
      pendingSerialNetReport = true;
      break;
    }
    vTaskDelay(pdMS_TO_TICKS(400));
  }

  if (currentNetMode != NET_ROUTER || pendingForceLocalAp || lockLocalApOnly) {
    pendingForceLocalAp = false;
    activateLocalApFallback();
    lastRecoveryProbeMs = millis();
  }

  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(120));
    if (isOtaUpdating) continue;
    unsigned long now = millis();

    if (pendingForceLocalAp) {
      pendingForceLocalAp = false;
      forceRouterRetry = false;
      activateLocalApFallback();
      lastRecoveryProbeMs = now;
      continue;
    }

    if (pendingWifiRebuild) {
      pendingWifiRebuild = false;
      rebuildWifiMulti();
    }

    if (pendingWifiScan) {
      pendingWifiScan = false;
      int n = WiFi.scanNetworks(false, false, false, 120);
      struct ScanRow { String ssid; int rssi; bool enc; };
      ScanRow rows[14];
      uint8_t rCnt = 0;
      for (int i = 0; i < n; i++) {
        String s = WiFi.SSID(i);
        if (s.length() == 0) continue;
        int r = WiFi.RSSI(i);
        bool enc = (WiFi.encryptionType(i) != WIFI_AUTH_OPEN);
        int dup = -1;
        for (uint8_t k = 0; k < rCnt; k++) {
          if (rows[k].ssid == s) { dup = k; break; }
        }
        if (dup >= 0) {
          if (r > rows[dup].rssi) { rows[dup].rssi = r; rows[dup].enc = enc; }
        } else if (rCnt < 14) {
          rows[rCnt++] = { s, r, enc };
        }
      }
      WiFi.scanDelete();
      for (uint8_t i = 0; i < rCnt; i++) {
        for (uint8_t j = i + 1; j < rCnt; j++) {
          if (rows[j].rssi > rows[i].rssi) { ScanRow tmp = rows[i]; rows[i] = rows[j]; rows[j] = tmp; }
        }
      }
      if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(40)) == pdTRUE) {
        size_t pos = 0;
        pos += snprintf(wifiScanJsonBuf + pos, sizeof(wifiScanJsonBuf) - pos, "[");
        for (uint8_t i = 0; i < rCnt && pos + 96 < sizeof(wifiScanJsonBuf); i++) {
          char safeS[80];
          sanitizeJsonString(rows[i].ssid, safeS, sizeof(safeS));
          pos += snprintf(wifiScanJsonBuf + pos, sizeof(wifiScanJsonBuf) - pos,
                          "%s{\"s\":\"%s\",\"r\":%d,\"e\":%d}",
                          i == 0 ? "" : ",", safeS, rows[i].rssi, rows[i].enc ? 1 : 0);
        }
        snprintf(wifiScanJsonBuf + pos, sizeof(wifiScanJsonBuf) - pos, "]");
        xSemaphoreGive(cloudMutex);
      }
      pendingWifiScanBroadcast = true;
    }

    if (pendingWifiConnectNow) {
      pendingWifiConnectNow = false;
      char tSsid[33] = "", tPass[65] = "";
      if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(30)) == pdTRUE) {
        strncpy(tSsid, connectTargetSsid, sizeof(tSsid) - 1);
        strncpy(tPass, connectTargetPass, sizeof(tPass) - 1);
        xSemaphoreGive(cloudMutex);
      }
      if (tSsid[0] != '\0') {
        if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(20)) == pdTRUE) {
          snprintf(wifiMgrStatusBuf, sizeof(wifiMgrStatusBuf), "CONNECTING,%s", tSsid);
          xSemaphoreGive(cloudMutex);
        }
        pendingWifiMgrStatusBroadcast = true;
        vTaskDelay(pdMS_TO_TICKS(150));

        bool wasApMode = (currentNetMode == NET_LOCAL_AP) || (WiFi.getMode() == WIFI_AP_STA);
        WiFi.mode(wasApMode ? WIFI_AP_STA : WIFI_STA);
        WiFi.setHostname("kinh-ir");
        WiFi.setSleep(false);
        esp_wifi_set_ps(WIFI_PS_NONE);
        if (!isThermalThrottled) WiFi.setTxPower(WIFI_POWER_19_5dBm);
        WiFi.disconnect(false);
        vTaskDelay(pdMS_TO_TICKS(180));
        WiFi.begin(tSsid, tPass);

        unsigned long waitStart = millis();
        while (WiFi.status() != WL_CONNECTED && (millis() - waitStart < 12000UL)) {
          vTaskDelay(pdMS_TO_TICKS(250));
        }

        if (WiFi.status() == WL_CONNECTED) {
          String newIp = WiFi.localIP().toString();
          int rssi = WiFi.RSSI();
          if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(20)) == pdTRUE) {
            snprintf(currentNetIpBuf, sizeof(currentNetIpBuf), "%s", newIp.c_str());
            snprintf(wifiMgrStatusBuf, sizeof(wifiMgrStatusBuf), "CONNECTED,%s,%s,%d", tSsid, newIp.c_str(), rssi);
            xSemaphoreGive(cloudMutex);
          }
          pendingWifiMgrStatusBroadcast = true;
          vTaskDelay(pdMS_TO_TICKS(2500));

          if (WiFi.getMode() == WIFI_AP_STA) {
            pendingRejoinRepeats = 2;
            vTaskDelay(pdMS_TO_TICKS(400));
            WiFi.softAPdisconnect(true);
            WiFi.mode(WIFI_STA);
            WiFi.setHostname("kinh-ir");
            WiFi.setSleep(false);
            esp_wifi_set_ps(WIFI_PS_NONE);
            if (!isThermalThrottled) WiFi.setTxPower(WIFI_POWER_19_5dBm);
          }
          currentNetMode = NET_ROUTER;
          routerConnectedAtMs = millis();
          routerLostStartMs = 0;
          pendingUdpRebind = true;
          pendingNetBroadcast = true;
          pendingLanAnnounce = true;
          pendingRouterBuzzer = true;
          pendingWifiListBroadcast = true;
          syncTelemetryToCloud();
        } else {
          WiFi.disconnect(false);
          if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(20)) == pdTRUE) {
            snprintf(wifiMgrStatusBuf, sizeof(wifiMgrStatusBuf), "FAILED,%s", tSsid);
            xSemaphoreGive(cloudMutex);
          }
          pendingWifiMgrStatusBroadcast = true;
          pendingWifiListBroadcast = true;
          if (!wasApMode) {
            if (!connectToPreferredOrMulti(7000)) {
              activateLocalApFallback();
              lastRecoveryProbeMs = millis();
            } else {
              if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(20)) == pdTRUE) {
                snprintf(currentNetIpBuf, sizeof(currentNetIpBuf), "%s", WiFi.localIP().toString().c_str());
                xSemaphoreGive(cloudMutex);
              }
              currentNetMode = NET_ROUTER;
              pendingNetBroadcast = true;
            }
          }
        }
      }
      continue;
    }

    if (currentNetMode == NET_LOCAL_AP) {
      if (forceRouterRetry) {
        lockLocalApOnly = false;
        forceRouterRetry = false;
        lastRecoveryProbeMs = now;
        if (probeRouterRecovery()) {
          routerConnectedAtMs = millis();
        }
        pendingSerialNetReport = true;
      } else if (!lockLocalApOnly && (activeWsClientCount == 0) && (now - lastRecoveryProbeMs >= 12000UL)) {
        lastRecoveryProbeMs = now;
        if (probeRouterRecovery()) {
          routerConnectedAtMs = millis();
          pendingSerialNetReport = true;
        }
      }
      continue;
    }

    if (WiFi.status() != WL_CONNECTED) {
      if (routerLostStartMs == 0) routerLostStartMs = now;
      if (connectToPreferredOrMulti(8000)) {
        routerLostStartMs = 0;
        routerConnectedAtMs = millis();
        WiFi.setSleep(false);
        esp_wifi_set_ps(WIFI_PS_NONE);
        if (!isThermalThrottled) WiFi.setTxPower(WIFI_POWER_19_5dBm);
        if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(20)) == pdTRUE) {
          snprintf(currentNetIpBuf, sizeof(currentNetIpBuf), "%s", WiFi.localIP().toString().c_str());
          xSemaphoreGive(cloudMutex);
        }
        pendingUdpRebind = true;
        pendingNetBroadcast = true;
        pendingLanAnnounce = true;
      } else if (now - routerLostStartMs >= 18000UL) {
        routerLostStartMs = 0;
        activateLocalApFallback();
        lastRecoveryProbeMs = now;
      }
      continue;
    } else {
      routerLostStartMs = 0;
      if (!isThermalThrottled && WiFi.RSSI() < -65) WiFi.setTxPower(WIFI_POWER_19_5dBm);
      if (WiFi.getMode() == WIFI_AP_STA) {
        pendingRejoinRepeats = 2;
        WiFi.softAPdisconnect(true);
        WiFi.mode(WIFI_STA);
        WiFi.setHostname("kinh-ir");
        WiFi.setSleep(false);
        esp_wifi_set_ps(WIFI_PS_NONE);
        if (!isThermalThrottled) WiFi.setTxPower(WIFI_POWER_19_5dBm);
        pendingUdpRebind = true;
      }
    }

    if (now - routerConnectedAtMs < 3000UL) {
      continue;
    }

    String localCmd = "";
    char localSentence[200] = "";
    bool hasSentence = false;
    bool localHighPriority = false;
    uint8_t localRetriesLeft = 0;

    if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(20)) == pdTRUE) {
      if (pendingCloudCommand.length() > 0) { localCmd = pendingCloudCommand; pendingCloudCommand = ""; }
      if (cloudLogCount > 0) {
        strncpy(localSentence, cloudLogQueue[cloudLogHead].sentence, sizeof(localSentence) - 1);
        localSentence[sizeof(localSentence) - 1] = '\0';
        localHighPriority = cloudLogQueue[cloudLogHead].highPriority;
        localRetriesLeft = cloudLogQueue[cloudLogHead].retriesLeft;
        cloudLogHead = (cloudLogHead + 1) % CLOUD_LOG_QUEUE_SIZE;
        cloudLogCount--;
        hasSentence = true;
      }
      xSemaphoreGive(cloudMutex);
    }

    if (localCmd.length() > 0) {
      secureClient.setInsecure();
      secureClient.setHandshakeTimeout(8);
      HTTPClient cmdPost;
      cmdPost.setConnectTimeout(5000);
      cmdPost.setReuse(true);
      cmdPost.begin(secureClient, CLOUD_COMMAND_URL);
      cmdPost.addHeader("Content-Type", "application/json");
      cmdPost.setTimeout(6000);
      static char cmdJson[96], safeCmd[64];
      sanitizeJsonString(localCmd, safeCmd, sizeof(safeCmd));
      snprintf(cmdJson, sizeof(cmdJson), "{\"command\":\"%s\"}", safeCmd);
      int cCode = cmdPost.POST((uint8_t*)cmdJson, strlen(cmdJson));
      if (cCode < 200 || cCode >= 300) secureClient.stop();
      cmdPost.end();
    }

    if (hasSentence) {
      bool postedOk = false;
      uint8_t maxAttempts = localHighPriority ? 2 : 1;
      for (uint8_t attempt = 0; attempt < maxAttempts && !postedOk; attempt++) {
        if (localHighPriority || attempt > 0) secureClient.stop();
        secureClient.setInsecure();
        secureClient.setHandshakeTimeout(8);
        HTTPClient http;
        http.setConnectTimeout(5000);
        http.setReuse(!localHighPriority);
        http.begin(secureClient, CLOUD_SERVER_URL);
        http.addHeader("Content-Type", "application/json");
        http.setTimeout(6000);
        static char safeSentence[240], jsonPayload[380];
        sanitizeJsonString(String(localSentence), safeSentence, sizeof(safeSentence));
        snprintf(jsonPayload, sizeof(jsonPayload),
                 "{\"sentence\":\"%s\",\"attention\":%d,\"meditation\":%d,\"signalQuality\":%d,\"cfi\":%d}",
                 safeSentence, (int)attention, (int)meditation, (int)signalQuality, (int)cfiScore);
        int logCode = http.POST((uint8_t*)jsonPayload, strlen(jsonPayload));
        if (logCode >= 200 && logCode < 300) {
          postedOk = true;
        } else {
          secureClient.stop();
          Serial.printf("[CLOUD LOG ERR] HTTP=%d attempt=%u\n", logCode, (unsigned)(attempt + 1));
          if (attempt + 1 < maxAttempts) vTaskDelay(pdMS_TO_TICKS(250));
        }
        http.end();
      }
      if (!postedOk && localRetriesLeft > 0) {
        enqueueCloudSentenceWithRetry(String(localSentence), localHighPriority, localRetriesLeft - 1);
        vTaskDelay(pdMS_TO_TICKS(500));
      }
    }

    if (pendingTelemetry) {
      pendingTelemetry = false;
      secureClient.setInsecure();
      secureClient.setHandshakeTimeout(8);
      HTTPClient http;
      http.setConnectTimeout(5000);
      http.setReuse(true);
      http.begin(secureClient, CLOUD_TELEMETRY_URL);
      http.addHeader("Content-Type", "application/json");
      http.setTimeout(6000);

      unsigned long fatigueSecLeft = 0;
      if (isFatigueLocked) {
        unsigned long elapsed = millis() - fatigueLockStartTime;
        if (elapsed < fatigueLockDurationMs) fatigueSecLeft = (fatigueLockDurationMs - elapsed) / 1000;
      }

      const char* inModeStr  = (currentInputMode == INPUT_IR_ONLY) ? "IR_ONLY" : (currentInputMode == INPUT_NOD_ONLY) ? "NOD_ONLY" : "HYBRID";
      const char* nodModeStr = (currentNodMode == NOD_MODE_LIGHT) ? "LIGHT" : (currentNodMode == NOD_MODE_HEAVY) ? "HEAVY" : "DUAL";
      const char* netModeStr = (currentNetMode == NET_ROUTER) ? "ROUTER" : (currentNetMode == NET_LOCAL_AP) ? "LOCAL_AP" : "CONNECTING";
      const char* pwrSrcStr  = (USE_INA226 || (USE_BATTERY_ADC && batPowerMode == 0)) ? "LIPO" : "USB_5V";
      const char* scanSpStr  = (currentScanSpeed == 0) ? "SLOW" :
                               (currentScanSpeed == 2) ? "FAST" :
                               (currentScanSpeed == 3) ? "VFAST" : "MEDIUM";

      String sentCopy = "";
      if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(15)) == pdTRUE) {
        sentCopy = lastSentCommunication;
        xSemaphoreGive(cloudMutex);
      }
      static char safeLastSentence[240], safeWifiSsid[80];
      sanitizeJsonString(sentCopy, safeLastSentence, sizeof(safeLastSentence));
      sanitizeJsonString(WiFi.SSID(), safeWifiSsid, sizeof(safeWifiSsid));

      static char payload[1536];
      snprintf(payload, sizeof(payload),
               "{\"isSleeping\":%s,\"isControlLocked\":%s,\"signalQuality\":%d,"
               "\"isFatigueLocked\":%s,\"fatigueSecLeft\":%lu,\"cfi\":%d,"
               "\"enableAutoLock\":%s,\"imuUndoMode\":0,\"scanSpeed\":\"%s\","
               "\"coreTemp\":%.1f,\"temperature\":%.1f,\"pitch\":%.1f,\"roll\":%.1f,"
               "\"battery\":%d,\"voltage\":%.2f,\"current\":%.1f,\"power\":%.1f,\"shuntVoltage\":%.2f,"
               "\"powerSource\":\"%s\","
               "\"attention\":%d,\"meditation\":%d,\"delta\":%lu,\"theta\":%lu,\"irDelta\":%.1f,"
               "\"irThresh\":%.1f,\"imuThresh\":%.1f,\"tinymlConf\":%.1f,\"tinymlUs\":%lu,"
               "\"inputMode\":\"%s\",\"nodMode\":\"%s\","
               "\"relay1\":%s,\"relay2\":%s,\"rgbLed\":%s,"
               "\"gwLightPct\":%u,\"gwFanPct\":%u,\"gwTimerSec\":%lu,\"gwTemp\":%.1f,\"gwRssi\":%d,"
               "\"gatewayOnline\":%s,\"gatewayIp\":\"%s\",\"netMode\":\"%s\",\"localIp\":\"%s\","
               "\"wifiSsid\":\"%s\",\"wifiRssi\":%d,"
               "\"staticMinutes\":%u,\"lastSentence\":\"%s\",\"uptime\":%lu}",
               isSleeping ? "true" : "false", isControlLocked ? "true" : "false", (int)signalQuality,
               isFatigueLocked ? "true" : "false", fatigueSecLeft, (int)cfiScore,
               enableAutoLock ? "true" : "false", scanSpStr,
               espCoreTempC, sensorTempC, compPitchAngle, compRollAngle,
               batteryPercent, inaBusVoltage, inaCurrent_mA, inaPower_mW, inaShunt_mV, pwrSrcStr,
               (int)attention, (int)meditation, delta, theta, (float)lastIrDelta,
               irMinThreshold, imuMinTriggerDps, (float)lastTinyMlConfidence, (unsigned long)lastTinyMlLatencyUs,
               inModeStr, nodModeStr,
               relay1State ? "true" : "false", relay2State ? "true" : "false",
               rgbLedEnabled ? "true" : "false",
               (unsigned)gwLightPct, (unsigned)gwFanPct, gwTimerSec, gwC3Temp, gwC3Rssi,
               gatewayOnline ? "true" : "false", gatewayIP.toString().c_str(), netModeStr, currentNetIpBuf,
               safeWifiSsid, (int)WiFi.RSSI(),
               (unsigned int)staticPostureMinutes, safeLastSentence, millis() / 1000UL);

      int code = http.POST((uint8_t*)payload, strlen(payload));
      lastCloudHttpCode = code;
      if (code == 200) {
        parseTelemetryResponseForCmd(http.getString());
      } else {
        secureClient.stop();
        Serial.printf("[CLOUD ERR] Telemetry HTTP code=%d\n", code);
      }
      http.end();
    }
  }
}

void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  switch (type) {
    case WStype_DISCONNECTED:
      activeWsClientCount = webSocket.connectedClients();
      break;

    case WStype_CONNECTED: {
      activeWsClientCount = webSocket.connectedClients();
      if (!isSleeping && !isControlLocked) {
        WiFi.setSleep(false);
        esp_wifi_set_ps(WIFI_PS_NONE);
      }
      if (isFatigueLocked && enableAutoLock) {
        unsigned long elapsed = millis() - fatigueLockStartTime;
        unsigned long secLeft = (elapsed < fatigueLockDurationMs) ? (fatigueLockDurationMs - elapsed) / 1000 : 0;
        webSocket.sendTXT(num, "FATIGUE_LOCK:" + String(secLeft) + "," + fatigueLockSource);
      }

      webSocket.sendTXT(num, (currentScanSpeed == 0) ? "SCAN_SPEED:SLOW" :
                             (currentScanSpeed == 2) ? "SCAN_SPEED:FAST" :
                             (currentScanSpeed == 3) ? "SCAN_SPEED:VFAST" : "SCAN_SPEED:MEDIUM");
      webSocket.sendTXT(num, "SLEEP_TIMEOUT:" + String((unsigned long)(autoSleepTimeoutMs / 60000UL)));
      webSocket.sendTXT(num, rgbLedEnabled ? "RGB_LED:ON" : "RGB_LED:OFF");

      char buf[88];
      snprintf(buf, sizeof(buf), "RELAY:%u,%u", relay1State ? 1 : 0, relay2State ? 1 : 0);
      webSocket.sendTXT(num, buf);

      snprintf(buf, sizeof(buf), "TGAM:%d,%d,%d,%d,%.1f,%.1f",
               (int)signalQuality, (int)attention, (int)meditation, (int)cfiScore, sensorTempC, espCoreTempC);
      webSocket.sendTXT(num, buf);

      snprintf(buf, sizeof(buf), "INA:%.2f,%.1f,%.1f,%d,%d,%.0f,%u,%u",
               inaBusVoltage, inaCurrent_mA, inaPower_mW, batteryPercent, hasINA226 ? 1 : 0,
               batPinMv, (unsigned)batPowerMode, (unsigned)currentPwrStage);
      webSocket.sendTXT(num, buf);

      webSocket.sendTXT(num, (currentNodMode == NOD_MODE_LIGHT) ? "MODE:LIGHT" : (currentNodMode == NOD_MODE_HEAVY) ? "MODE:HEAVY" : "MODE:DUAL");
      webSocket.sendTXT(num, (currentInputMode == INPUT_IR_ONLY) ? "INPUT_MODE:IR_ONLY" : (currentInputMode == INPUT_NOD_ONLY) ? "INPUT_MODE:NOD_ONLY" : "INPUT_MODE:HYBRID");
      webSocket.sendTXT(num, isControlLocked ? "LOCK_CONTROL:ON" : "LOCK_CONTROL:OFF");
      if (isSleeping) webSocket.sendTXT(num, "SLEEPING");

      sendNetStatusTo(num);
      sendGatewayStatusTo(num);
      sendWifiManagerSyncTo(num);
      snprintf(buf, sizeof(buf), "IR_CFG:%.1f,%d,%d,%u",
               irMinThreshold, enableIrDebug ? 1 : 0, enableAutoLock ? 1 : 0, (unsigned)irGazeDirMode);
      webSocket.sendTXT(num, buf);
      snprintf(buf, sizeof(buf), "IMU_CFG:%.1f,%d", imuMinTriggerDps, enableImuDebug ? 1 : 0);
      webSocket.sendTXT(num, buf);
      break;
    }

    case WStype_TEXT: {
      String msg; msg.reserve(length);
      for (size_t i = 0; i < length; i++) msg += (char)payload[i];
      lastActivityTime = millis();

      if (msg == "S") applyPowerStage(PWR_STAGE_SLEEP);
      else if (msg == "W") { lastActivityTime = millis(); applyPowerStage(PWR_STAGE_ACTIVE); }
      else if (msg.startsWith("SLEEP_TIMEOUT:")) {
        int mins = msg.substring(14).toInt();
        if (mins >= 1 && mins <= 60) {
          autoSleepTimeoutMs = (unsigned long)mins * 60UL * 1000UL;
          saveSystemSettings();
        }
      }
      else if (currentPwrStage == PWR_STAGE_DOZE) applyPowerStage(PWR_STAGE_ACTIVE);

      if (msg == "TOGGLE_CONTROL_LOCK") setControlLock(!isControlLocked);
      else if (msg == "LOCK_CONTROL_ON")     setControlLock(true);
      else if (msg == "LOCK_CONTROL_OFF")    setControlLock(false);
      else if (msg == "TOGGLE_AUTO_LOCK")    saveAutoLockSetting(!enableAutoLock);
      else if (msg == "CYCLE_IR_DIR")        saveIrGazeDirMode((irGazeDirMode + 1) % 3);
      else if (msg == "MODE_LIGHT")          setNodMode(NOD_MODE_LIGHT);
      else if (msg == "MODE_HEAVY")          setNodMode(NOD_MODE_HEAVY);
      else if (msg == "MODE_DUAL")           setNodMode(NOD_MODE_DUAL);
      else if (msg == "INPUT_HYBRID")        setInputMode(INPUT_HYBRID_BOTH);
      else if (msg == "INPUT_IR")            setInputMode(INPUT_IR_ONLY);
      else if (msg == "INPUT_NOD")           setInputMode(INPUT_NOD_ONLY);
      else if (msg == "RECONNECT_ROUTER")    forceRouterRetry = true;
      else if (msg == "PING_GATEWAY")        { announceGlassesOnLan(); sendGatewayStatusTo(num); }
      else if (msg == "R1")                  applyRelayLocalAndGateway(1, !relay1State, true);
      else if (msg == "R2")                  applyRelayLocalAndGateway(2, !relay2State, true);
      else if (msg == "SPEED_SLOW")          setScanSpeed(0, false, true);
      else if (msg == "SPEED_MEDIUM")        setScanSpeed(1, false, true);
      else if (msg == "SPEED_FAST")          setScanSpeed(2, false, true);
      else if (msg == "SPEED_VFAST")         setScanSpeed(3, false, true);
      else if (msg == "TOGGLE_RGB")          setRgbLedEnabled(!rgbLedEnabled, true);
      else if (msg == "RESET_BEDSORE")       { postureStaticStartMs = millis(); staticPostureMinutes = 0; syncTelemetryToCloud(); }
      else if (msg.startsWith("GW_PWM:")) {
        String sub = msg.substring(7);
        int ch = sub.toInt();
        int commaIdx = sub.indexOf(',');
        int pct = (commaIdx > 0) ? sub.substring(commaIdx + 1).toInt() : 100;
        if (ch == 1) { gwLightPct = constrain(pct, 15, 100); relay1State = (pct > 0); digitalWrite(RELAY1_PIN, relay1State ? HIGH : LOW); }
        else if (ch == 2) { gwFanPct = constrain(pct, 35, 100); relay2State = (pct > 0); digitalWrite(RELAY2_PIN, relay2State ? HIGH : LOW); }
        char cmdBuf[32];
        snprintf(cmdBuf, sizeof(cmdBuf), "CMD:PWM:%d,%d", ch, pct);
        sendGatewayCustomCmd(cmdBuf);
        broadcastRelayState();
        broadcastGatewayStatus();
        syncTelemetryToCloud();
      }
      else if (msg.startsWith("GW_TIMER:")) {
        int mins = msg.substring(9).toInt();
        gwTimerSec = (mins > 0) ? ((unsigned long)mins * 60UL) : 0;
        char cmdBuf[32];
        snprintf(cmdBuf, sizeof(cmdBuf), "CMD:TIMER:%d", mins);
        sendGatewayCustomCmd(cmdBuf);
        broadcastGatewayStatus();
        syncTelemetryToCloud();
      }
      else if (msg.startsWith("SENTENCE:"))  syncSentenceToCloud(msg.substring(9));
      else if (msg == "SOS")                 { triggerBuzzer(3); enqueueCloudSentence("SOS - CẤP CỨU KHẨN CẤP", true); syncTelemetryToCloud(); }
      else if (msg == "SIMULATE_BLINK") {
        bool simHeavy = isSleeping || (currentNodMode == NOD_MODE_HEAVY) || (currentNodMode == NOD_MODE_DUAL && random(0, 2) == 1);
        fireInstantNodEvent(simHeavy, simHeavy ? 5.2f : 1.7f, simHeavy ? 44.0f : 19.5f, simHeavy ? 120.0f : 28.0f, 30);
      }
      else if (msg == "SIMULATE_FATIGUE")    { cfiScore = 82.0f; triggerLocalFatigueLock(1800, "CFI_OVER_75%"); }
      else if (msg == "SIMULATE_FALL")       { triggerBuzzer(3); webSocket.broadcastTXT("ALERT:SPASM_FALL,2.68,245"); enqueueCloudSentence("CẢNH BÁO KHẨN CẤP: PHÁT HIỆN CO GIẬT / TÉ NGÃ (||A||=2.7g)", true); syncTelemetryToCloud(); }
      else if (msg == "SIMULATE_OVERHEAT") {
        isSimulatedOverheat = !isSimulatedOverheat;
        simulatedOverheatEndMs = millis() + 12000UL;
        lastOverheatAlertMs = 0;
        readPowerMonitor();
      }
      else if (msg == "UNLOCK_FATIGUE")      { releaseLocalFatigueLock(); syncCommandToCloud("IDLE"); }
      else if (msg == "TOGGLE_IR_DEBUG") {
        enableIrDebug = !enableIrDebug;
        setCpuFrequencyMhz((enableIrDebug || enableImuDebug) ? 160 : 80);
        if (!enableIrDebug) webSocket.broadcastTXT("IR_DEBUG:OFF");
        broadcastIrConfig();
      }
      else if (msg == "IR_DEBUG:ON") {
        enableIrDebug = true;
        setCpuFrequencyMhz(160);
        broadcastIrConfig();
      }
      else if (msg == "IR_DEBUG:OFF") {
        enableIrDebug = false;
        setCpuFrequencyMhz((enableIrDebug || enableImuDebug) ? 160 : 80);
        webSocket.broadcastTXT("IR_DEBUG:OFF");
        broadcastIrConfig();
      }
      else if (msg == "IR_THRESH_DOWN") saveIrMinThreshold(irMinThreshold - 2.0f);
      else if (msg == "IR_THRESH_UP")   saveIrMinThreshold(irMinThreshold + 2.0f);
      else if (msg == "IR_AUTO_TUNE")   autoTuneIrThreshold();
      else if (msg == "IR_RECAL")       recalibrateIrBaseline();
      else if (msg == "TOGGLE_IMU_DEBUG") {
        enableImuDebug = !enableImuDebug;
        setCpuFrequencyMhz((enableIrDebug || enableImuDebug) ? 160 : 80);
        if (!enableImuDebug) webSocket.broadcastTXT("IMU_DEBUG:OFF");
        char cfgBuf[36];
        snprintf(cfgBuf, sizeof(cfgBuf), "IMU_CFG:%.1f,%d", imuMinTriggerDps, enableImuDebug ? 1 : 0);
        webSocket.broadcastTXT(cfgBuf);
      }
      else if (msg == "IMU_THRESH_DOWN") saveImuMinDps(imuMinTriggerDps - 2.0f);
      else if (msg == "IMU_THRESH_UP")   saveImuMinDps(imuMinTriggerDps + 2.0f);
      else if (msg == "IMU_AUTO_TUNE")   autoTuneImuThreshold();
      else if (msg == "IMU_RECAL")       recalibrateImuBaseline();
      else if (msg == "DEV_MODE:ON")     { enableDevSerial = true; webSocket.sendTXT(num, "DEV_LOG:Serial Console V23 Ready."); }
      else if (msg == "DEV_MODE:OFF") { enableDevSerial = false; } else if (msg.startsWith("SERIAL_CMD:") && msg.length() >= 12) { enableDevSerial = true; executeDevSerialCommand(msg[11]); }
      else if (msg == "WIFI_GET_LIST") { sendWifiManagerSyncTo(num); }
      else if (msg == "WIFI_SCAN")     { pendingWifiScan = true; }
      else if (msg.startsWith("WIFI_SAVE:")) {
        String raw = msg.substring(10);
        int sep = raw.indexOf('\n');
        String sDec = urlDecode((sep >= 0) ? raw.substring(0, sep) : raw);
        String pDec = (sep >= 0) ? urlDecode(raw.substring(sep + 1)) : "";
        sDec.trim();
        if (sDec.length() > 0 && sDec.length() <= 32 && pDec.length() <= 64) {
          saveOrUpdateWifiEntry(sDec.c_str(), pDec.c_str(), true);
          if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(30)) == pdTRUE) {
            strncpy(connectTargetSsid, sDec.c_str(), sizeof(connectTargetSsid) - 1);
            connectTargetSsid[sizeof(connectTargetSsid) - 1] = '\0';
            strncpy(connectTargetPass, pDec.c_str(), sizeof(connectTargetPass) - 1);
            connectTargetPass[sizeof(connectTargetPass) - 1] = '\0';
            xSemaphoreGive(cloudMutex);
          }
          pendingWifiConnectNow = true;
          sendWifiManagerSyncTo(num);
        }
      }
      else if (msg.startsWith("WIFI_CONNECT_SAVED:")) {
        String sDec = urlDecode(msg.substring(19));
        sDec.trim();
        char pBuf[65] = "";
        if (sDec.length() > 0 && lookupKnownWifiPassword(sDec.c_str(), pBuf, sizeof(pBuf))) {
          if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(30)) == pdTRUE) {
            strncpy(preferredWifiSsid, sDec.c_str(), sizeof(preferredWifiSsid) - 1);
            preferredWifiSsid[sizeof(preferredWifiSsid) - 1] = '\0';
            strncpy(preferredWifiPass, pBuf, sizeof(preferredWifiPass) - 1);
            preferredWifiPass[sizeof(preferredWifiPass) - 1] = '\0';
            saveWifiSettingsToNvs();
            strncpy(connectTargetSsid, sDec.c_str(), sizeof(connectTargetSsid) - 1);
            connectTargetSsid[sizeof(connectTargetSsid) - 1] = '\0';
            strncpy(connectTargetPass, pBuf, sizeof(connectTargetPass) - 1);
            connectTargetPass[sizeof(connectTargetPass) - 1] = '\0';
            xSemaphoreGive(cloudMutex);
          }
          pendingWifiConnectNow = true;
          sendWifiManagerSyncTo(num);
        }
      }
      else if (msg.startsWith("WIFI_FORGET:")) {
        String sDec = urlDecode(msg.substring(12));
        sDec.trim();
        forgetWifiEntry(sDec.c_str());
        sendWifiManagerSyncTo(num);
        webSocket.sendTXT(num, "WIFI_MGR_STATUS:FORGOT," + sDec);
      }
      else if (msg == "WIFI_FORGET_ALL") {
        if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(250)) == pdTRUE) {
          savedWifiCount = 0;
          memset(savedWifis, 0, sizeof(savedWifis));
          preferredWifiSsid[0] = '\0';
          preferredWifiPass[0] = '\0';
          saveWifiSettingsToNvs();
          pendingWifiRebuild = true;
          pendingWifiListBroadcast = true;
          xSemaphoreGive(cloudMutex);
        }
        sendWifiManagerSyncTo(num);
        webSocket.sendTXT(num, "WIFI_MGR_STATUS:FORGOT_ALL");
      }
      else if (msg == "FORCE_LOCAL_AP") {
        lockLocalApOnly = true;
        pendingForceLocalAp = true;
        forceRouterRetry = false;
        triggerBuzzer(1);
      }
else if (msg == "IMU_DEBUG:OFF") {
  enableImuDebug = false;
  setCpuFrequencyMhz((enableIrDebug || enableImuDebug) ? 160 : 80);
  webSocket.broadcastTXT("IMU_DEBUG:OFF");
  char cfgBuf[36];
  snprintf(cfgBuf, sizeof(cfgBuf), "IMU_CFG:%.1f,0", imuMinTriggerDps);
  webSocket.broadcastTXT(cfgBuf);
}
      break;
    }
    default: break;
  }
}

void handleRoot() {
  if (currentNetMode == NET_LOCAL_AP) {
    String host = server.hostHeader();
    if (host.length() > 0 && host != "192.168.4.1" && host != "kinh-ir.local") {
      server.sendHeader("Location", "http://192.168.4.1/", true);
      server.send(302, "text/plain", "");
      return;
    }
  }
  server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  server.sendHeader("Pragma", "no-cache");
  server.sendHeader("Expires", "-1");
  server.sendHeader("Connection", "close");
  server.send_P(200, "text/html", INDEX_HTML);
}

void executeDevSerialCommand(char c) {
  char logBuf[160] = "";
  if (c == '1') { setNodMode(NOD_MODE_LIGHT); snprintf(logBuf, sizeof(logBuf), "[DEV] Độ nhạy: NHẸ"); }
  else if (c == '2') { setNodMode(NOD_MODE_HEAVY); snprintf(logBuf, sizeof(logBuf), "[DEV] Độ nhạy: MẠNH"); }
  else if (c == '3') { setNodMode(NOD_MODE_DUAL); snprintf(logBuf, sizeof(logBuf), "[DEV] Độ nhạy: KÉP"); }
  else if (c == 'l' || c == 'L') { setControlLock(!isControlLocked); snprintf(logBuf, sizeof(logBuf), "[DEV] Khóa tay: %s", isControlLocked ? "BẬT" : "TẮT"); }
  else if (c == 'a' || c == 'A') { saveAutoLockSetting(!enableAutoLock); snprintf(logBuf, sizeof(logBuf), "[DEV] Tự động khóa: %s", enableAutoLock ? "BẬT" : "TẮT"); }
  else if (c == 'v' || c == 'V') {
    saveIrGazeDirMode((irGazeDirMode + 1) % 3);
    snprintf(logBuf, sizeof(logBuf), "[IR V22] Đa cử chỉ: Liếc Trái + Nháy Mắt + Nhìn Lên Kéo Về");
  }
  else if (c == 'i' || c == 'I') { setInputMode(INPUT_IR_ONLY); snprintf(logBuf, sizeof(logBuf), "[DEV] Nguồn: CHỈ KÍNH IR"); }
  else if (c == 'n' || c == 'N') { setInputMode(INPUT_NOD_ONLY); snprintf(logBuf, sizeof(logBuf), "[DEV] Nguồn: CHỈ GẬT ĐẦU"); }
  else if (c == 'h' || c == 'H') { setInputMode(INPUT_HYBRID_BOTH); snprintf(logBuf, sizeof(logBuf), "[DEV] Nguồn: HYBRID KÉP"); }
  else if (c == '4') { triggerBuzzer(1); snprintf(logBuf, sizeof(logBuf), "[DEV] Buzzer 1"); }
  else if (c == '5') { triggerBuzzer(2); snprintf(logBuf, sizeof(logBuf), "[DEV] Buzzer 2"); }
  else if (c == '6') { triggerBuzzer(3); snprintf(logBuf, sizeof(logBuf), "[DEV] Buzzer 3"); }
  else if (c == '7') { applyRelayLocalAndGateway(1, !relay1State, true); snprintf(logBuf, sizeof(logBuf), "[DEV] R1 = %d", relay1State ? 1 : 0); }
  else if (c == '8') { applyRelayLocalAndGateway(2, !relay2State, true); snprintf(logBuf, sizeof(logBuf), "[DEV] R2 = %d", relay2State ? 1 : 0); }
  else if (c == 'r' || c == 'R') { forceRouterRetry = true; snprintf(logBuf, sizeof(logBuf), "[WIFI] Đang dò lại Router..."); }
  else if (c == 'g' || c == 'G') {
    snprintf(logBuf, sizeof(logBuf), "[NET/GW] Mode=%u | IP=%s | mDNS=%s | GW=%s | CloudHTTP=%d | R1=%u R2=%u",
             (uint8_t)currentNetMode, currentNetIpBuf, mdnsIsRunning ? "OK" : "ERR",
             gatewayOnline ? "ONLINE" : "OFFLINE", (int)lastCloudHttpCode, relay1State ? 1 : 0, relay2State ? 1 : 0);
  }
  else if (c == 'd' || c == 'D') {
    enableIrDebug = !enableIrDebug;
    if (!enableIrDebug) webSocket.broadcastTXT("IR_DEBUG:OFF");
    broadcastIrConfig();
    snprintf(logBuf, sizeof(logBuf), "[IR DEBUG] %s", enableIrDebug ? "BẬT" : "TẮT");
  }
  else if (c == 'm' || c == 'M') {
    enableImuDebug = !enableImuDebug;
    if (!enableImuDebug) webSocket.broadcastTXT("IMU_DEBUG:OFF");
    char cfgBuf[36];
    snprintf(cfgBuf, sizeof(cfgBuf), "IMU_CFG:%.1f,%d", imuMinTriggerDps, enableImuDebug ? 1 : 0);
    webSocket.broadcastTXT(cfgBuf);
    snprintf(logBuf, sizeof(logBuf), "[IMU DEBUG] %s", enableImuDebug ? "BẬT" : "TẮT");
  }
  else if (c == '+' || c == ']') { saveIrMinThreshold(irMinThreshold + 2.0f); snprintf(logBuf, sizeof(logBuf), "[IR CFG] Sàn = %.1f", irMinThreshold); }
  else if (c == '-' || c == '[') { saveIrMinThreshold(irMinThreshold - 2.0f); snprintf(logBuf, sizeof(logBuf), "[IR CFG] Sàn = %.1f", irMinThreshold); }
  else if (c == 'c' || c == 'C') { autoTuneIrThreshold(); snprintf(logBuf, sizeof(logBuf), "[IR CFG] Auto-Tune = %.1f", irMinThreshold); }
  else if (c == 'b' || c == 'B') {
    snprintf(logBuf, sizeof(logBuf), "[BAT] GPIO7=%.0fmV (ADC*2=%.2fV) | Disp=%.2fV (%d%%) | %.0fmA | %s",
             batPinMv, rawMeasuredBatVolt, inaBusVoltage, batteryPercent, inaCurrent_mA,
             batAdcFallback ? "Coulomb" : (batPowerMode ? "USB_5V" : "ADC_LiPo"));
  }
  else if (c == 't' || c == 'T') {
    snprintf(logBuf, sizeof(logBuf), "[THERMAL] Lõi ESP32-S3 = %.1f°C | Khung IMU = %.1f°C | CPU = %uMHz | Throttle = %s",
             espCoreTempC, sensorTempC, (unsigned)getCpuFrequencyMhz(), isThermalThrottled ? "ON" : "OFF");
  }
  else if (c == 'y' || c == 'Y') {
    snprintf(logBuf, sizeof(logBuf), "[TINYML 5-6-1] P(Command)=%.1f%% | Suy luận=%luus | RAM=148B | Sàn AGC=%.1f",
             lastTinyMlConfidence, (unsigned long)lastTinyMlLatencyUs, irMinThreshold);
  }
  else if (c == 'k' || c == 'K') {
    setRgbLedEnabled(!rgbLedEnabled, true);
    snprintf(logBuf, sizeof(logBuf), "[LED] RGB = %s", rgbLedEnabled ? "BẬT" : "TẮT HẲN");
  }

  if (logBuf[0] != '\0') {
    Serial.println(logBuf);
    char wsMsg[180];
    snprintf(wsMsg, sizeof(wsMsg), "DEV_LOG:%s", logBuf);
    webSocket.broadcastTXT(wsMsg);
  }
}
void initArduinoOta() {
  static bool otaInited = false;
  if (otaInited) return;
  otaInited = true;

  ArduinoOTA.setHostname("kinh-ir");
  ArduinoOTA.setMdnsEnabled(false);

  ArduinoOTA.onStart([]() {
    isOtaUpdating = true;
    isSleeping = false;
    setCpuFrequencyMhz(160);
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(IR_LED_PULSE_PIN, HIGH);
  });

  ArduinoOTA.onEnd([]() {
    isOtaUpdating = false;
  });

  ArduinoOTA.onError([](ota_error_t error) {
    (void)error;
    isOtaUpdating = false;
  });

  ArduinoOTA.begin();
  isOtaReady = true;
}
void setup() {
  #ifdef RTC_CNTL_BROWN_OUT_ENA
    REG_CLR_BIT(RTC_CNTL_BROWN_OUT_REG, RTC_CNTL_BROWN_OUT_ENA);
  #elif defined(RTC_CNTL_BROWN_OUT_REG)
    WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0);
  #endif

  setCpuFrequencyMhz(80);
  cloudMutex = xSemaphoreCreateMutex();
  updateStatusLed();

  Serial.begin(115200);
  Serial.setTxTimeoutMs(0);
  delay(150);

  pinMode(RELAY1_PIN, OUTPUT);
  pinMode(RELAY2_PIN, OUTPUT);
  digitalWrite(RELAY1_PIN, LOW);
  digitalWrite(RELAY2_PIN, LOW);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, HIGH);
  delay(35);
  digitalWrite(BUZZER_PIN, LOW);

  pinMode(IR_LED_PULSE_PIN, OUTPUT);
  digitalWrite(IR_LED_PULSE_PIN, HIGH);
  pinMode(IR_SENSOR_ADC_PIN, INPUT);
  analogReadResolution(12);
  analogSetPinAttenuation(IR_SENSOR_ADC_PIN, ADC_11db);
#if USE_BATTERY_ADC
  pinMode(BATTERY_PIN, INPUT);
  analogSetPinAttenuation(BATTERY_PIN, ADC_11db);
#endif

  pinMode(I2C_SDA_PIN, INPUT_PULLUP);
  pinMode(I2C_SCL_PIN, INPUT_PULLUP);
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN, 400000);
  Wire.setTimeOut(25);
  delay(20);

  initLSM6DS3();
  loadIrSettings();
  loadImuSettings();
  loadSystemSettings();
  loadWifiSettings();
  updateStatusLed();
  initPowerMonitor();
  readPowerMonitor();

  secureClient.setInsecure();

  WiFi.persistent(false);
  WiFi.setHostname("kinh-ir");
  WiFi.mode(WIFI_STA);
  WiFi.setTxPower(WIFI_POWER_17dBm);
  WiFi.setHostname("kinh-ir");
  WiFi.setAutoReconnect(true);
  WiFi.setSleep(false);
  esp_wifi_set_ps(WIFI_PS_NONE);

  server.on("/", HTTP_GET, handleRoot);
  server.on("/update", HTTP_POST, []() {
    bool ok = !Update.hasError();
    server.sendHeader("Connection", "close");
    server.send(ok ? 200 : 500, "text/plain", ok ? "OK" : "FAIL");
    isOtaUpdating = false;
    if (ok) {
      delay(350);
      ESP.restart();
    }
  }, []() {
    HTTPUpload& upload = server.upload();
    if (upload.status == UPLOAD_FILE_START) {
      isOtaUpdating = true;
      isSleeping = false;
      setCpuFrequencyMhz(160);
      digitalWrite(BUZZER_PIN, LOW);
      digitalWrite(IR_LED_PULSE_PIN, HIGH);
      Update.begin(UPDATE_SIZE_UNKNOWN);
    } else if (upload.status == UPLOAD_FILE_WRITE) {
      if (Update.isRunning() && Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
        Update.printError(Serial);
      }
    } else if (upload.status == UPLOAD_FILE_END) {
      if (Update.isRunning() && !Update.end(true)) {
        Update.printError(Serial);
      }
    } else if (upload.status == UPLOAD_FILE_ABORTED) {
      if (Update.isRunning()) Update.end();
      isOtaUpdating = false;
    }
  });
  server.onNotFound(handleRoot);
  server.begin();
  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
  webSocket.enableHeartbeat(15000, 10000, 2);
  gwUdp.begin(GW_UDP_PORT);

  setCpuFrequencyMhz(160);

  xTaskCreatePinnedToCore(cloudSyncTask, "CloudNetTask", 12288, NULL, 1, NULL, 0);

  Serial.println("\n================ KINH-IR SYSTEM READY ================");
  Serial.println("[SERIAL] Phim nong: 'x'=Ngat mang ve Local AP | 'r'=Noi lai Router | 'g'=Xem mang");

  lastActivityTime = millis();
  lastTelemetrySyncTime = millis();
}

void loop() {
  if (isOtaReady) ArduinoOTA.handle();
  if (isOtaUpdating) {
    server.handleClient();
    yield();
    return;
  }
  webSocket.loop();
  server.handleClient();
  if (currentNetMode == NET_LOCAL_AP) {
    dnsServer.processNextRequest();
  }

  processLSM6DS3();
  processTCRT5000();
  processGatewayUdp();
  updateBuzzer();

  if (pendingRouterBuzzer) {
    pendingRouterBuzzer = false;
    triggerBuzzer(2);
    flashStatusLedOnce(0, 8, 0, 350);
  }

  if (attention > 0 && (millis() - lastNodTriggerMs > 2500UL)) {
    attention = 0;
  }

  CloudCmdAction cloudAct = CLOUD_CMD_NONE;
  unsigned long cloudDur = 0;
  uint16_t cloudExtra = 0;
  while (dequeueCloudAction(cloudAct, cloudDur, cloudExtra)) {
    switch (cloudAct) {
      case CLOUD_CMD_LOCK_REST:
        if (!isFatigueLocked && millis() > ignoreLockUntil) {
          triggerLocalFatigueLock(cloudDur > 0 ? cloudDur : 1800UL, "GLOBAL");
        }
        break;
      case CLOUD_CMD_UNLOCK_REST:
        if (isFatigueLocked) releaseLocalFatigueLock();
        break;
      case CLOUD_CMD_LOCK_CONTROL:
        setControlLock(true);
        break;
      case CLOUD_CMD_UNLOCK_CONTROL:
        setControlLock(false);
        break;
      case CLOUD_CMD_INPUT_HYBRID: setInputMode(INPUT_HYBRID_BOTH); break;
      case CLOUD_CMD_INPUT_IR:     setInputMode(INPUT_IR_ONLY);     break;
      case CLOUD_CMD_INPUT_NOD:    setInputMode(INPUT_NOD_ONLY);    break;
      case CLOUD_CMD_R1_ON:        applyRelayLocalAndGateway(1, true, true);  break;
      case CLOUD_CMD_R1_OFF:       applyRelayLocalAndGateway(1, false, true); break;
      case CLOUD_CMD_R2_ON:        applyRelayLocalAndGateway(2, true, true);  break;
      case CLOUD_CMD_R2_OFF:       applyRelayLocalAndGateway(2, false, true); break;
      case CLOUD_CMD_SENS_LIGHT:   setNodMode(NOD_MODE_LIGHT); break;
      case CLOUD_CMD_SENS_HEAVY:   setNodMode(NOD_MODE_HEAVY); break;
      case CLOUD_CMD_SENS_DUAL:    setNodMode(NOD_MODE_DUAL);  break;
      case CLOUD_CMD_SPEED_SLOW:   setScanSpeed(0, true, true); break;
      case CLOUD_CMD_SPEED_MEDIUM: setScanSpeed(1, true, true); break;
      case CLOUD_CMD_SPEED_FAST:   setScanSpeed(2, true, true); break;
      case CLOUD_CMD_SPEED_VFAST:  setScanSpeed(3, true, true); break;
      case CLOUD_CMD_REMOTE_UNDO:  webSocket.broadcastTXT("REMOTE_UNDO"); break;
      case CLOUD_CMD_RGB_ON:       setRgbLedEnabled(true, true);  break;
      case CLOUD_CMD_RGB_OFF:      setRgbLedEnabled(false, true); break;
      case CLOUD_CMD_FORCE_LOCAL_AP:
        lockLocalApOnly = true;
        pendingForceLocalAp = true;
        forceRouterRetry = false;
        break;
      case CLOUD_CMD_RESET_BEDSORE:
        postureStaticStartMs = millis();
        staticPostureMinutes = 0;
        syncTelemetryToCloud();
        break;
      case CLOUD_CMD_AUTO_LOCK_ON:  saveAutoLockSetting(true);  break;
      case CLOUD_CMD_AUTO_LOCK_OFF: saveAutoLockSetting(false); break;
      case CLOUD_CMD_RECONNECT_RTR: forceRouterRetry = true; break;
      case CLOUD_CMD_IR_AUTOTUNE:   autoTuneIrThreshold();  syncTelemetryToCloud(); break;
      case CLOUD_CMD_IMU_AUTOTUNE:  autoTuneImuThreshold(); syncTelemetryToCloud(); break;
      case CLOUD_CMD_GW_PWM_L: {
        gwLightPct = constrain((int)cloudExtra, 15, 100);
        relay1State = (gwLightPct > 0);
        digitalWrite(RELAY1_PIN, relay1State ? HIGH : LOW);
        char cmdBuf[32];
        snprintf(cmdBuf, sizeof(cmdBuf), "CMD:PWM:1,%u", (unsigned)gwLightPct);
        sendGatewayCustomCmd(cmdBuf);
        broadcastRelayState();
        broadcastGatewayStatus();
        syncTelemetryToCloud();
        break;
      }
      case CLOUD_CMD_GW_PWM_F: {
        gwFanPct = constrain((int)cloudExtra, 35, 100);
        relay2State = (gwFanPct > 0);
        digitalWrite(RELAY2_PIN, relay2State ? HIGH : LOW);
        char cmdBuf[32];
        snprintf(cmdBuf, sizeof(cmdBuf), "CMD:PWM:2,%u", (unsigned)gwFanPct);
        sendGatewayCustomCmd(cmdBuf);
        broadcastRelayState();
        broadcastGatewayStatus();
        syncTelemetryToCloud();
        break;
      }
      case CLOUD_CMD_GW_TIMER: {
        gwTimerSec = (cloudExtra > 0) ? ((unsigned long)cloudExtra * 60UL) : 0;
        char cmdBuf[32];
        snprintf(cmdBuf, sizeof(cmdBuf), "CMD:TIMER:%u", (unsigned)cloudExtra);
        sendGatewayCustomCmd(cmdBuf);
        broadcastGatewayStatus();
        syncTelemetryToCloud();
        break;
      }
      default: break;
    }
  }

  if (pendingUdpRebind) {
    pendingUdpRebind = false;
    gwUdp.stop();
    gwUdp.begin(GW_UDP_PORT);
    startGlassesMdns();
    initArduinoOta();
  }

  refreshGlassesMdns();

  if (pendingNetBroadcast) {
    pendingNetBroadcast = false;
    gatewayOnline = false;
    gatewayIP = IPAddress(0, 0, 0, 0);
    broadcastNetStatus();
    broadcastGatewayStatus();
    broadcastWifiManagerSync();
    if (currentNetMode == NET_LOCAL_AP) flashStatusLedOnce(8, 4, 0, 350);
  }

  if (pendingWifiScanBroadcast) {
    pendingWifiScanBroadcast = false;
    char scanCopy[1400] = "[]";
    if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(20)) == pdTRUE) {
      strncpy(scanCopy, wifiScanJsonBuf, sizeof(scanCopy) - 1);
      xSemaphoreGive(cloudMutex);
    }
    webSocket.broadcastTXT("WIFI_SCAN_RES:" + String(scanCopy));
  }

  if (pendingWifiMgrStatusBroadcast) {
    pendingWifiMgrStatusBroadcast = false;
    char stCopy[160] = "";
    if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(20)) == pdTRUE) {
      strncpy(stCopy, wifiMgrStatusBuf, sizeof(stCopy) - 1);
      xSemaphoreGive(cloudMutex);
    }
    webSocket.broadcastTXT("WIFI_MGR_STATUS:" + String(stCopy));
  }

  if (pendingWifiListBroadcast) {
    pendingWifiListBroadcast = false;
    broadcastWifiManagerSync();
  }

  if (pendingLanAnnounce) {
    pendingLanAnnounce = false;
    announceGlassesOnLan();
  }

  if (pendingSerialNetReport) {
    pendingSerialNetReport = false;
    printNetStatusToSerial("NET");
  }

  static unsigned long lastPeriodicNetLogMs = 0;
  if (!isSleeping && (millis() - lastPeriodicNetLogMs >= 10000UL)) {
    lastPeriodicNetLogMs = millis();
    printNetStatusToSerial("NET");
  }

  if (Serial.available() > 0) {
    static char lastSerChar = 0;
    char c = Serial.read();
    if (c == '~' || c == '?') {
      enableDevSerial = !enableDevSerial;
      Serial.printf("[SERIAL] DevMode=%s\n", enableDevSerial ? "ON" : "OFF");
      printNetStatusToSerial("STATUS");
    } else if (c == 'x' || c == 'X') {
      lockLocalApOnly = true;
      pendingForceLocalAp = true;
      forceRouterRetry = false;
      triggerBuzzer(1);
      Serial.println("\n[SERIAL] >>> Nhan 'x': DANG NGAT ROUTER & VE LOCAL AP (kinh-ir / 192.168.4.1) <<<");
    } else if (c == 'r' || c == 'R') {
      lockLocalApOnly = false;
      pendingForceLocalAp = false;
      forceRouterRetry = true;
      triggerBuzzer(1);
      Serial.println("\n[SERIAL] >>> Nhan 'r': DANG THU NOI LAI ROUTER WIFI <<<");
    } else if (c == 'g' || c == 'G' || (c == '\n' && lastSerChar != 'x' && lastSerChar != 'X' && lastSerChar != 'r' && lastSerChar != 'R' && lastSerChar != 'g' && lastSerChar != 'G')) {
      printNetStatusToSerial("STATUS");
    } else if (enableDevSerial && c != '\r' && c != '\n') {
      executeDevSerialCommand(c);
    }
    if (c != '\r') lastSerChar = c;
  }

  if (isFatigueLocked) {
    if (!enableAutoLock) {
      releaseLocalFatigueLock();
    } else {
      unsigned long elapsed = millis() - fatigueLockStartTime;
      if (elapsed >= fatigueLockDurationMs) releaseLocalFatigueLock();
      else {
        static unsigned long lastFatigueTick = 0;
        if (millis() - lastFatigueTick > 1000) {
          lastFatigueTick = millis();
          unsigned long secLeft = (fatigueLockDurationMs - elapsed) / 1000;
          webSocket.broadcastTXT("FATIGUE_LOCK:" + String(secLeft) + "," + fatigueLockSource);
        }
      }
    }
  }

  unsigned long nowLoopMs = millis();
  unsigned long idleElapsedMs = nowLoopMs - lastActivityTime;

  if (!isSleeping) {
    if (idleElapsedMs >= autoSleepTimeoutMs) applyPowerStage(PWR_STAGE_SLEEP);
    else if (idleElapsedMs >= ECO_DOZE_TIMEOUT_MS && currentPwrStage == PWR_STAGE_ACTIVE) applyPowerStage(PWR_STAGE_DOZE);
  }

  static unsigned long lastSensorBroadcast = 0;
  unsigned long wsBroadcastInterval = isSleeping ? 3000UL : 1000UL;
  if (nowLoopMs - lastSensorBroadcast >= wsBroadcastInterval) {
    lastSensorBroadcast = nowLoopMs;
    updateStatusLed();
    readPowerMonitor();
    activeWsClientCount = webSocket.connectedClients();

    if (activeWsClientCount > 0) {
      if (!isSleeping) {
        char sensorData[64];
        snprintf(sensorData, sizeof(sensorData), "TGAM:%d,%d,%d,%d,%.1f,%.1f",
                 (int)signalQuality, (int)attention, (int)meditation, (int)cfiScore, sensorTempC, espCoreTempC);
        webSocket.broadcastTXT(sensorData);
      }
      char inaData[88];
      snprintf(inaData, sizeof(inaData), "INA:%.2f,%.1f,%.1f,%d,%d,%.0f,%u,%u",
               inaBusVoltage, inaCurrent_mA, inaPower_mW, batteryPercent, hasINA226 ? 1 : 0,
               batPinMv, (unsigned)batPowerMode, (unsigned)currentPwrStage);
      webSocket.broadcastTXT(inaData);
    }
  }

  unsigned long teleInterval = (currentPwrStage == PWR_STAGE_SLEEP) ? TELEMETRY_INTERVAL_SLEEP :
                               (currentPwrStage == PWR_STAGE_DOZE)  ? TELEMETRY_INTERVAL_DOZE  : TELEMETRY_INTERVAL_ACTIVE;
  if (nowLoopMs - lastTelemetrySyncTime >= teleInterval) {
    lastTelemetrySyncTime = nowLoopMs;
    syncTelemetryToCloud();
  }

  if (currentPwrStage == PWR_STAGE_SLEEP) vTaskDelay(pdMS_TO_TICKS(10));
  else if (currentPwrStage == PWR_STAGE_DOZE) vTaskDelay(pdMS_TO_TICKS(2));
  else vTaskDelay(pdMS_TO_TICKS(1));
}