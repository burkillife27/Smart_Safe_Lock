#include <Servo.h>
#include <SoftwareSerial.h>
#include <EEPROM.h>

// ======================================================
// ŞİFRE VE PİN TANIMLAMALARI
// ======================================================
const int EEPROM_MAGIC_ADDR = 0;
const byte EEPROM_MAGIC_VAL = 0xA5;
const int EEPROM_PWD_ADDR = 1; // 8 byte: 0 veya 1

// Varsayılan 8'li DIP Switch şifresi (web panelinden değiştirilebilir)
int password[8] = {1, 0, 0, 1, 0, 1, 0, 0};
// Pinler :        D5 D6 D7 D8 D9 D10 D11 D12
//                 OF ON ON OF ON OF  ON  ON

const int buttonPin = 2;       // Buton (INPUT_PULLUP, basılı = LOW)
const int greenLedPin = 3;     // Yeşil LED (Kasa açık)
const int redLedPin = 4;       // Kırmızı LED (Kasa kapalı / Hata / Bloklu)
const int servoPin = 13;       // Servo motor

// ESP32 UART bağlantı pinleri (SoftwareSerial: 9600 baud)
// NOT: Arduino (5V) ve ESP32 (3.3V) GND hatları mutlaka ortak bağlanmalıdır!
// ESP32 TX2 -> Arduino A0 (RX)                    [doğrudan]
// Arduino A1 (TX) -> [1kΩ/2kΩ bölücü] -> ESP32 RX2 [gerilim bölücü ile!]
const int espRxPin = A0;
const int espTxPin = A1;

SoftwareSerial espSerial(espRxPin, espTxPin);

// ======================================================
// DURUM DEĞİŞKENLERİ
// ======================================================
Servo motor;
bool doorOpen = false;
bool safeLockActive = false;
bool openedRemotely = false;
bool lastButtonState = HIGH;

String cmdBuffer = "";
unsigned long lastHeartbeatMs = 0;
const unsigned long HEARTBEAT_INTERVAL_MS = 2000;

void loadPasswordFromEEPROM() {
  if (EEPROM.read(EEPROM_MAGIC_ADDR) == EEPROM_MAGIC_VAL) {
    bool valid = true;
    int tmp[8];
    for (int i = 0; i < 8; i++) {
      byte v = EEPROM.read(EEPROM_PWD_ADDR + i);
      if (v != 0 && v != 1) {
        valid = false;
        break;
      }
      tmp[i] = v;
    }
    if (valid) {
      for (int i = 0; i < 8; i++) password[i] = tmp[i];
    }
  }
}

void savePasswordToEEPROM() {
  EEPROM.update(EEPROM_MAGIC_ADDR, EEPROM_MAGIC_VAL);
  for (int i = 0; i < 8; i++) {
    EEPROM.update(EEPROM_PWD_ADDR + i, (byte)password[i]);
  }
}

void moveServoTo(int angle) {
  // SoftwareSerial kesmeleri Servo PWM sinyalini bozup titreme yaptığı için
  // servo yalnızca hareket anında bağlanıp (attach) iş bitince ayrılır (detach).
  motor.attach(servoPin);
  motor.write(angle);
  delay(550);
  motor.detach();
}

void blinkLed(int pin, int times, int intervalMs) {
  for (int k = 0; k < times; k++) {
    digitalWrite(pin, HIGH);
    delay(intervalMs);
    digitalWrite(pin, LOW);
    delay(intervalMs);
  }
}

void updateLeds() {
  digitalWrite(greenLedPin, doorOpen ? HIGH : LOW);
  digitalWrite(redLedPin, doorOpen ? LOW : HIGH);
}

void sendState() {
  espSerial.print("STATE:");
  espSerial.print(doorOpen ? "1" : "0");
  espSerial.print(":");
  espSerial.println(safeLockActive ? "1" : "0");
}

void sendEvent(const char* result, bool pwdCorrect) {
  // Format: EVT:<OK|WRONG|BLOCKED|CLOSED>:<pwdCorrect 0/1>:<safeLock 0/1>
  espSerial.print("EVT:");
  espSerial.print(result);
  espSerial.print(":");
  espSerial.print(pwdCorrect ? "1" : "0");
  espSerial.print(":");
  espSerial.println(safeLockActive ? "1" : "0");
}

void setDoorState(bool open, bool allowOverride = false, bool forceMove = false) {
  // Güvenli Kilit aktifken manuel olarak kapı ASLA açılamaz
  if (safeLockActive && open && !allowOverride) {
    open = false;
  }
  bool changed = (open != doorOpen);
  doorOpen = open;
  if (!doorOpen) {
    openedRemotely = false;
  }
  if (changed || forceMove) {
    moveServoTo(doorOpen ? 180 : 0);
  }
  updateLeds();
}

bool checkPassword() {
  for (int i = 5; i <= 12; i++) {
    if (digitalRead(i) != password[i - 5]) {
      return false;
    }
  }
  return true;
}

