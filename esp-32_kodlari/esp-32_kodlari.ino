#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "web_ui.h"
#include "pwa_assets.h"

// ======================================================
// KULLANICI AYARLARI (Ev Wi-Fi bilgilerinizi buraya yazın)
// ======================================================
const char* WIFI_SSID = "EV_WIFI_ADINIZ";
const char* WIFI_PASS = "EV_WIFI_SIFRENIZ";

// Ev Wi-Fi'ına bağlanamazsa açılacak yedek kurulum ağı (AP)
const char* AP_SSID = "Kasa-Kurulum";
const char* AP_PASS = "12345678";

// İsteğe bağlı web panel giriş şifresi (Boş bırakırsanız şifre sormaz)
// Dışarıdan erişim açacaksanız mutlaka güçlü bir şifre belirleyin!
const char* PANEL_PASSWORD = "";

// ======================================================
// PIN TANIMLAMALARI (30 pinli ESP32-WROOM-32 kart etiketleri)
// ======================================================
const int trigPin = 5;           // HC-SR04 Trig (D5)
const int echoPin = 18;          // HC-SR04 Echo (D18)

// Arduino UART bağlantısı (Serial2, 9600 baud)
// ESP32 TX2 -> Arduino A0 (RX)                    [doğrudan]
// Arduino A1 (TX) -> [1kΩ/2kΩ bölücü] -> ESP32 RX2 [gerilim bölücü ile!]
const int arduinoRx2Pin = 16;    // Kartta RX2
const int arduinoTx2Pin = 17;    // Kartta TX2

// OLED Ekran Ayarları
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
WebServer server(80);
Preferences prefs;

// ======================================================
// SİSTEM DURUM DEĞİŞKENLERİ
// ======================================================
bool oledReady = false;
int currentDistance = 0;
int thresholdCm = 50;
bool sensorEnabled = true; //Mesafe sensörü durumu
bool safeLockActive = false; //Güvenli kilit durumu
bool alarmActive = false; 
bool lastAlarmState = false;
bool doorOpen = false;
bool lastDoorOpen = false;
String oledCustomMsg = "";

// Arduino canlı bağlantı ve son şifre denemesi bilgileri
unsigned long lastArduinoMsgMs = 0;
const unsigned long ARDUINO_TIMEOUT_MS = 6000;
bool arduinoSafeLock = false;
String arduinoCmdBuffer = "";

// 8'li manuel DIP switch şifresi (NVS'de saklanır, /api/status'te gizli tutulur)
String dipPassword = "10010100";

String lastPwdResult = "none";   // "none", "ok", "wrong", "blocked"
bool lastPwdCorrect = false;
bool lastPwdSafeLock = false;
String lastPwdTime = "";

unsigned long lastSensorMs = 0;
const unsigned long SENSOR_INTERVAL_MS = 200;

unsigned long lastLockSyncMs = 0;
const unsigned long LOCK_SYNC_INTERVAL_MS = 1500;
unsigned long lastPwdSyncMs = 0;
const unsigned long PWD_SYNC_INTERVAL_MS = 5000;

// ======================================================
// OLAY KAYITLARI (LOG RING BUFFER)
// ======================================================
struct LogEntry {
  String timeStr;
  String level; // "info", "ok", "warn", "alarm"
  String msg;
};

const int MAX_LOGS = 20;
LogEntry logs[MAX_LOGS];
int logCount = 0;

String formatUptime() {
  unsigned long sec = millis() / 1000;
  unsigned long h = (sec / 3600) % 24;
  unsigned long m = (sec / 60) % 60;
  unsigned long s = sec % 60;
  char buf[12];
  snprintf(buf, sizeof(buf), "%02lu:%02lu:%02lu", h, m, s);
  return String(buf);
}

void addLog(const String& level, const String& msg) {
  for (int i = MAX_LOGS - 1; i > 0; i--) {
    logs[i] = logs[i - 1];
  }
  logs[0].timeStr = formatUptime();
  logs[0].level = level;
  logs[0].msg = msg;
  if (logCount < MAX_LOGS) logCount++;
}

