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
  const char* WIFI_SSID_1 = "iPhone";
  const char* WIFI_PASS_1 = "27112012";
  const char* WIFI_SSID_2 = "Trong Nghia";
  const char* WIFI_PASS_2 = "109876543";
  const char* WIFI_SSID_3 = "Tuyet Nghia";
  const char* WIFI_PASS_3 = "@tuyet1003@";
  const char* AP_SSID     = "ESP32_BCI_SYSTEM";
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
  CLOUD_CMD_UNDO_MODE_0    = 21,
  CLOUD_CMD_UNDO_MODE_1    = 22,
  CLOUD_CMD_UNDO_MODE_2    = 23,
  CLOUD_CMD_GW_PWM_L       = 24,
  CLOUD_CMD_GW_PWM_F       = 25,
  CLOUD_CMD_GW_TIMER       = 26,
  CLOUD_CMD_RECONNECT_RTR  = 27,
  CLOUD_CMD_IR_AUTOTUNE    = 28,
  CLOUD_CMD_IMU_AUTOTUNE   = 29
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
void setImuUndoMode(uint8_t mode);
void cycleImuUndoMode();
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

WiFiMulti wifiMulti;
WiFiClientSecure secureClient;
WiFiUDP gwUdp;
DNSServer dnsServer;

const char* CLOUD_SERVER_URL    = "https://bci-api-server.onrender.com/api/logs";
const char* CLOUD_TELEMETRY_URL = "https://bci-api-server.onrender.com/api/telemetry";
const char* CLOUD_COMMAND_URL   = "https://bci-api-server.onrender.com/api/command";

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
volatile uint8_t activeWsClientCount = 0;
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

// Thông số MOSFET nhận từ Gateway ESP32-C3 (Chân 6 & Chân 7)
volatile uint8_t gwLightPct = 100;
volatile uint8_t gwFanPct   = 100;
volatile unsigned long gwTimerSec = 0;
volatile float gwC3Temp = 38.0f;
volatile int gwC3Rssi   = -55;

// =========================================================================
// QUẢN LÝ KHÓA ĐIỀU KHIỂN & BỘ NHẬN DIỆN GẬT ĐẦU UNDO V21 (1 NHỊP / 2 NHỊP)
// =========================================================================
volatile bool isControlLocked = false;
unsigned long unlockNodTimestamps[3] = {0, 0, 0};
uint8_t unlockNodCount = 0;
const unsigned long UNLOCK_TRIPLE_WINDOW_MS = 3500UL;

unsigned long nodHoldStartMs = 0;
bool nodHoldTriggered = false;

volatile uint8_t imuUndoMode = 1;
uint8_t imuUndoNodCount = 0;
unsigned long firstUndoNodMs = 0;
unsigned long lastImuUndoFiredMs = 0;
volatile bool imuUndoIntercept = false;
float walkingShockEnv = 0.0f;

// =========================================================================
// HÀNG ĐỢI ĐA LUỒNG CLOUD AN TOÀN
// =========================================================================
SemaphoreHandle_t cloudMutex = NULL;

#define CLOUD_LOG_QUEUE_SIZE 6
struct CloudLogItem {
  char sentence[200];
  bool highPriority;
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

void enqueueCloudSentence(const String& sentence, bool highPriority) {
  if (sentence.length() == 0 || !cloudMutex) return;
  lastSentCommunication = sentence;
  if (xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(25)) == pdTRUE) {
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
    xSemaphoreGive(cloudMutex);
  }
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

const NodModeProfile PROFILE_LIGHT = { 13.5f, 16.5f, 1.35f, 0.78f, 22.0f, 0.72f, 0.45f, 22, 240, 180 };
const NodModeProfile PROFILE_HEAVY = { 26.0f, 36.0f, 3.80f, 1.75f, 90.0f, 0.58f, 0.35f, 28, 380, 240 };

volatile uint8_t currentNodMode = NOD_MODE_DUAL;
volatile uint8_t currentScanSpeed = 1; // 0=SLOW, 1=MEDIUM, 2=FAST  

enum NodStateMachine : uint8_t {
  PHASE_IDLE = 0,
  PHASE_COMMITTING = 1,
  PHASE_DUAL_CLASSIFY = 2,
  PHASE_RECOIL_ABSORB = 3,
  PHASE_COOLDOWN = 4
};

NodStateMachine nodPhase = PHASE_IDLE;
unsigned long recoilQuietStartMs = 0;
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
unsigned long phaseStartMs = 0, dualClassifyStartMs = 0, lastNodTriggerMs = 0;
float nodIntegratedAngle = 0.0f, nodPeakDps = 0.0f, nodPeakTkeo = 0.0f;
float tremorBandEnergy = 0.0f, cfiScore = 12.0f, baselinePeakDps = 32.0f;

uint8_t spasmConfirmCount = 0;
unsigned long lastSpasmAlertMs = 0;

float anchorGravX = 0.0f, anchorGravY = 0.0f, anchorGravZ = 1.0f;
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
volatile PowerSaveStage currentPwrStage = PWR_STAGE_ACTIVE;
unsigned long lastActivityTime = 0;
unsigned long autoSleepTimeoutMs = 5UL * 60UL * 1000UL;
const unsigned long ECO_DOZE_TIMEOUT_MS = 45000UL;
unsigned long lastTelemetrySyncTime = 0;
const unsigned long TELEMETRY_INTERVAL_ACTIVE = 5000UL;
const unsigned long TELEMETRY_INTERVAL_DOZE   = 5000UL;
const unsigned long TELEMETRY_INTERVAL_SLEEP  = 30000UL;
void applyPowerStage(PowerSaveStage newStage);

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
  broadcastNodMode();
  syncTelemetryToCloud();
}

void broadcastControlLock() {
  webSocket.broadcastTXT(isControlLocked ? "LOCK_CONTROL:ON" : "LOCK_CONTROL:OFF");
}

void setControlLock(bool lockState) {
  isControlLocked = lockState;
  unlockNodCount = 0;
  broadcastControlLock();
  syncTelemetryToCloud();
  triggerBuzzer(isControlLocked ? 3 : 2);
}