void handleCommand(String cmd) {
  cmd.trim();
  if (cmd == "LOCK:1") {
    bool wasActive = safeLockActive;
    safeLockActive = true;
    // Yalnızca Güvenli Kilit yeni açıldığında (false -> true) kilitle;
    // periyodik LOCK:1 senkronları web'den açılan kapağı kapatmasın.
    if (!wasActive) {
      openedRemotely = false;
      if (doorOpen) {
        setDoorState(false);
      }
      sendState();
    }
  } else if (cmd == "LOCK:0") {
    bool changed = safeLockActive;
    safeLockActive = false;
    if (changed) sendState();
  } else if (cmd == "OPEN:1") {
    // Web panelinden doğru şifreyle uzaktan açma
    openedRemotely = true;
    digitalWrite(redLedPin, LOW);
    blinkLed(greenLedPin, 3, 50);
    setDoorState(true, true);
    sendState();
  } else if (cmd == "OPEN:0") {
    // Web panelinden uzaktan kilitleme
    openedRemotely = false;
    digitalWrite(greenLedPin, LOW);
    blinkLed(redLedPin, 2, 50);
    setDoorState(false);
    sendState();
  } else if (cmd.startsWith("PWD:") && cmd.length() == 12) {
    // Format: PWD:10010100
    String p = cmd.substring(4);
    bool valid = true;
    int tmp[8];
    for (int i = 0; i < 8; i++) {
      if (p[i] == '0') tmp[i] = 0;
      else if (p[i] == '1') tmp[i] = 1;
      else {
        valid = false;
        break;
      }
    }
    if (valid) {
      bool changed = false;
      for (int i = 0; i < 8; i++) {
        if (password[i] != tmp[i]) changed = true;
        password[i] = tmp[i];
      }
      if (changed) {
        savePasswordToEEPROM();
      }
      sendState();
    }
  } else if (cmd == "STATUS?") {
    sendState();
  }
}

void readEspCommands() {
  while (espSerial.available() > 0) {
    char c = (char)espSerial.read();
    if (c == '\n' || c == '\r') {
      if (cmdBuffer.length() > 0) {
        handleCommand(cmdBuffer);
        cmdBuffer = "";
      }
    } else if (cmdBuffer.length() < 32) {
      cmdBuffer += c;
    }
  }
}

void setup() {
  loadPasswordFromEEPROM();

  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(greenLedPin, OUTPUT);
  pinMode(redLedPin, OUTPUT);

  for (int i = 5; i <= 12; i++) { // DIP switch pinleri D5-D12
    pinMode(i, INPUT_PULLUP);
  }

  espSerial.begin(9600);

  // Başlangıç durumu: Kasa kilitli (servoyu bir kez kapat ve detach et)
  setDoorState(false, false, true);
  sendState();
}

void loop() {
  readEspCommands();

  // Güvenlik kilidi açıkken (web'den açılmadıysa) kapı açık kalamaz
  if (safeLockActive && doorOpen && !openedRemotely) {
    setDoorState(false);
    sendState();
  }

  bool buttonState = digitalRead(buttonPin);

  // Butona yeni basıldıysa (HIGH -> LOW geçişi)
  if (lastButtonState == HIGH && buttonState == LOW) {
    delay(30); // Basit debounce
    readEspCommands(); // Basma anında gelen komutları da yakala
    if (digitalRead(buttonPin) == LOW) {
      if (doorOpen) {
        // Kasa açıkken 2. kez butona basıldığında şifreye bakmadan kilitle
        digitalWrite(greenLedPin, LOW);
        blinkLed(redLedPin, 2, 50);
        setDoorState(false);
        sendEvent("CLOSED", false);
        sendState();
      } else {
        bool pwdOk = checkPassword();

        if (safeLockActive) {
          // Güvenli Kilit aktif: şifre doğru olsa bile manuel açılmaz
          digitalWrite(greenLedPin, LOW);
          blinkLed(redLedPin, 3, 60);
          setDoorState(false);
          sendEvent("BLOCKED", pwdOk);
          sendState();
        } else if (pwdOk) {
          // Şifre doğru ve güvenli kilit kapalı: kapıyı aç
          digitalWrite(redLedPin, LOW);
          blinkLed(greenLedPin, 3, 50);
          setDoorState(true);
          sendEvent("OK", true);
          sendState();
        } else {
          // Şifre yanlış: kapıyı kilitle
          digitalWrite(greenLedPin, LOW);
          blinkLed(redLedPin, 3, 50);
          setDoorState(false);
          sendEvent("WRONG", false);
          sendState();
        }
      }
    }
  }

  lastButtonState = buttonState;
  updateLeds();

  // ESP32'ye periyodik durum bildirimi (bağlantı doğrulama)
  unsigned long now = millis();
  if (now - lastHeartbeatMs >= HEARTBEAT_INTERVAL_MS) {
    lastHeartbeatMs = now;
    sendState();
  }
}