String jsonEscape(const String& input) {
  String out;
  out.reserve(input.length() + 8);
  for (size_t i = 0; i < input.length(); i++) {
    char c = input[i];
    if (c == '\\') out += "\\\\";
    else if (c == '"') out += "\\\"";
    else if (c == '\n') out += " ";
    else if (c == '\r') continue;
    else out += c;
  }
  return out;
}

// Harici kütüphane gerektirmeyen basit JSON okuyucular
bool jsonHasKey(const String& body, const char* key) {
  String k = "\"" + String(key) + "\"";
  return body.indexOf(k) >= 0;
}

bool jsonGetBool(const String& body, const char* key, bool fallback) {
  String k = "\"" + String(key) + "\"";
  int idx = body.indexOf(k);
  if (idx < 0) return fallback;
  int colon = body.indexOf(':', idx + k.length());
  if (colon < 0) return fallback;
  String tail = body.substring(colon + 1);
  tail.trim();
  if (tail.startsWith("true")) return true;
  if (tail.startsWith("false")) return false;
  return fallback;
}

int jsonGetInt(const String& body, const char* key, int fallback) {
  String k = "\"" + String(key) + "\"";
  int idx = body.indexOf(k);
  if (idx < 0) return fallback;
  int colon = body.indexOf(':', idx + k.length());
  if (colon < 0) return fallback;
  String tail = body.substring(colon + 1);
  tail.trim();
  return tail.toInt();
}

String jsonGetString(const String& body, const char* key, const String& fallback) {
  String k = "\"" + String(key) + "\"";
  int idx = body.indexOf(k);
  if (idx < 0) return fallback;
  int colon = body.indexOf(':', idx + k.length());
  if (colon < 0) return fallback;
  int q1 = body.indexOf('"', colon + 1);
  if (q1 < 0) return fallback;
  String out = "";
  for (int i = q1 + 1; i < (int)body.length(); i++) {
    char c = body[i];
    if (c == '\\' && i + 1 < (int)body.length()) {
      out += body[i + 1];
      i++;
    } else if (c == '"') {
      break;
    } else {
      out += c;
    }
  }
  return out;
}

// Panel şifresi kontrolü
bool checkAuth() {
  if (strlen(PANEL_PASSWORD) == 0) return true;
  if (server.hasHeader("X-Auth-Token")) {
    if (server.header("X-Auth-Token") == String(PANEL_PASSWORD)) return true;
  }
  server.send(401, "application/json", "{\"error\":\"unauthorized\"}");
  return false;
}

// ======================================================
// ARDUINO UART HABERLEŞMESİ
// ======================================================
bool isArduinoLinked() {
  return lastArduinoMsgMs > 0 && (millis() - lastArduinoMsgMs <= ARDUINO_TIMEOUT_MS);
}

bool isValidDipPassword(const String& p) {
  if (p.length() != 8) return false;
  for (int i = 0; i < 8; i++) {
    if (p[i] != '0' && p[i] != '1') return false;
  }
  return true;
}

void sendLockToArduino() {
  Serial2.println(safeLockActive ? "LOCK:1" : "LOCK:0");
}

void sendPasswordToArduino() {
  Serial2.print("PWD:");
  Serial2.println(dipPassword);
}