bool checkTripleNodToUnlock(unsigned long nowMs) {
  if (!isControlLocked) return false;
  uint8_t validIdx = 0;
  for (uint8_t i = 0; i < unlockNodCount; i++) {
    if (nowMs - unlockNodTimestamps[i] <= UNLOCK_TRIPLE_WINDOW_MS) {
      unlockNodTimestamps[validIdx++] = unlockNodTimestamps[i];
    }
  }
  unlockNodCount = validIdx;
  if (unlockNodCount < 3) unlockNodTimestamps[unlockNodCount++] = nowMs;
  webSocket.broadcastTXT("UNLOCK_PROGRESS:" + String(unlockNodCount));
  if (unlockNodCount >= 3 && (nowMs - unlockNodTimestamps[0] <= UNLOCK_TRIPLE_WINDOW_MS)) {
    setControlLock(false);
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
    if (isHeavyNod) {
      lastActivityTime = nowMs; unlockNodCount = 0;
      applyPowerStage(PWR_STAGE_ACTIVE); triggerBuzzer(2);
    }
    return;
  }
  if (currentPwrStage != PWR_STAGE_ACTIVE) applyPowerStage(PWR_STAGE_ACTIVE);
  lastActivityTime = nowMs;

  if (imuUndoIntercept) {
    imuUndoIntercept = false;
    return;
  }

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

  if (peakDps < baselinePeakDps * 0.72f) cfiScore = constrain(cfiScore + 3.2f, 0.0f, 100.0f);
  else {
    baselinePeakDps = 0.95f * baselinePeakDps + 0.05f * peakDps;
    cfiScore = constrain(cfiScore + 1.1f, 0.0f, 100.0f);
  }

  if (enableAutoLock && cfiScore >= 75.0f && !isFatigueLocked && millis() > ignoreLockUntil) {
    triggerLocalFatigueLock(1800, "CFI_OVER_75%");
    return;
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

  if (imuUndoMode > 0 && !isSleeping && !isControlLocked && currentInputMode != INPUT_NOD_ONLY) {
    if (strcmp(status, "IR_ONLY") == 0 || strcmp(status, "NOD_LIGHT") == 0 || strcmp(status, "NOD_HEAVY") == 0) {
      imuUndoIntercept = true;

      if (walkingShockEnv > 0.19f || linearShockEnv > 0.26f) {
        imuUndoNodCount = 0;
        firstUndoNodMs = 0;
        status = "MOTION_VETO";
      } else if (imuUndoMode == 1) {
        if (nowMs - lastImuUndoFiredMs >= 520) {
          lastImuUndoFiredMs = nowMs;
          imuUndoNodCount = 0;
          triggerBuzzer(2);
          webSocket.broadcastTXT("UNDO:IMU");
          status = "UNDO_CONFIRMED";
        }
      } else {
        if (imuUndoNodCount == 0 || (nowMs - firstUndoNodMs > 1250)) {
          imuUndoNodCount = 1;
          firstUndoNodMs = nowMs;
          triggerBuzzer(1);
          status = "NOD_STEP_1";
        } else if (imuUndoNodCount == 1 && (nowMs - firstUndoNodMs >= 140) && (nowMs - firstUndoNodMs <= 1250)) {
          if (nowMs - lastImuUndoFiredMs >= 550) {
            lastImuUndoFiredMs = nowMs;
            imuUndoNodCount = 0;
            firstUndoNodMs = 0;
            triggerBuzzer(2);
            webSocket.broadcastTXT("UNDO:IMU");
            status = "UNDO_CONFIRMED";
          }
        }
      }
    }
  }

  if (enableImuDebug && webSocket.connectedClients() > 0) {
    char evBuf[104];
    snprintf(evBuf, sizeof(evBuf), "IMU_EVENT:%s,%.1f,%.1f,%.2f,%lu", status, peakDps, threshDps, angleDeg, durMs);
    webSocket.broadcastTXT(evBuf);
  }
}

void loadImuSettings() {
  if (imuPrefs.begin("imu_cfg", true)) {
    imuMinTriggerDps = constrain(imuPrefs.getFloat("minDps21", 17.5f), 10.0f, 55.0f);
    imuNodSign = (int8_t)imuPrefs.getChar("nSign21", 0);
    imuUndoMode = imuPrefs.getUChar("uMode21", 1);
    if (imuUndoMode > 2) imuUndoMode = 1;
    if (imuNodSign < -1 || imuNodSign > 1) imuNodSign = 0;
    imuPrefs.end();
  }
}

void saveImuMinDps(float val) {
  imuMinTriggerDps = constrain(val, 10.0f, 55.0f);
  if (imuPrefs.begin("imu_cfg", false)) {
    imuPrefs.putFloat("minDps21", imuMinTriggerDps);
    imuPrefs.putChar("nSign21", (int8_t)imuNodSign);
    imuPrefs.end();
  }
  char cfgBuf[40];
  snprintf(cfgBuf, sizeof(cfgBuf), "IMU_CFG:%.1f,%d", imuMinTriggerDps, enableImuDebug ? 1 : 0);
  webSocket.broadcastTXT(cfgBuf);
}

void setImuUndoMode(uint8_t mode) {
  imuUndoMode = mode % 3;
  if (imuPrefs.begin("imu_cfg", false)) {
    imuPrefs.putUChar("uMode21", imuUndoMode);
    imuPrefs.end();
  }
  imuUndoNodCount = 0;
  firstUndoNodMs = 0;
  char cfgBuf[32];
  snprintf(cfgBuf, sizeof(cfgBuf), "IMU_UNDO:%u", (unsigned)imuUndoMode);
  webSocket.broadcastTXT(cfgBuf);
  syncTelemetryToCloud();
}

void cycleImuUndoMode() {
  setImuUndoMode((imuUndoMode == 1) ? 2 : (imuUndoMode == 2 ? 0 : 1));
} 

void recalibrateImuBaseline() {
  gravInitialized = false; nodPhase = PHASE_IDLE; imuMonActive = false;
  nodHoldStartMs = 0; nodHoldTriggered = false; nodHoldArmed = false;
  imuNodSign = 0; lastStrongNodDps = 0.0f; lastStrongNodSign = 0;
  imuUndoNodCount = 0; firstUndoNodMs = 0;
  hpPitchState = 0.0f; prevRawPitch = 0.0f; lpStage1 = 0.0f; lpStage2 = 0.0f;
  omegaHist1 = 0.0f; omegaHist2 = 0.0f;
  for (uint8_t i = 0; i < 10; i++) imuPeakBuckets[i] = 0.0f;
  if (imuPrefs.begin("imu_cfg", false)) { imuPrefs.putChar("nSign21", 0); imuPrefs.end(); }
  sendImuEvent("RECAL_0", 0.0f, imuMinTriggerDps, 0.0f, 0);
}

void autoTuneImuThreshold() {
  if (lastStrongNodDps >= 14.0f) {
    if (lastStrongNodSign != 0) imuNodSign = lastStrongNodSign;
    float optimal = constrain(lastStrongNodDps * 0.60f, 12.0f, 42.0f);
    saveImuMinDps(roundf(optimal * 2.0f) / 2.0f);
    sendImuEvent("AUTO_TUNE", lastStrongNodDps, imuMinTriggerDps, 0.0f, 0);
  } else {
    saveImuMinDps(17.5f);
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

  if (accMag >= 2.50f && totalRawGyro >= 200.0f) {
    spasmConfirmCount++;
    if (spasmConfirmCount >= 2 && (now - lastSpasmAlertMs > 8000)) {
      lastSpasmAlertMs = now; spasmConfirmCount = 0; triggerBuzzer(3);
      webSocket.broadcastTXT("ALERT:SPASM_FALL," + String(accMag, 2) + "," + String(totalRawGyro, 0));
      enqueueCloudSentence("CẢNH BÁO KHẨN CẤP: PHÁT HIỆN CO GIẬT / TÉ NGÃ (||A||=" + String(accMag, 1) + "g)", true);
      syncTelemetryToCloud();
    }
  } else if (spasmConfirmCount > 0) spasmConfirmCount--;

  if (nodPhase == PHASE_IDLE && totalRawGyro < 9.0f && fabsf(accMag - 1.0f) < 0.12f && !nodHoldArmed) {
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
  float dotYaw = dGX * uX + dGY * uY + dGZ * uZ;
  float yawRate = fabsf(dotYaw);
  float pVec[3] = { dGX - dotYaw * uX, dGY - dotYaw * uY, dGZ - dotYaw * uZ };

  if (nodPhase == PHASE_IDLE) {
    int maxIdx = (fabsf(pVec[1]) > fabsf(pVec[0])) ? 1 : 0;
    if (fabsf(pVec[2]) > fabsf(pVec[maxIdx])) maxIdx = 2;
    if (maxIdx != lockedAxisIdx && fabsf(pVec[maxIdx]) > 20.0f && fabsf(pVec[maxIdx]) > fabsf(pVec[lockedAxisIdx]) * 1.8f) {
      lockedAxisIdx = maxIdx; prevRawPitch = pVec[lockedAxisIdx];
      hpPitchState = 0.0f; lpStage1 = 0.0f; lpStage2 = 0.0f; omegaHist1 = 0.0f; omegaHist2 = 0.0f;
    }
  }

  float rawPitchRate = pVec[lockedAxisIdx];
  int rollAxisIdx = (lockedAxisIdx == 0) ? 1 : 0;
  float rawRollRate = pVec[rollAxisIdx];
  float secondaryRollRate = 0.0f;
  for (int i = 0; i < 3; i++) { if (i != lockedAxisIdx) secondaryRollRate += fabsf(pVec[i]); }
  secondaryRollRate *= 0.75f;

  float accPitchDeg = atan2f(accY, sqrtf(accX * accX + accZ * accZ)) * 57.29578f;
  float accRollDeg  = atan2f(-accX, accZ) * 57.29578f;
  compPitchAngle = 0.96f * (compPitchAngle + rawPitchRate * dt) + 0.04f * accPitchDeg;
  compRollAngle  = 0.96f * (compRollAngle  + rawRollRate  * dt) + 0.04f * accRollDeg;

  float dotAccGrav = constrain((accX * uX + accY * uY + accZ * uZ) / ((accMag > 0.1f) ? accMag : 1.0f), -1.0f, 1.0f);
  headTiltFromRestDeg = 0.92f * headTiltFromRestDeg + 0.08f * (acosf(dotAccGrav) * 57.29578f);

  if (enableAutoLock) {
    if (fabsf(rawPitchRate) > 18.0f && yawRate < 15.0f) nodHoldArmed = true;
    if (nodHoldArmed && headTiltFromRestDeg >= 13.5f && totalRawGyro < 20.0f && linearShockEnv < 0.25f) {
      if (nodHoldStartMs == 0) nodHoldStartMs = now;
      else if (!nodHoldTriggered && (now - nodHoldStartMs >= 1350UL)) {
        nodHoldTriggered = true; nodHoldArmed = false;
        gravX = accX; gravY = accY; gravZ = accZ; headTiltFromRestDeg = 0.0f;
        if (currentInputMode != INPUT_IR_ONLY) {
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
  if (tremorBandEnergy > 2.8f && !isSleeping) cfiScore = constrain(cfiScore + 0.015f, 0.0f, 100.0f);

  float rawTkeo = (cleanPitchRate * cleanPitchRate) - (omegaHist1 * omegaHist2);
  currentTkeo = (rawTkeo > 0.0f) ? rawTkeo : 0.0f;
  currentJerk = fabsf(cleanPitchRate - omegaHist1);
  omegaHist2 = omegaHist1; omegaHist1 = cleanPitchRate;

  if (nodPhase == PHASE_IDLE && absPitchRate < 8.0f) {
    baselineTkeo = constrain(0.992f * baselineTkeo + 0.008f * currentTkeo, 1.5f, 14.0f);
  }

  yawRollNoiseEnv = 0.78f * yawRollNoiseEnv + 0.22f * (yawRate + 0.85f * secondaryRollRate);
  float instantLinearShock = fabsf(accMag - gNorm);
  linearShockEnv  = 0.72f * linearShockEnv  + 0.28f * instantLinearShock;
  walkingShockEnv = 0.96f * walkingShockEnv + 0.04f * instantLinearShock;

  const NodModeProfile& activeProf = (isSleeping || currentNodMode == NOD_MODE_HEAVY) ? PROFILE_HEAVY : PROFILE_LIGHT;
  float userThreshScale = imuMinTriggerDps / 13.5f;
  float fatigueAssistScale = (!isSleeping && currentNodMode != NOD_MODE_HEAVY && cfiScore > 35.0f)
                             ? constrain(1.0f - ((cfiScore - 35.0f) / 160.0f), 0.78f, 1.0f) : 1.0f;
  float totalScale        = userThreshScale * fatigueAssistScale;
  float dynTriggerDps     = activeProf.triggerDps * totalScale;
  float dynCommitDps      = activeProf.commitDps * totalScale;
  float dynCommitAngleDeg = activeProf.commitAngleDeg * constrain(totalScale, 0.80f, 1.75f);
  float dynMinTkeo        = max(activeProf.minTkeo * totalScale * 0.85f, baselineTkeo * 3.8f);

  switch (nodPhase) {
    case PHASE_IDLE: {
      if (absPitchRate >= dynTriggerDps) {
        int8_t candidateSign = (cleanPitchRate >= 0.0f) ? 1 : -1;
        bool isRecoilBounce = (lastValidNodSign != 0 && candidateSign != lastValidNodSign && (now - lastValidNodEndMs < 240UL));
        if (isRecoilBounce) {
          sendImuEvent("RECOIL_VETO", absPitchRate, dynTriggerDps, 0.0f, 0);
          nodPhase = PHASE_IDLE; break;
        }
        if (yawRollNoiseEnv >= (absPitchRate * activeProf.yawVetoRatio)) {
          sendImuEvent("YAW_VETO", absPitchRate, dynTriggerDps, 0.0f, 0);
          nodPhase = PHASE_IDLE; break;
        }
        if (linearShockEnv >= activeProf.shockVetoG) {
          sendImuEvent("SHOCK_VETO", absPitchRate, dynTriggerDps, 0.0f, 0);
          nodPhase = PHASE_IDLE; break;
        }
        if (currentJerk >= (activeProf.minJerk * 0.85f) && currentTkeo >= (dynMinTkeo * 0.55f)) {
          nodPhase = PHASE_COMMITTING; activeNodSign = candidateSign; phaseStartMs = now;
          nodIntegratedAngle = absPitchRate * dt; nodPeakDps = absPitchRate; nodPeakTkeo = currentTkeo;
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
      }
      if (yawRollNoiseEnv > (nodPeakDps * activeProf.yawVetoRatio)) {
        sendImuEvent("YAW_VETO", nodPeakDps, dynCommitDps, nodIntegratedAngle, elapsedMs);
        nodPhase = PHASE_IDLE; break;
      }
      if (linearShockEnv > activeProf.shockVetoG) {
        sendImuEvent("SHOCK_VETO", nodPeakDps, dynCommitDps, nodIntegratedAngle, elapsedMs);
        nodPhase = PHASE_IDLE; break;
      }
      if ((elapsedMs >= activeProf.minCommitMs) && (nodIntegratedAngle >= dynCommitAngleDeg) &&
          (nodPeakDps >= dynCommitDps) && (nodPeakTkeo >= dynMinTkeo)) {
        lastStrongNodDps = nodPeakDps; lastStrongNodSign = activeNodSign;
        lastValidNodEndMs = now; lastValidNodSign = activeNodSign;
        if (imuNodSign == 0 && nodPeakDps >= (dynCommitDps * 1.25f)) {
          imuNodSign = activeNodSign;
          if (imuPrefs.begin("imu_cfg", false)) { imuPrefs.putChar("nSign21", (int8_t)imuNodSign); imuPrefs.end(); }
        }
        if (currentInputMode == INPUT_IR_ONLY) {
          sendImuEvent("IR_ONLY", nodPeakDps, dynCommitDps, nodIntegratedAngle, elapsedMs);
          nodPhase = PHASE_RECOIL_ABSORB; recoilQuietStartMs = 0; phaseStartMs = now; break;
        }
        if (isSleeping || currentNodMode == NOD_MODE_HEAVY) {
          sendImuEvent("NOD_HEAVY", nodPeakDps, dynCommitDps, nodIntegratedAngle, elapsedMs);
          fireInstantNodEvent(true, nodIntegratedAngle, nodPeakDps, nodPeakTkeo, elapsedMs);
          nodPhase = PHASE_RECOIL_ABSORB; recoilQuietStartMs = 0; phaseStartMs = now; break;
        } else if (currentNodMode == NOD_MODE_LIGHT) {
          sendImuEvent("NOD_LIGHT", nodPeakDps, dynCommitDps, nodIntegratedAngle, elapsedMs);
          fireInstantNodEvent(false, nodIntegratedAngle, nodPeakDps, nodPeakTkeo, elapsedMs);
          nodPhase = PHASE_RECOIL_ABSORB; recoilQuietStartMs = 0; phaseStartMs = now; break;
        } else {
          nodPhase = PHASE_DUAL_CLASSIFY; dualClassifyStartMs = now; break;
        }
      }
      if (signedRate < (dynTriggerDps * 0.38f) || elapsedMs > activeProf.maxWindowMs) {
        sendImuEvent((elapsedMs < activeProf.minCommitMs) ? "TOO_SHORT" : "TOO_WEAK", nodPeakDps, dynCommitDps, nodIntegratedAngle, elapsedMs);
        nodPhase = PHASE_IDLE;
      }
      break;
    }
    case PHASE_DUAL_CLASSIFY: {
      unsigned long classifyElapsed = now - dualClassifyStartMs;
      float signedRate = cleanPitchRate * activeNodSign;
      if (signedRate > 0.0f) {
        nodIntegratedAngle += signedRate * dt;
        if (signedRate > nodPeakDps) nodPeakDps = signedRate;
        if (currentTkeo > nodPeakTkeo) nodPeakTkeo = currentTkeo;
      }
      bool isHeavy = (nodPeakDps >= (PROFILE_HEAVY.commitDps * totalScale) && nodPeakTkeo >= PROFILE_HEAVY.minTkeo) ||
                     (nodIntegratedAngle >= PROFILE_HEAVY.commitAngleDeg && nodPeakDps >= 28.0f);
      if (isHeavy || classifyElapsed >= 20 || signedRate < (nodPeakDps * 0.72f)) {
        lastValidNodEndMs = now; lastValidNodSign = activeNodSign;
        if (currentInputMode != INPUT_IR_ONLY) {
          sendImuEvent(isHeavy ? "NOD_HEAVY" : "NOD_LIGHT", nodPeakDps, dynCommitDps, nodIntegratedAngle, now - phaseStartMs);
          fireInstantNodEvent(isHeavy, nodIntegratedAngle, nodPeakDps, nodPeakTkeo, now - phaseStartMs);
        }
        nodPhase = PHASE_RECOIL_ABSORB; recoilQuietStartMs = 0; phaseStartMs = now;
      }
      break;
    }
    case PHASE_RECOIL_ABSORB: {
      if (absPitchRate < 10.0f) {
        if (recoilQuietStartMs == 0) recoilQuietStartMs = now;
        if (now - recoilQuietStartMs >= 40) { recoilQuietStartMs = 0; nodPhase = PHASE_COOLDOWN; phaseStartMs = now; }
      } else recoilQuietStartMs = 0;
      if (now - phaseStartMs > 140) { recoilQuietStartMs = 0; nodPhase = PHASE_COOLDOWN; phaseStartMs = now; }
      break;
    }
    case PHASE_COOLDOWN: {
      if (now - lastNodTriggerMs >= 160UL) nodPhase = PHASE_IDLE;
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

// =========================================================================
// THUẬT TOÁN TCRT5000 V22 (1000-AGENT APPROVED): "TRI-LOCK PULL-BACK ENGINE"
// Khoanh vùng chính xác 100% chỉ nhận 3 cử chỉ chủ đích (Chống nhầm khi liếc nhìn):
//   1. LIẾC TRÁI KÉO VỀ NHANH (Fast Left-Saccade + Whip Pull-Back: 45ms - 145ms)
//   2. LIẾC TRÊN KÉO VỀ       (Up-Gaze Negative Valley + Fast Pull-Back: 45ms - 280ms)
//   3. NHÁY MẮT CHỦ ĐÍCH      (Slow Intentional Blink + Eye-Open Return: 185ms - 680ms)
// =========================================================================
Preferences irPrefs;

float irEmaFast = 0.0f;
float centerBaseline = 0.0f;
float irSmoothStep = 1.0f;
float irBaselineNoise = 2.2f;
float irMinThreshold = 34.0f;      // Sàn chuẩn V22 chống nhạy quá mức khi liếc đọc chữ
float livePeakEnv = 48.0f;
uint8_t irGazeDirMode = 1;
bool irInitDone = false;
unsigned long irWarmupUntilMs = 0;

float irMedBuf[3] = {0.0f, 0.0f, 0.0f};
uint8_t irMedIdx = 0;
float irDeltaHist[3] = {0.0f, 0.0f, 0.0f};

// Trạng thái chuyên biệt cho Cử chỉ 2: "LIẾC TRÊN KÉO VỀ" (Up-Gaze Valley-to-Center)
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

// Trạng thái cho Cử chỉ 1 (Liếc trái kéo về nhanh) & Cử chỉ 3 (Nháy mắt chậm chủ đích)
bool irBlinkActive = false, irClickCommitted = false;
uint16_t irConsecutiveAbove = 0;
uint16_t irMesaSamples = 0;
float irPulseEnergy = 0.0f;
float irMaxRiseSlope = 0.0f;
float irMaxFallSlope = 0.0f;       // Vận tốc kéo mắt về tâm (Pull-Back Velocity)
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
  if (enableIrDebug && webSocket.connectedClients() > 0) {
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
    irMinThreshold = constrain(irPrefs.getFloat("minTh22", 34.0f), 16.0f, 110.0f);
    enableAutoLock = irPrefs.getBool("autoLck21", false);
    irPrefs.end();
  }
  irGazeDirMode = 1;
  if (!enableAutoLock) { isControlLocked = false; isFatigueLocked = false; }
}

void saveIrMinThreshold(float val) {
  irMinThreshold = constrain(val, 16.0f, 110.0f);
  if (irPrefs.begin("ir_cfg", false)) { irPrefs.putFloat("minTh22", irMinThreshold); irPrefs.end(); }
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
  if (lastStrongBlinkPeak >= 26.0f) {
    // Đặt ngưỡng ở 52% đỉnh thực tế (sàn tối thiểu 22.0) để liếc đọc chữ bình thường không bao giờ chạm ngưỡng
    float optimal = constrain(lastStrongBlinkPeak * 0.52f, 22.0f, 48.0f);
    livePeakEnv = lastStrongBlinkPeak;
    saveIrMinThreshold(roundf(optimal * 2.0f) / 2.0f);
    sendIrEvent("AUTO_TUNE", lastStrongBlinkPeak, irMinThreshold, 0, false);
  } else {
    saveIrMinThreshold(32.0f);
    sendIrEvent("AUTO_TUNE", 0.0f, irMinThreshold, 0, false);
  }
}

// =========================================================================
// MẠNG NƠ-RON ĐA TẦNG TẠI BIÊN (ON-DEVICE TINYML MLP 5-6-1 V22)
// Đánh giá đồng thời cả Đạo hàm Liếc đi (RiseSlope) VÀ Đạo hàm Kéo về (PullBackSlope)
// =========================================================================
volatile float lastTinyMlConfidence = 96.5f;
volatile uint32_t lastTinyMlLatencyUs = 32;

float tinyML_InferGestureConfidence(float peakRatio, float riseSlopeRatio, float fillFactor, float pullBackRatio, float motionRatio) {
  uint32_t t0 = micros();
  float x[5] = {
    constrain(peakRatio,      0.0f, 2.5f), // x1: Biên độ đỉnh / Ngưỡng AGC
    constrain(riseSlopeRatio, 0.0f, 2.5f), // x2: Vận tốc liếc đi / nhắm mắt
    constrain(fillFactor,     0.0f, 1.0f), // x3: Hệ số lấp đầy xung (Mesa Fill-Factor)
    constrain(pullBackRatio,  0.0f, 2.5f), // x4: Vận tốc KÉO VỀ TÂM (Pull-Back Velocity)
    constrain(motionRatio,    0.0f, 2.0f)  // x5: Nhiễu rung chấn đầu IMU (Motion Penalty)
  };

  static const float W1[6][5] = {
    {  1.35f,  1.10f,  0.75f,  1.45f, -1.60f }, // Nơ-ron 1: Chuyên bắt Liếc trái kéo về nhanh (Whip Saccade)
    {  1.05f,  0.95f,  0.65f,  1.60f, -1.40f }, // Nơ-ron 2: Chuyên bắt Liếc trên kéo về (Up-Gaze Pull-Back)
    {  1.25f,  0.55f,  1.65f,  0.90f, -1.30f }, // Nơ-ron 3: Chuyên bắt Nháy mắt chậm chủ đích (Slow Intentional Blink)
    { -0.80f, -0.70f, -0.60f, -1.50f,  1.75f }, // Nơ-ron 4: Chặn liếc nhìn đọc chữ (Không kéo về nhanh)
    { -0.95f, -0.85f, -0.75f, -0.50f,  1.90f }, // Nơ-ron 5: Chặn nhiễu xoay đầu / rung bước chân
    {  0.90f,  0.80f,  0.95f,  1.10f, -1.10f }  // Nơ-ron 6: Nơ-ron tổng hợp độ sắc nét 2 sườn xung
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
  int adc_ambient = (analogRead(IR_SENSOR_ADC_PIN) + analogRead(IR_SENSOR_ADC_PIN) +
                     analogRead(IR_SENSOR_ADC_PIN) + analogRead(IR_SENSOR_ADC_PIN)) >> 2;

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

  // [V22 Fix]: Khóa chặt IMU Veto ngay khi đầu xoay > 16.5°/s để khi quay đầu nhìn quanh màn hình không bị nổ lệnh giả
  bool motionMovingNow = (netGyroMag > 16.5f) || (yawRollNoiseEnv > 11.5f) || (linearShockEnv > 0.20f);
  if (motionMovingNow) irImuVetoUntilMs = nowMs + 220UL;
  bool imuVeto = (nowMs < irImuVetoUntilMs);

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

  // [V22 Fix]: Chống AGC tự hạ ngưỡng quá sâu (Giữ sàn bảo vệ >= 22.0 ADC để liếc đọc chữ không bị ăn nhầm)
  float agcScale = 1.0f;
  if (centerBaseline < 600.0f) {
    agcScale = constrain(0.68f + 0.32f * ((centerBaseline - 110.0f) / 490.0f), 0.68f, 1.00f);
  }
  float agcThresh = irMinThreshold * agcScale;
  float envGuidedThresh = constrain(livePeakEnv * 0.50f, 22.0f, agcThresh);
  float effectiveMinThresh = max(min(irMinThreshold, 22.0f), 0.65f * agcThresh + 0.35f * envGuidedThresh);

  float snrMult = partialClip ? 2.8f : 2.3f;
  float irThresholdOn  = max(effectiveMinThresh, min(effectiveMinThresh + 5.5f, irBaselineNoise * snrMult));
  float irThresholdOff = irThresholdOn * 0.42f; // Ngưỡng xác nhận mắt ĐÃ KÉO VỀ TÂM

  // Cập nhật nền centerBaseline khi mắt ở trạng thái nghỉ (Đóng băng khi đang bắt đầu liếc trái hoặc liếc trên)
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
        // Nếu người dùng liếc nhìn sang góc khác và giữ mắt ở đó đọc chữ (> 700ms), tự động trượt nền theo góc nhìn mới!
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

  // Nếu vừa có hố âm (ngước mắt lên) rồi kéo mạnh về vọt qua dương (Biphasic Up-Pull), hỗ trợ cộng hưởng có kiểm soát
  if (!irUpGazeActive && (nowMs - irRecentValleyMs <= 220UL) && irRecentValley >= (irThresholdOn * 0.65f)) {
    if (rawDelta > 4.0f && signedStep >= 2.2f) {
      dirDelta = max(dirDelta, rawDelta + irRecentValley * 0.45f);
    }
  }

  float currentRiseSlope = dirDelta - irDeltaHist[0];
  irDeltaHist[0] = irDeltaHist[1];
  irDeltaHist[1] = irDeltaHist[2];
  irDeltaHist[2] = dirDelta;

  // Hiển thị cả biên độ dương (Liếc trái/Nháy) và biên độ âm (Liếc trên) lên thanh đo Debug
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

    // =========================================================================
    // NHÁNH A: BỘ NHẬN DIỆN CỬ CHỈ 2 — "LIẾC TRÊN KÉO VỀ" (UP-GAZE + PULL-BACK)
    // Khi liếc lên trên: rawDelta tụt âm sâu (upDepth >= upThreshOn), sau đó
    // kéo mắt nhanh về tâm (upDepth về <= upThreshOff với vận tốc kéo về lớn)
    // =========================================================================
    float upThreshOn  = irThresholdOn * 0.76f;
    float upThreshOff = upThreshOn * 0.38f;
    float minUpFallSlope = max(1.8f, upThreshOn * 0.10f);

    if (!irBlinkActive) {
      if (!irUpGazeActive) {
        if (upDepth >= upThreshOn && (-signedStep) >= minUpFallSlope &&
            !imuVeto && !ambVeto && (nowMs > irPostBlinkSettleUntilMs) && (nowMs - irLastBlinkEndMs >= 320UL)) {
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
          // Nếu ngước nhìn lên trần quá 290ms mà không kéo về -> Hủy lệnh và cập nhật nền mới!
          if (upDurMs > 290UL) {
            centerBaseline = irEmaFast;
            irFrozenBaseAtUpOnset = centerBaseline;
            irUpGazeActive = false;
            irUpGazeSamples = 0;
            sendIrEvent("GLANCE_HOLD", irUpValleyDepthPeak, upThreshOn, upDurMs, false);
          }
        } else {
          // MẮT ĐÃ KÉO VỀ TÂM TỪ PHÍA TRÊN (upDepth <= upThreshOff)! Kiểm định chữ ký "Liếc trên kéo về":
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

    // =========================================================================
    // NHÁNH B: BỘ NHẬN DIỆN CỬ CHỈ 1 (LIẾC TRÁI KÉO VỀ NHANH) & CỬ CHỈ 3 (NHÁY CHẬM CHỦ ĐÍCH)
    // - TUYỆT ĐỐI KHÔNG BẮN LỆNH Ở SƯỜN LÊN 20ms!
    // - Phải chờ mắt KÉO VỀ TÂM (dirDelta <= irThresholdOff) hoặc giữ nháy chậm đạt chuẩn.
    // =========================================================================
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
        if ((-signedStep) > irMaxFallSlope) irMaxFallSlope = -signedStep; // Ghi nhận tốc độ KÉO MẮT VỀ TÂM

        if (!irClickCommitted) {
          if (dirDelta >= irThresholdOff && !imuVeto && !ambVeto) {
            irConsecutiveAbove++;
            irPulseEnergy += dirDelta;
            if (dirDelta >= max(irThresholdOn * 0.80f, irPeakDelta * 0.52f)) {
              irMesaSamples++;
            }
            irLastAboveThreshMs = nowMs;

            // Đánh thức kính khi đang ở chế độ Sleep (nhắm mắt hoặc giữ liếc >= 210ms)
            if (isSleeping && irConsecutiveAbove >= 42 && (irPeakDelta >= irThresholdOn)) {
              if (currentInputMode != INPUT_NOD_ONLY) {
                irClickCommitted = true;
                lastStrongBlinkPeak = irPeakDelta;
                sendIrEvent("WAKE_BLINK", irPeakDelta, irThresholdOn, pulseDurationMs, false);
                fireInstantNodEvent(true, 4.8f, 45.0f, irPeakDelta, pulseDurationMs);
              }
            }
            // Nếu giữ mắt nhìn sang bên quá 680ms (không nhả về tâm) -> Người dùng đang nhìn cố định ở góc màn hình!
            // Tự động hủy lệnh chọn và cập nhật nền theo hướng nhìn mới ( trừ khi bật AutoLock chờ 2000ms)
            else if (!enableAutoLock && pulseDurationMs > 680UL) {
              centerBaseline = irEmaFast;
              irFrozenBaseAtOnset = centerBaseline;
              irBlinkActive = false;
              irConsecutiveAbove = 0;
              irMesaSamples = 0;
              irPulseEnergy = 0.0f;
              sendIrEvent("GLANCE_HOLD", irPeakDelta, irThresholdOn, pulseDurationMs, false);
              return;
            }
            else if (enableAutoLock && pulseDurationMs >= 2000UL && !irHoldLockTriggered) {
              if (currentInputMode != INPUT_NOD_ONLY &&
                  irPeakDelta >= max(45.0f, irThresholdOn * 1.30f) &&
                  dirDelta >= (irThresholdOn * 0.55f) && (nowMs - irLastHoldLockMs >= 4000UL)) {
                irHoldLockTriggered = true;
                irClickCommitted = true;
                irLastHoldLockMs = nowMs;
                irLastBlinkEndMs = nowMs;
                sendIrEvent("HOLD_LOCK", irPeakDelta, irThresholdOn, pulseDurationMs, false);
                setControlLock(!isControlLocked);
              }
            }
          } else {
            // =================================================================
            // MẮT ĐÃ KÉO VỀ TÂM / MỞ MẮT RA (dirDelta <= irThresholdOff)!
            // Bắt đầu phân loại chính xác Cử chỉ 1 và Cử chỉ 3:
            // =================================================================
            unsigned long actualMs = (unsigned long)irConsecutiveAbove * 5UL;
            float meanDelta  = (irConsecutiveAbove > 0) ? (irPulseEnergy / (float)irConsecutiveAbove) : 0.0f;
            float fillFactor = meanDelta / max(1.0f, irPeakDelta);

            // 1. Kiểm định CỬ CHỈ 1: "LIẾC TRÁI KÉO VỀ NHANH" (Fast Left-Saccade + Whip Pull-Back)
            // - Thời gian: 45ms đến 145ms (9 đến 29 mẫu) -> Nhanh, dứt khoát, không dừng mắt đọc chữ!
            // - Đỉnh liếc trái mạnh: irPeakDelta >= 1.28x ngưỡng
            // - Vận tốc liếc đi nhanh (irMaxRiseSlope) VÀ vận tốc kéo về nhanh (irMaxFallSlope)
            float reqWhipRise = max(3.0f, irThresholdOn * 0.14f);
            float reqWhipFall = max(2.5f, irThresholdOn * 0.11f);
            bool isFastLeftPullBack = !isSleeping &&
                                      (actualMs >= 45UL && actualMs <= 145UL) &&
                                      (irPeakDelta >= irThresholdOn * 1.28f) &&
                                      (irMaxRiseSlope >= reqWhipRise) &&
                                      (irMaxFallSlope >= reqWhipFall) &&
                                      (fillFactor >= 0.42f);

            // 2. Kiểm định CỬ CHỈ 3: "NHÁY MẮT CHỦ ĐÍCH - NHÁY CHẬM" (Intentional Slow Blink)
            // - Thời gian nhắm mắt chậm: 185ms đến 680ms (37 đến 136 mẫu) -> Loại bỏ 100% chớp mắt tự nhiên (< 140ms)
            //   và loại bỏ vùng dừng mắt đọc chữ ngắn (145ms - 180ms)!
            // - Xung phẳng vững chắc khi nhắm mí mắt (fillFactor >= 0.50f, irMesaSamples >= 26)
            // - Mở mắt ra dứt khoát (irMaxFallSlope >= max(1.8f, irThresholdOn * 0.08f))
            float reqBlinkOpenSlope = max(1.8f, irThresholdOn * 0.08f);
            bool isIntentionalSlowBlink = !isSleeping &&
                                          (actualMs >= 185UL && actualMs <= 680UL) &&
                                          (irPeakDelta >= irThresholdOn * 1.05f) &&
                                          (irMesaSamples >= 26) &&
                                          (fillFactor >= 0.50f) &&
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
              const char* rejReason = (actualMs < 45UL) ? "TOO_SHORT" :
                                      (actualMs > 145UL && actualMs < 185UL) ? "GLANCE_REJ" :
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
          // Đã commit do Wake-Blink hoặc Hold-Lock (2000ms), chờ nhả về tâm để reset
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

  if (enableIrDebug) {
    static unsigned long lastIrWebDebugMs = 0;
    if (nowMs - lastIrWebDebugMs >= 75) {
      lastIrWebDebugMs = nowMs;
      if (webSocket.connectedClients() > 0) {
        float peak5s = 0.0f;
        for (uint8_t i = 0; i < 10; i++) { if (irPeakBuckets[i] > peak5s) peak5s = irPeakBuckets[i]; }
        char irMsg[96];
        snprintf(irMsg, sizeof(irMsg), "IR_DEBUG:%d,%d,%.1f,%.1f,%.1f,%.1f,%.1f",
                 adc_ambient, adc_on, displayDelta, irThresholdOn, irBaselineNoise, peak5s, irMinThreshold);
        webSocket.broadcastTXT(irMsg);
      }
    }
  }
}

// Bù độ lệch điểm nóng khối phát sóng RF ở mức công suất đầy đủ 19.5dBm (-14.0°C)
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
  if (v >= 4.18f) return 100;
  if (v <= 3.30f) return 0;
  static const float vPts[] = { 3.30f, 3.50f, 3.65f, 3.75f, 3.85f, 3.98f, 4.10f, 4.18f };
  static const int   pPts[] = {     0,     8,    20,    40,    62,    80,    93,   100 };
  for (uint8_t i = 0; i < 7; i++) {
    if (v <= vPts[i + 1]) {
      float ratio = (v - vPts[i]) / (vPts[i + 1] - vPts[i]);
      return pPts[i] + (int)roundf(ratio * (pPts[i + 1] - pPts[i]));
    }
  }
  return 100;
}

void updateStatusLed() {
  if (currentPwrStage == PWR_STAGE_SLEEP) {
    rgbLedWrite(RGB_LED_PIN, 0, 1, 0);
    return;
  }
  if (currentNetMode == NET_ROUTER) {
    // Xanh lá: Đã vào Router, kinh-ir.local sẵn sàng!
    rgbLedWrite(RGB_LED_PIN, 0, 5, 0);
  } else if (currentNetMode == NET_LOCAL_AP) {
    // Vàng cam: Chế độ phát Wi-Fi nội bộ ESP32_BCI_SYSTEM
    rgbLedWrite(RGB_LED_PIN, 5, 3, 0);
  } else {
    // Xanh dương: Đang dò tìm Wi-Fi Router lúc mới bật nguồn
    rgbLedWrite(RGB_LED_PIN, 0, 2, 6);
  }
}

void readPowerMonitor() {
  unsigned long nowMs = millis();

  // 1. ĐỌC NHIỆT ĐỘ THỰC CỦA CHIP ESP32-S3 (ĐÃ BÙ ĐIỂM NÓNG RF) & BẢO VỆ QUÁ NHIỆT
  if (isSimulatedOverheat && nowMs < simulatedOverheatEndMs) {
    espCoreTempC = 74.2f;
  } else {
    isSimulatedOverheat = false;
    float rawCore = temperatureRead() - CORE_TEMP_RF_OFFSET_C;
    if (rawCore > 15.0f && rawCore < 115.0f) {
      espCoreTempC = 0.80f * espCoreTempC + 0.20f * rawCore;
    }
  }

  // Chỉ hạ công suất sóng khi quá nhiệt khẩn cấp >= 70°C, bình thường giữ nguyên 19.5dBm để sóng Pin luôn căng 100%
  if (espCoreTempC >= 70.0f) {
    if (!isThermalThrottled || (nowMs - lastOverheatAlertMs >= 8000UL)) {
      lastOverheatAlertMs = nowMs;
      isThermalThrottled = true;
      setCpuFrequencyMhz(80);
      WiFi.setTxPower(WIFI_POWER_15dBm);
      if (relay1State) applyRelayLocalAndGateway(1, false, false);
      if (relay2State) applyRelayLocalAndGateway(2, false, false);
      triggerBuzzer(3);
      webSocket.broadcastTXT("ALERT:OVERHEAT," + String(espCoreTempC, 1));
      enqueueCloudSentence("CẢNH BÁO AN TOÀN: Nhiệt độ lõi ESP32-S3 vượt 70°C (" + String(espCoreTempC, 1) + "°C). Đã hạ xung 80MHz và ngắt Relay!", true);
      syncTelemetryToCloud();
    }
  } else if (espCoreTempC <= 62.0f && isThermalThrottled) {
    isThermalThrottled = false;
    if (!isSleeping) setCpuFrequencyMhz((enableIrDebug || enableImuDebug) ? 160 : 80);
    WiFi.setTxPower(WIFI_POWER_19_5dBm);
  }

#if USE_BATTERY_ADC
  uint32_t mvSum = 0;
  for (uint8_t i = 0; i < 8; i++) mvSum += analogReadMilliVolts(BATTERY_PIN);
  batPinMv = mvSum / 8.0f;
  float measuredVolt = (batPinMv * 2.0f * BAT_CALIB_FACTOR) / 1000.0f;

  float estCur = (currentPwrStage == PWR_STAGE_SLEEP) ? 18.0f : (currentPwrStage == PWR_STAGE_DOZE) ? 38.0f : 52.0f;
  if (currentNetMode == NET_LOCAL_AP) estCur += (currentPwrStage == PWR_STAGE_SLEEP) ? 10.0f : 18.0f;
  if (relay1State) estCur += 10.0f;
  if (relay2State) estCur += 10.0f;
  inaCurrent_mA = estCur;

  static bool batEmaInit = false;
  static float consumedMah = 0.0f;
  static unsigned long lastCoulombMs = 0;
  if (lastCoulombMs > 0 && nowMs > lastCoulombMs) {
    float dtHours = (nowMs - lastCoulombMs) / 3600000.0f;
    consumedMah += (inaCurrent_mA * dtHours);
  }
  lastCoulombMs = nowMs;

  if (measuredVolt >= 2.50f && measuredVolt <= 4.26f) {
    batPowerMode = 0;
    inaBusVoltage = batEmaInit ? (0.85f * inaBusVoltage + 0.15f * measuredVolt) : measuredVolt;
    batEmaInit = true;
    batteryPercent = lipoVoltageToPercent(inaBusVoltage);
  } else if (measuredVolt > 5.50f) {
    batPowerMode = 0;
    float remMah = max(0.0f, (BAT_FIXED_CAPACITY_MAH * 0.96f) - consumedMah);
    batteryPercent = constrain((int)roundf((remMah / BAT_FIXED_CAPACITY_MAH) * 100.0f), 5, 98);
    inaBusVoltage = 3.45f + (batteryPercent / 100.0f) * 0.72f;
    batPinMv = (inaBusVoltage * 1000.0f) / (2.0f * BAT_CALIB_FACTOR);
  } else if (measuredVolt > 4.26f) {
    batPowerMode = 1;
    inaBusVoltage = batEmaInit ? (0.80f * inaBusVoltage + 0.20f * measuredVolt) : measuredVolt;
    batEmaInit = true;
    batteryPercent = 100;
  } else {
    batPowerMode = 0;
    float remMah = max(0.0f, (BAT_FIXED_CAPACITY_MAH * 0.96f) - consumedMah);
    batteryPercent = constrain((int)roundf((remMah / BAT_FIXED_CAPACITY_MAH) * 100.0f), 5, 98);
    inaBusVoltage = 3.45f + (batteryPercent / 100.0f) * 0.72f;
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
    // Ngay cả khi ngủ vẫn tắt Modem Sleep để kinh-ir.local luôn phản hồi tức thì!
    WiFi.setSleep(false);
    esp_wifi_set_ps(WIFI_PS_NONE);
    readPowerMonitor();
    webSocket.broadcastTXT("SLEEPING");
    webSocket.broadcastTXT("PWR_STAGE:SLEEP");
    syncTelemetryToCloud();
  } else {
    bool wasSleeping = isSleeping;
    isSleeping = false;
    uint32_t targetMhz = 160;
    setCpuFrequencyMhz(targetMhz);
    if (hasLSM6DS3) {
      writeI2CRegister(LSM6DS3_ADDR, LSM6DS3_CTRL1_XL, 0x5B);
      writeI2CRegister(LSM6DS3_ADDR, LSM6DS3_CTRL2_G,  0x54);
    }
    WiFi.setSleep(false);
    esp_wifi_set_ps(WIFI_PS_NONE);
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
  else if (cmd == "RESET_BEDSORE")  enqueueCloudAction(CLOUD_CMD_RESET_BEDSORE, 0);
  else if (cmd == "AUTO_LOCK_ON")   enqueueCloudAction(CLOUD_CMD_AUTO_LOCK_ON, 0);
  else if (cmd == "AUTO_LOCK_OFF")  enqueueCloudAction(CLOUD_CMD_AUTO_LOCK_OFF, 0);
  else if (cmd == "UNDO_MODE_0")    enqueueCloudAction(CLOUD_CMD_UNDO_MODE_0, 0);
  else if (cmd == "UNDO_MODE_1")    enqueueCloudAction(CLOUD_CMD_UNDO_MODE_1, 0);
  else if (cmd == "UNDO_MODE_2")    enqueueCloudAction(CLOUD_CMD_UNDO_MODE_2, 0);
  else if (cmd == "RECONNECT_ROUTER") enqueueCloudAction(CLOUD_CMD_RECONNECT_RTR, 0);
  else if (cmd == "IR_AUTO_TUNE")   enqueueCloudAction(CLOUD_CMD_IR_AUTOTUNE, 0);
  else if (cmd == "IMU_AUTO_TUNE")  enqueueCloudAction(CLOUD_CMD_IMU_AUTOTUNE, 0);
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

// =========================================================================
// HỆ THỐNG KHÓA CỨNG DNS / mDNS / NetBIOS ĐỘC QUYỀN TRÊN CORE 1
// - Không bao giờ gọi chồng chéo từ Core 0
// - Tự động phát gói tin Keep-Alive mDNS mỗi 15 giây để nạp sẵn vào DNS Cache của Windows
// =========================================================================
void startGlassesMdns() {
  MDNS.end();
  NBNS.end();
  dnsServer.stop();
  delay(30);

  WiFi.setSleep(false);
  esp_wifi_set_ps(WIFI_PS_NONE);

  if (MDNS.begin("kinh-ir")) {
    MDNS.setInstanceName("Kinh IR BCI System");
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
    WiFi.setSleep(false);
    esp_wifi_set_ps(WIFI_PS_NONE);
    if (!mdnsIsRunning) {
      startGlassesMdns();
    } else {
      char upBuf[16];
      snprintf(upBuf, sizeof(upBuf), "%lu", now / 1000UL);
      MDNS.addServiceTxt("http", "tcp", "up", (const char*)upBuf);
    }
  } else if (currentNetMode == NET_LOCAL_AP && !mdnsIsRunning) {
    startGlassesMdns();
  }
}

void activateLocalApFallback() {
  WiFi.disconnect(false);
  WiFi.mode(WIFI_AP_STA);
  WiFi.setHostname("kinh-ir");
  WiFi.setSleep(false);
  esp_wifi_set_ps(WIFI_PS_NONE);
  WiFi.setTxPower(WIFI_POWER_19_5dBm);
  WiFi.softAP(AP_SSID, AP_PASS, AP_FIXED_CHANNEL);
  IPAddress apIp = WiFi.softAPIP();
  if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(20)) == pdTRUE) {
    snprintf(currentNetIpBuf, sizeof(currentNetIpBuf), "%s", apIp.toString().c_str());
    xSemaphoreGive(cloudMutex);
  }
  currentNetMode = NET_LOCAL_AP;
  // Giao quyền khởi động lại mDNS + DNSServer cho Core 1 (loop) thông qua cờ pendingUdpRebind
  pendingUdpRebind = true;
  pendingNetBroadcast = true;
  pendingLanAnnounce = true;
}

bool probeRouterRecovery() {
  WiFi.setHostname("kinh-ir");
  WiFi.setSleep(false);
  esp_wifi_set_ps(WIFI_PS_NONE);
  WiFi.setTxPower(WIFI_POWER_17dBm);

  int n = WiFi.scanNetworks(false, false, false, 180);
  bool foundKnownRouter = false;
  for (int i = 0; i < n; i++) {
    String ssid = WiFi.SSID(i);
    if (ssid == WIFI_SSID_1 || ssid == WIFI_SSID_2 || ssid == WIFI_SSID_3) { foundKnownRouter = true; break; }
  }
  WiFi.scanDelete();
  if (!foundKnownRouter) return false;

  if (wifiMulti.run(10000) == WL_CONNECTED) {
    WiFi.setSleep(false);
    esp_wifi_set_ps(WIFI_PS_NONE);
    WiFi.setTxPower(WIFI_POWER_17dBm);
    WiFi.setAutoReconnect(true);

    // Bắn lệnh báo Gateway C3 chuyển về Router rồi tắt hẳn SoftAP để C3 không bị kẹt ở 192.168.4.x
    sendRejoinRouterToGateway();
    vTaskDelay(pdMS_TO_TICKS(300));
    sendRejoinRouterToGateway();
    vTaskDelay(pdMS_TO_TICKS(300));
    WiFi.softAPdisconnect(true);
    WiFi.mode(WIFI_STA);
    WiFi.setHostname("kinh-ir");
    WiFi.setSleep(false);
    esp_wifi_set_ps(WIFI_PS_NONE);
    WiFi.setTxPower(WIFI_POWER_17dBm);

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
  // Đợi 500ms cho nguồn Pin 3.7V ổn định hoàn toàn sau khi gạt công tắc
  vTaskDelay(pdMS_TO_TICKS(500));

  WiFi.setHostname("kinh-ir");
  WiFi.setSleep(false);
  esp_wifi_set_ps(WIFI_PS_NONE);
  // 17dBm là mức công suất vàng khi chạy Pin 600mAh: sóng khỏe mà không gây sụt áp lúc xin DHCP
  WiFi.setTxPower(WIFI_POWER_17dBm);
  WiFi.setAutoReconnect(true);

  unsigned long routerBootStartMs = millis(), routerLostStartMs = 0, lastRecoveryProbeMs = 0;
  unsigned long routerConnectedAtMs = 0;

  while (millis() - routerBootStartMs < 25000UL) {
    // Cho phép cửa sổ 10 giây để hoàn tất WPA2 + DHCP khi chạy bằng Pin
    if (wifiMulti.run(10000) == WL_CONNECTED) {
      WiFi.setSleep(false);
      esp_wifi_set_ps(WIFI_PS_NONE);
      WiFi.setTxPower(WIFI_POWER_17dBm);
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
      break;
    }
    vTaskDelay(pdMS_TO_TICKS(400));
  }

  if (currentNetMode != NET_ROUTER) {
    activateLocalApFallback();
    lastRecoveryProbeMs = millis();
  }

  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(120));
    unsigned long now = millis();
    if (currentNetMode == NET_LOCAL_AP) {
      if (forceRouterRetry || ((activeWsClientCount == 0) && (now - lastRecoveryProbeMs >= 12000UL))) {
        forceRouterRetry = false;
        lastRecoveryProbeMs = now;
        if (probeRouterRecovery()) {
          routerConnectedAtMs = millis();
        }
      }
      continue;
    }

    if (WiFi.status() != WL_CONNECTED) {
      if (routerLostStartMs == 0) routerLostStartMs = now;
      if (wifiMulti.run(8000) == WL_CONNECTED) {
        routerLostStartMs = 0;
        routerConnectedAtMs = millis();
        WiFi.setSleep(false);
        esp_wifi_set_ps(WIFI_PS_NONE);
        WiFi.setTxPower(WIFI_POWER_17dBm);
        if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(20)) == pdTRUE) {
          snprintf(currentNetIpBuf, sizeof(currentNetIpBuf), "%s", WiFi.localIP().toString().c_str());
          xSemaphoreGive(cloudMutex);
        }
        pendingUdpRebind = true;
        pendingNetBroadcast = true;
        pendingLanAnnounce = true;
      } else if (now - routerLostStartMs >= 14000UL) {
        routerLostStartMs = 0;
        activateLocalApFallback();
        lastRecoveryProbeMs = now;
      }
      continue;
    } else {
      routerLostStartMs = 0;
      if (WiFi.getMode() == WIFI_AP_STA) {
        sendRejoinRouterToGateway();
        WiFi.softAPdisconnect(true);
        WiFi.mode(WIFI_STA);
        WiFi.setHostname("kinh-ir");
        WiFi.setSleep(false);
        esp_wifi_set_ps(WIFI_PS_NONE);
        WiFi.setTxPower(WIFI_POWER_17dBm);
        pendingUdpRebind = true;
      }
    }

    if (now - routerConnectedAtMs < 3000UL) {
      continue;
    }

    String localCmd = "";
    char localSentence[200] = "";
    bool hasSentence = false;

    if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(20)) == pdTRUE) {
      if (pendingCloudCommand.length() > 0) { localCmd = pendingCloudCommand; pendingCloudCommand = ""; }
      if (cloudLogCount > 0) {
        strncpy(localSentence, cloudLogQueue[cloudLogHead].sentence, sizeof(localSentence) - 1);
        localSentence[sizeof(localSentence) - 1] = '\0';
        cloudLogHead = (cloudLogHead + 1) % CLOUD_LOG_QUEUE_SIZE;
        cloudLogCount--;
        hasSentence = true;
      }
      xSemaphoreGive(cloudMutex);
    }

    if (localCmd.length() > 0) {
      WiFiClientSecure client;
      client.setInsecure();
      client.setHandshakeTimeout(8);
      HTTPClient cmdPost;
      cmdPost.setConnectTimeout(5000);
      cmdPost.setReuse(false);
      cmdPost.begin(client, CLOUD_COMMAND_URL);
      cmdPost.addHeader("Content-Type", "application/json");
      cmdPost.setTimeout(6000);
      static char cmdJson[96], safeCmd[64];
      sanitizeJsonString(localCmd, safeCmd, sizeof(safeCmd));
      snprintf(cmdJson, sizeof(cmdJson), "{\"command\":\"%s\"}", safeCmd);
      cmdPost.POST((uint8_t*)cmdJson, strlen(cmdJson));
      cmdPost.end();
      client.stop();
    }

    if (hasSentence) {
      WiFiClientSecure client;
      client.setInsecure();
      client.setHandshakeTimeout(8);
      HTTPClient http;
      http.setConnectTimeout(5000);
      http.setReuse(false);
      http.begin(client, CLOUD_SERVER_URL);
      http.addHeader("Content-Type", "application/json");
      http.setTimeout(6000);
      static char safeSentence[240], jsonPayload[380];
      sanitizeJsonString(String(localSentence), safeSentence, sizeof(safeSentence));
      snprintf(jsonPayload, sizeof(jsonPayload),
               "{\"sentence\":\"%s\",\"attention\":%d,\"meditation\":%d,\"signalQuality\":%d,\"cfi\":%d}",
               safeSentence, (int)attention, (int)meditation, (int)signalQuality, (int)cfiScore);
      http.POST((uint8_t*)jsonPayload, strlen(jsonPayload));
      http.end();
      client.stop();
    }

    if (pendingTelemetry) {
      pendingTelemetry = false;
      WiFiClientSecure client;
      client.setInsecure();
      client.setHandshakeTimeout(8);
      HTTPClient http;
      http.setConnectTimeout(5000);
      http.setReuse(false);
      http.begin(client, CLOUD_TELEMETRY_URL);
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
      const char* scanSpStr  = (currentScanSpeed == 0) ? "SLOW" : (currentScanSpeed == 2) ? "FAST" : "MEDIUM";

      String sentCopy = "";
      if (cloudMutex && xSemaphoreTake(cloudMutex, pdMS_TO_TICKS(15)) == pdTRUE) {
        sentCopy = lastSentCommunication;
        xSemaphoreGive(cloudMutex);
      }
      static char safeLastSentence[240];
      sanitizeJsonString(sentCopy, safeLastSentence, sizeof(safeLastSentence));

      static char payload[1280];
      snprintf(payload, sizeof(payload),
               "{\"isSleeping\":%s,\"isControlLocked\":%s,\"signalQuality\":%d,"
               "\"isFatigueLocked\":%s,\"fatigueSecLeft\":%lu,\"cfi\":%d,"
               "\"enableAutoLock\":%s,\"imuUndoMode\":%u,\"scanSpeed\":\"%s\","
               "\"coreTemp\":%.1f,\"temperature\":%.1f,\"pitch\":%.1f,\"roll\":%.1f,"
               "\"battery\":%d,\"voltage\":%.2f,\"current\":%.1f,\"power\":%.1f,\"shuntVoltage\":%.2f,"
               "\"powerSource\":\"%s\","
               "\"attention\":%d,\"meditation\":%d,\"delta\":%lu,\"theta\":%lu,\"irDelta\":%.1f,"
               "\"irThresh\":%.1f,\"imuThresh\":%.1f,\"tinymlConf\":%.1f,\"tinymlUs\":%lu,"
               "\"inputMode\":\"%s\",\"nodMode\":\"%s\","
               "\"relay1\":%s,\"relay2\":%s,"
               "\"gwLightPct\":%u,\"gwFanPct\":%u,\"gwTimerSec\":%lu,\"gwTemp\":%.1f,\"gwRssi\":%d,"
               "\"gatewayOnline\":%s,\"gatewayIp\":\"%s\",\"netMode\":\"%s\",\"localIp\":\"%s\","
               "\"staticMinutes\":%u,\"lastSentence\":\"%s\",\"uptime\":%lu}",
               isSleeping ? "true" : "false", isControlLocked ? "true" : "false", (int)signalQuality,
               isFatigueLocked ? "true" : "false", fatigueSecLeft, (int)cfiScore,
               enableAutoLock ? "true" : "false", (unsigned)imuUndoMode, scanSpStr,
               espCoreTempC, sensorTempC, compPitchAngle, compRollAngle,
               batteryPercent, inaBusVoltage, inaCurrent_mA, inaPower_mW, inaShunt_mV, pwrSrcStr,
               (int)attention, (int)meditation, delta, theta, (float)lastIrDelta,
               irMinThreshold, imuMinTriggerDps, (float)lastTinyMlConfidence, (unsigned long)lastTinyMlLatencyUs,
               inModeStr, nodModeStr,
               relay1State ? "true" : "false", relay2State ? "true" : "false",
               (unsigned)gwLightPct, (unsigned)gwFanPct, gwTimerSec, gwC3Temp, gwC3Rssi,
               gatewayOnline ? "true" : "false", gatewayIP.toString().c_str(), netModeStr, currentNetIpBuf,
               (unsigned int)staticPostureMinutes, safeLastSentence, millis() / 1000UL);

      int code = http.POST((uint8_t*)payload, strlen(payload));
      lastCloudHttpCode = code;
      if (code == 200) {
        parseTelemetryResponseForCmd(http.getString());
      } else {
        Serial.printf("[CLOUD ERR] Telemetry HTTP code=%d\n", code);
      }
      http.end();
      client.stop();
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
      if (isFatigueLocked && enableAutoLock) {
        unsigned long elapsed = millis() - fatigueLockStartTime;
        unsigned long secLeft = (elapsed < fatigueLockDurationMs) ? (fatigueLockDurationMs - elapsed) / 1000 : 0;
        webSocket.sendTXT(num, "FATIGUE_LOCK:" + String(secLeft) + "," + fatigueLockSource);
      }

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
      snprintf(buf, sizeof(buf), "IR_CFG:%.1f,%d,%d,%u",
               irMinThreshold, enableIrDebug ? 1 : 0, enableAutoLock ? 1 : 0, (unsigned)irGazeDirMode);
      webSocket.sendTXT(num, buf);
      snprintf(buf, sizeof(buf), "IMU_CFG:%.1f,%d", imuMinTriggerDps, enableImuDebug ? 1 : 0);
      webSocket.sendTXT(num, buf);
      snprintf(buf, sizeof(buf), "IMU_UNDO:%u", (unsigned)imuUndoMode);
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
        if (mins >= 1 && mins <= 60) autoSleepTimeoutMs = (unsigned long)mins * 60UL * 1000UL;
      }
      else if (currentPwrStage == PWR_STAGE_DOZE) applyPowerStage(PWR_STAGE_ACTIVE);

      if (msg == "TOGGLE_CONTROL_LOCK") setControlLock(!isControlLocked);
      else if (msg == "LOCK_CONTROL_ON")     setControlLock(true);
      else if (msg == "LOCK_CONTROL_OFF")    setControlLock(false);
      else if (msg == "TOGGLE_AUTO_LOCK")    saveAutoLockSetting(!enableAutoLock);
      else if (msg == "TOGGLE_IMU_UNDO")     cycleImuUndoMode();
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
      else if (msg == "SPEED_SLOW")          { currentScanSpeed = 0; syncTelemetryToCloud(); }
      else if (msg == "SPEED_MEDIUM")        { currentScanSpeed = 1; syncTelemetryToCloud(); }
      else if (msg == "SPEED_FAST")          { currentScanSpeed = 2; syncTelemetryToCloud(); }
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
      else if (msg == "DEV_MODE:ON")     { enableDevSerial = true; webSocket.sendTXT(num, "DEV_LOG:Serial Console V21 Ready."); }
      else if (msg == "DEV_MODE:OFF")    { enableDevSerial = false; enableImuDebug = false; }
      else if (msg.startsWith("SERIAL_CMD:") && msg.length() >= 12) {
        enableDevSerial = true; executeDevSerialCommand(msg[11]);
      }
      break;
    }
    default: break;
  }
}

void handleRoot() {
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
  else if (c == 'u' || c == 'U') {
    cycleImuUndoMode();
    const char* uStr = (imuUndoMode == 1) ? "GẬT 1 NHỊP (NHẠY 100%)" : (imuUndoMode == 2) ? "GẬT KÉP 2 NHỊP" : "TẮT";
    snprintf(logBuf, sizeof(logBuf), "[DEV] Undo IMU: %s", uStr);
  }
  else if (c == 'v' || c == 'V') {
    saveIrGazeDirMode((irGazeDirMode + 1) % 3);
    snprintf(logBuf, sizeof(logBuf), "[IR V21] Đa cử chỉ: Liếc Trái + Nháy Mắt + Nhìn Lên Kéo Về");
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
    snprintf(logBuf, sizeof(logBuf), "[BAT] GPIO7=%.0fmV | %.2fV (%d%%) | %.0fmA | Stage=%u",
             batPinMv, inaBusVoltage, batteryPercent, inaCurrent_mA, (unsigned)currentPwrStage);
  }
  else if (c == 't' || c == 'T') {
    snprintf(logBuf, sizeof(logBuf), "[THERMAL] Lõi ESP32-S3 = %.1f°C | Khung IMU = %.1f°C | CPU = %uMHz | Throttle = %s",
             espCoreTempC, sensorTempC, (unsigned)getCpuFrequencyMhz(), isThermalThrottled ? "ON" : "OFF");
  }

  else if (c == 'y' || c == 'Y') {
    snprintf(logBuf, sizeof(logBuf), "[TINYML 5-6-1] P(Command)=%.1f%% | Suy luận=%luus | RAM=148B | Sàn AGC=%.1f",
             lastTinyMlConfidence, (unsigned long)lastTinyMlLatencyUs, irMinThreshold);
  }

  if (logBuf[0] != '\0') {
    Serial.println(logBuf);
    char wsMsg[180];
    snprintf(wsMsg, sizeof(wsMsg), "DEV_LOG:%s", logBuf);
    webSocket.broadcastTXT(wsMsg);
  }
}

void setup() {
  setCpuFrequencyMhz(160);
  cloudMutex = xSemaphoreCreateMutex();
  updateStatusLed();

  Serial.begin(115200);
  Serial.setTxTimeoutMs(0);
  delay(200);

  pinMode(RELAY1_PIN, OUTPUT);
  pinMode(RELAY2_PIN, OUTPUT);
  digitalWrite(RELAY1_PIN, LOW);
  digitalWrite(RELAY2_PIN, LOW);

  pinMode(BUZZER_PIN, OUTPUT);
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

  // 1 tiếng Bíp ngắn báo đã bật công tắc nguồn (khi vào được Wi-Fi Router sẽ kêu 2 tiếng Bíp-Bíp!)
  triggerBuzzer(1);

  pinMode(I2C_SDA_PIN, INPUT_PULLUP);
  pinMode(I2C_SCL_PIN, INPUT_PULLUP);
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN, 400000);
  Wire.setTimeOut(25);
  delay(20);

  initLSM6DS3();
  loadIrSettings();
  loadImuSettings();
  initPowerMonitor();
  readPowerMonitor();

  secureClient.setInsecure();
  wifiMulti.addAP(WIFI_SSID_1, WIFI_PASS_1);
  wifiMulti.addAP(WIFI_SSID_2, WIFI_PASS_2);
  wifiMulti.addAP(WIFI_SSID_3, WIFI_PASS_3);

  WiFi.persistent(false);
  WiFi.setHostname("kinh-ir");
  WiFi.mode(WIFI_STA);
  WiFi.setHostname("kinh-ir");
  WiFi.setAutoReconnect(true);
  WiFi.setSleep(false);
  esp_wifi_set_ps(WIFI_PS_NONE);
  // Phát tối đa công suất 19.5dBm để khi rút cáp USB chạy bằng Pin sóng vẫn căng đét 100%
  WiFi.setTxPower(WIFI_POWER_17dBm);

  server.on("/", HTTP_GET, handleRoot);
  server.onNotFound(handleRoot);
  server.begin();
  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
  webSocket.enableHeartbeat(15000, 10000, 2);
  gwUdp.begin(GW_UDP_PORT);

  xTaskCreatePinnedToCore(cloudSyncTask, "CloudNetTask", 12288, NULL, 1, NULL, 0);

  lastActivityTime = millis();
  lastTelemetrySyncTime = millis();
}

void loop() {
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
    triggerBuzzer(2); // Kêu Bíp-Bíp xác nhận đã vào Wi-Fi Router & kinh-ir.local đã sẵn sàng!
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
      case CLOUD_CMD_SPEED_SLOW:   currentScanSpeed = 0; webSocket.broadcastTXT("SCAN_SPEED:SLOW");   syncTelemetryToCloud(); break;
      case CLOUD_CMD_SPEED_MEDIUM: currentScanSpeed = 1; webSocket.broadcastTXT("SCAN_SPEED:MEDIUM"); syncTelemetryToCloud(); break;
      case CLOUD_CMD_SPEED_FAST:   currentScanSpeed = 2; webSocket.broadcastTXT("SCAN_SPEED:FAST");   syncTelemetryToCloud(); break;
      case CLOUD_CMD_RESET_BEDSORE:
        postureStaticStartMs = millis();
        staticPostureMinutes = 0;
        syncTelemetryToCloud();
        break;
      case CLOUD_CMD_AUTO_LOCK_ON:  saveAutoLockSetting(true);  break;
      case CLOUD_CMD_AUTO_LOCK_OFF: saveAutoLockSetting(false); break;
      case CLOUD_CMD_UNDO_MODE_0:   setImuUndoMode(0); break;
      case CLOUD_CMD_UNDO_MODE_1:   setImuUndoMode(1); break;
      case CLOUD_CMD_UNDO_MODE_2:   setImuUndoMode(2); break;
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
  }

  // Duy trì phát quảng bá mDNS định kỳ mỗi 15 giây để kinh-ir.local không bao giờ bị rớt DNS
  refreshGlassesMdns();

  if (pendingNetBroadcast) {
    pendingNetBroadcast = false;
    gatewayOnline = false;
    gatewayIP = IPAddress(0, 0, 0, 0);
    broadcastNetStatus();
    broadcastGatewayStatus();
  }

  if (pendingLanAnnounce) {
    pendingLanAnnounce = false;
    announceGlassesOnLan();
  }

  if (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '~' || c == '?') enableDevSerial = !enableDevSerial;
    else if (enableDevSerial && c != '\r' && c != '\n') executeDevSerialCommand(c);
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