void handleArduinoLine(String line) {
  line.trim();
  if (line.length() == 0) return;

  lastArduinoMsgMs = millis();

  if (line.startsWith("STATE:")) {
    // Format: STATE:<door 0/1>:<lock 0/1>
    int sep1 = line.indexOf(':');
    int sep2 = line.indexOf(':', sep1 + 1);
    if (sep2 > sep1) {
      bool newDoor = (line.substring(sep1 + 1, sep2) == "1");
      bool newLock = (line.substring(sep2 + 1) == "1");
      arduinoSafeLock = newLock;
      doorOpen = newDoor;
      if (doorOpen != lastDoorOpen) {
        addLog(doorOpen ? "warn" : "ok",
               doorOpen ? "Kasa kapagi acildi." : "Kasa kapagi kapandi.");
        lastDoorOpen = doorOpen;
      }
    }
  } else if (line.startsWith("EVT:")) {
    // Format: EVT:<OK|WRONG|BLOCKED>:<pwdCorrect 0/1>:<safeLock 0/1>
    int s1 = line.indexOf(':');
    int s2 = line.indexOf(':', s1 + 1);
    int s3 = line.indexOf(':', s2 + 1);
    if (s1 >= 0 && s2 > s1 && s3 > s2) {
      String code = line.substring(s1 + 1, s2);
      bool pwdOk = (line.substring(s2 + 1, s3) == "1");
      bool lockWasOn = (line.substring(s3 + 1) == "1");

      lastPwdCorrect = pwdOk;
      lastPwdSafeLock = lockWasOn;
      lastPwdTime = formatUptime();
      arduinoSafeLock = lockWasOn;

      if (code == "OK") {
        lastPwdResult = "ok";
        addLog("ok", "Sifre DOGRU girildi (Guvenli Kilit: KAPALI) - kasa acildi.");
      } else if (code == "WRONG") {
        lastPwdResult = "wrong";
        addLog("alarm", "Sifre YANLIS girildi (Guvenli Kilit: KAPALI) - kasa kilitli.");
      } else if (code == "BLOCKED") {
        lastPwdResult = "blocked";
        if (pwdOk) {
          addLog("warn", "Guvenli Kilit AKTIF - Sifre DOGRU girildi ama kasa acilmadi!");
        } else {
          addLog("warn", "Guvenli Kilit AKTIF - Sifre YANLIS girildi ve bloklandi!");
        }
      } else if (code == "CLOSED") {
        addLog("info", "Kasa buton ile kilitlendi.");
      }
    }
  }
}

void readArduinoSerial() {
  while (Serial2.available() > 0) {
    char c = (char)Serial2.read();
    if (c == '\n' || c == '\r') {
      if (arduinoCmdBuffer.length() > 0) {
        handleArduinoLine(arduinoCmdBuffer);
        arduinoCmdBuffer = "";
      }
    } else if (arduinoCmdBuffer.length() < 48) {
      arduinoCmdBuffer += c;
    }
  }
}

// ======================================================
// SENSÖR & OLED GÜNCELLEME
// ======================================================
int readDistanceCm() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) return 0;
  return (int)((duration * 0.0343) / 2.0);
}

void updateOLED() {
  if (!oledReady) return;

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  if (oledCustomMsg.length() > 0) {
    display.setCursor(0, 0);
    display.println("WEB MESAJI:");
    display.setCursor(0, 18);
    display.println(oledCustomMsg);
    display.setCursor(0, 52);
    display.print("Mesafe: ");
    display.print(currentDistance);
    display.print(" cm");
  } else if (!sensorEnabled) {
    display.setCursor(0, 6);
    display.println("Sensor Devre Disi");
    display.setCursor(0, 24);
    display.print("Guvenli Kilit: ");
    display.println(safeLockActive ? "ON" : "OFF");
    if (isArduinoLinked()) {
      display.setCursor(0, 42);
      display.print("Kapi: ");
      display.println(doorOpen ? "ACIK" : "KAPALI");
    }
  } else if (alarmActive) {
    display.setCursor(0, 6);
    display.println("Lutfen kasadan");
    display.println("uzaklasin!");
    display.setCursor(0, 32);
    display.print("Mesafe: ");
    display.print(currentDistance);
    display.println(" cm");
    if (safeLockActive) {
      display.setCursor(0, 50);
      display.println("[GUVENLI KILIT AKTIF]");
    } else if (isArduinoLinked() && doorOpen) {
      display.setCursor(0, 50);
      display.println("[KAPI ACIK!]");
    }
  } else {
    display.setCursor(0, 0);
    display.println(safeLockActive ? "Guvenli Kilit Aktif" : "Kasa Guvende");
    display.setCursor(0, 16);
    display.print("Mesafe: ");
    display.print(currentDistance);
    display.println(" cm");
    display.setCursor(0, 30);
    display.print("Esik: ");
    display.print(thresholdCm);
    display.println(" cm");
    if (isArduinoLinked()) {
      display.setCursor(0, 42);
      display.print("Kapi: ");
      display.println(doorOpen ? "ACIK" : "KAPALI");
    }
    display.setCursor(0, 54);
    display.print(WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString() : WiFi.softAPIP().toString());
  }

  display.display();
}

// ======================================================
// WEB API ENDPOINT'LERİ
// ======================================================
void handleRoot() {
  server.send_P(200, "text/html; charset=utf-8", INDEX_HTML);
}

void handleManifest() {
  server.sendHeader("Cache-Control", "public, max-age=86400");
  server.send_P(200, "application/manifest+json; charset=utf-8", MANIFEST_JSON);
}

void handleServiceWorker() {
  server.sendHeader("Service-Worker-Allowed", "/");
  server.sendHeader("Cache-Control", "no-cache");
  server.send_P(200, "application/javascript; charset=utf-8", SW_JS);
}

void handleIconSvg() {
  server.sendHeader("Cache-Control", "public, max-age=604800");
  server.send_P(200, "image/svg+xml", ICON_SVG);
}

void handleIcon192() {
  server.sendHeader("Cache-Control", "public, max-age=604800");
  server.send_P(200, "image/png", (const char*)ICON_192_PNG, ICON_192_PNG_LEN);
}

void handleIcon512() {
  server.sendHeader("Cache-Control", "public, max-age=604800");
  server.send_P(200, "image/png", (const char*)ICON_512_PNG, ICON_512_PNG_LEN);
}

void handleStatus() {
  if (!checkAuth()) return;

  String ipStr = (WiFi.status() == WL_CONNECTED)
                   ? WiFi.localIP().toString()
                   : WiFi.softAPIP().toString();
  int rssi = (WiFi.status() == WL_CONNECTED) ? WiFi.RSSI() : 0;

  String json = "{";
  json += "\"distance\":" + String(currentDistance) + ",";
  json += "\"threshold\":" + String(thresholdCm) + ",";
  json += "\"alarmActive\":" + String(alarmActive ? "true" : "false") + ",";
  json += "\"sensorEnabled\":" + String(sensorEnabled ? "true" : "false") + ",";
  json += "\"safeLock\":" + String(safeLockActive ? "true" : "false") + ",";
  json += "\"arduinoSafeLock\":" + String(arduinoSafeLock ? "true" : "false") + ",";
  json += "\"doorOpen\":" + String(doorOpen ? "true" : "false") + ",";
  json += "\"arduinoConnected\":" + String(isArduinoLinked() ? "true" : "false") + ",";
  json += "\"lastPwdResult\":\"" + lastPwdResult + "\",";
  json += "\"lastPwdCorrect\":" + String(lastPwdCorrect ? "true" : "false") + ",";
  json += "\"lastPwdSafeLock\":" + String(lastPwdSafeLock ? "true" : "false") + ",";
  json += "\"lastPwdTime\":\"" + lastPwdTime + "\",";
  json += "\"oledCustom\":\"" + jsonEscape(oledCustomMsg) + "\",";
  json += "\"wifiRssi\":" + String(rssi) + ",";
  json += "\"ip\":\"" + ipStr + "\",";
  json += "\"logs\":[";
  for (int i = 0; i < logCount; i++) {
    if (i > 0) json += ",";
    json += "{\"time\":\"" + logs[i].timeStr + "\",";
    json += "\"level\":\"" + logs[i].level + "\",";
    json += "\"msg\":\"" + jsonEscape(logs[i].msg) + "\"}";
  }
  json += "]}";

  server.send(200, "application/json", json);
}

void handleControl() {
  if (!checkAuth()) return;
  String body = server.arg("plain");

  if (jsonHasKey(body, "threshold")) {
    int val = jsonGetInt(body, "threshold", thresholdCm);
    val = constrain(val, 10, 200);
    if (val != thresholdCm) {
      thresholdCm = val;
      prefs.putInt("threshold", thresholdCm);
      addLog("info", "Alarm esigi " + String(thresholdCm) + " cm olarak guncellendi.");
    }
  }

  if (jsonHasKey(body, "safeLock")) {
    bool val = jsonGetBool(body, "safeLock", safeLockActive);
    if (val != safeLockActive) {
      safeLockActive = val;
      prefs.putBool("safeLock", safeLockActive);
      sendLockToArduino();
      addLog(safeLockActive ? "warn" : "ok",
             safeLockActive ? "Guvenli Kilit ACILDI (manuel sifre bloklandi)."
                            : "Guvenli Kilit kapatildi.");
      updateOLED();
    }
  }

  if (jsonHasKey(body, "sensorEnabled")) {
    bool val = jsonGetBool(body, "sensorEnabled", sensorEnabled);
    if (val != sensorEnabled) {
      sensorEnabled = val;
      if (!sensorEnabled) alarmActive = false;
      prefs.putBool("sensorOn", sensorEnabled);
      addLog("info", sensorEnabled ? "Sensor / alarm aktif edildi."
                                   : "Sensor / alarm devre disi birakildi.");
      updateOLED();
    }
  }

  server.send(200, "application/json", "{\"ok\":true}");
}

void handleOled() {
  if (!checkAuth()) return;
  String body = server.arg("plain");
  if (jsonHasKey(body, "message")) {
    String msg = jsonGetString(body, "message", "");
    msg.trim();
    if (msg.length() > 40) msg = msg.substring(0, 40);
    oledCustomMsg = msg;
    if (msg.length() > 0) {
      addLog("info", "OLED mesaji: \"" + msg + "\"");
    } else {
      addLog("info", "OLED ekrani otomatik moda dondu.");
    }
    updateOLED();
  }
  server.send(200, "application/json", "{\"ok\":true}");
}

void handleDoor() {
  if (!checkAuth()) return;
  String body = server.arg("plain");
  String action = jsonGetString(body, "action", "");

  if (action == "close") {
    Serial2.println("OPEN:0");
    addLog("info", "Web panelinden kasa kilitlendi.");
    server.send(200, "application/json", "{\"ok\":true}");
    return;
  }

  if (action == "open") {
    String entered = jsonGetString(body, "password", "");
    if (!isValidDipPassword(entered)) {
      server.send(400, "application/json", "{\"ok\":false,\"error\":\"invalid_password\"}");
      return;
    }

    lastPwdSafeLock = safeLockActive;
    lastPwdTime = formatUptime();

    if (entered == dipPassword) {
      lastPwdResult = "ok";
      lastPwdCorrect = true;
      Serial2.println("OPEN:1");
      addLog("ok", "Web panelinden DOGRU sifre ile kasa acildi.");
      server.send(200, "application/json", "{\"ok\":true}");
    } else {
      lastPwdResult = "wrong";
      lastPwdCorrect = false;
      addLog("alarm", "Web panelinden YANLIS sifre girildi!");
      server.send(403, "application/json", "{\"ok\":false,\"error\":\"wrong_password\"}");
    }
    return;
  }

  server.send(400, "application/json", "{\"ok\":false,\"error\":\"invalid_action\"}");
}

void handlePassword() {
  if (!checkAuth()) return;
  String body = server.arg("plain");
  String current = jsonGetString(body, "current", "");
  String next = jsonGetString(body, "next", "");

  if (current != dipPassword) {
    addLog("warn", "Sifre degistirme reddedildi: mevcut sifre yanlis.");
    server.send(403, "application/json", "{\"ok\":false,\"error\":\"wrong_password\"}");
    return;
  }

  if (!isValidDipPassword(next)) {
    server.send(400, "application/json", "{\"ok\":false,\"error\":\"invalid_password\"}");
    return;
  }

  dipPassword = next;
  prefs.putString("dipPwd", dipPassword);
  sendPasswordToArduino();
  addLog("info", "Manuel DIP sifre web panelinden guncellendi.");
  server.send(200, "application/json", "{\"ok\":true}");
}

void handleClearLogs() {
  if (!checkAuth()) return;
  logCount = 0;
  server.send(200, "application/json", "{\"ok\":true}");
}

// ======================================================
// WI-FI BAĞLANTISI (STA + Yedek AP)
// ======================================================
void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Wi-Fi baglaniliyor: ");
  Serial.println(WIFI_SSID);

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 12000) {
    delay(400);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Baglandi! Panel adresi: http://");
    Serial.println(WiFi.localIP());
    addLog("ok", "Ev Wi-Fi agina baglandi: " + WiFi.localIP().toString());
  } else {
    Serial.println("Ev Wi-Fi baglantisi kurulamadi, yedek AP aciliyor...");
    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_SSID, AP_PASS);
    Serial.print("AP Adi: ");
    Serial.println(AP_SSID);
    Serial.print("Panel adresi: http://");
    Serial.println(WiFi.softAPIP());
    addLog("warn", "Yedek AP acildi: http://" + WiFi.softAPIP().toString());
  }
}

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, arduinoRx2Pin, arduinoTx2Pin);

  // Kalıcı ayarları NVS'den yükle
  prefs.begin("kasa", false);
  thresholdCm = prefs.getInt("threshold", 50);
  safeLockActive = prefs.getBool("safeLock", false);
  sensorEnabled = prefs.getBool("sensorOn", true);
  String savedPwd = prefs.getString("dipPwd", "10010100");
  if (isValidDipPassword(savedPwd)) dipPassword = savedPwd;

  // Arduino ile ilk senkronizasyon
  sendLockToArduino();
  sendPasswordToArduino();
  Serial2.println("STATUS?");

  // OLED başlat
  Wire.begin(21, 22);
  if (display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    oledReady = true;
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 10);
    display.println("Sistem Hazir!");
    display.println("Wi-Fi baglaniyor...");
    display.display();
  } else {
    Serial.println(F("SSD1306 ekran bulunamadi! Web paneli calismaya devam edecek."));
  }

  connectWiFi();

  // Header toplama (auth için)
  const char* headerKeys[] = { "X-Auth-Token" };
  server.collectHeaders(headerKeys, 1);

  // Route tanımları
  server.on("/", HTTP_GET, handleRoot);
  server.on("/manifest.webmanifest", HTTP_GET, handleManifest);
  server.on("/sw.js", HTTP_GET, handleServiceWorker);
  server.on("/icon.svg", HTTP_GET, handleIconSvg);
  server.on("/icon-192.png", HTTP_GET, handleIcon192);
  server.on("/icon-512.png", HTTP_GET, handleIcon512);
  server.on("/api/status", HTTP_GET, handleStatus);
  server.on("/api/control", HTTP_POST, handleControl);
  server.on("/api/door", HTTP_POST, handleDoor);
  server.on("/api/password", HTTP_POST, handlePassword);
  server.on("/api/oled", HTTP_POST, handleOled);
  server.on("/api/logs/clear", HTTP_POST, handleClearLogs);
  server.onNotFound([]() {
    server.send(404, "text/plain", "Sayfa bulunamadi");
  });

  server.begin();
  Serial.println("HTTP web sunucusu baslatildi.");
  addLog("info", "Sistem baslatildi.");
}

void loop() {
  server.handleClient();
  readArduinoSerial();

  unsigned long now = millis();

  // Güvenli Kilit durumunu Arduino'ya periyodik senkronize et
  if (now - lastLockSyncMs >= LOCK_SYNC_INTERVAL_MS) {
    lastLockSyncMs = now;
    sendLockToArduino();
  }

  // DIP şifresini Arduino'ya periyodik senkronize et
  if (now - lastPwdSyncMs >= PWD_SYNC_INTERVAL_MS) {
    lastPwdSyncMs = now;
    sendPasswordToArduino();
  }

  if (now - lastSensorMs >= SENSOR_INTERVAL_MS) {
    lastSensorMs = now;

    if (sensorEnabled) {
      currentDistance = readDistanceCm();
      alarmActive = (currentDistance > 0 && currentDistance <= thresholdCm);

      if (alarmActive && !lastAlarmState) {
        addLog("alarm", "Yaklasma uyarisi! En yakin cisim: " + String(currentDistance) + " cm");
      }
      lastAlarmState = alarmActive;
    } else {
      currentDistance = 0;
      alarmActive = false;
      lastAlarmState = false;
    }

    updateOLED();
  }
}
