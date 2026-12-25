# Smart Safe Lock — Akıllı Şifreli Kasa (Arduino + ESP32)

Arduino ve ESP32'nin UART (`9600 baud`) üzerinden haberleştiği; 8'li DIP Switch şifre kontrolü, servo motor kilidi, HC-SR04 ultrasonik mesafe alarmı, SSD1306 OLED ekran ve mobil uyumlu **Web / PWA kontrol paneli** içeren akıllı şifreli kasa projesi.

## Devre Şeması

![Şifreli Kasa Devre Şeması](docs/devre_semasi.svg)

> [!IMPORTANT]
> Arduino (`5V`) ve ESP32 (`3.3V`) farklı lojik seviyelerde çalışır. Arduino `A1` pininden ESP32 `RX2` pinine giden hatta mutlaka **1kΩ + 2kΩ gerilim bölücü** kullanın ve iki kartın **GND** pinlerini ortak bağlayın.
> Detaylı pin tablosu ve test adımları için: [BAGLANTI_REHBERI.md](BAGLANTI_REHBERI.md)

## Özellikler

- **8'li DIP Switch Şifre Sistemi (Arduino):** Varsayılan şifre `{1, 0, 0, 1, 0, 1, 0, 0}` (`EEPROM` üzerinde kalıcı olarak saklanır ve web panelinden değiştirilebilir).
- **Servo Kilit Kontrolü & LED Durumları:** Doğru şifrede servo `180°` açılır (yeşil LED), kapalı/hatalı/bloklu durumda `0°` kilitli kalır (kırmızı LED). Kasa açıkken butona tekrar basıldığında doğrudan kilitlenir.
- **Canlı UART Haberleşmesi:** ESP32 (`Serial2`, `TX2/RX2`) ↔ Arduino (`SoftwareSerial`, `A0/A1`) arasında `LOCK`, `OPEN`, `PWD`, `STATE` ve `EVT` komut/olay protokolü.
- **Güvenli Kilit (Safe Lock):** Web panelinden aktif edildiğinde kasa açıksa otomatik kapanır ve manuel şifre girişi bloke edilir.
- **Mesafe Sensörü & Alarm:** HC-SR04 ile yaklaşım takibi, ayarlanabilir eşik mesafesi ve olay kayıtları (son 20 log).
- **OLED Bilgi Ekranı:** SSD1306 I2C (`0x3C`) üzerinde anlık durum, mesafe ve özel mesaj gösterimi.
- **Web Paneli & PWA Desteği:** Harici CDN gerektirmeyen, `PROGMEM` olarak gömülü koyu temalı arayüz; `Kasa-Kurulum` yedek AP modu, isteğe bağlı `PANEL_PASSWORD` koruması ve telefonlara kurulabilir PWA desteği.

## Donanım Listesi

- Arduino Uno / Nano (5V)
- ESP32-WROOM-32 (30 Pin Type-C, 3.3V)
- 8'li DIP Switch
- Kontrol Butonu
- Yeşil ve Kırmızı LED + 2× `220Ω` direnç
- Servo Motor (SG90 / MG90S)
- HC-SR04 Ultrasonik Mesafe Sensörü
- 0.96" I2C OLED Ekran (SSD1306, `0x3C`)
- Gerilim bölücü için `1kΩ` ve `2kΩ` (veya 2× `1kΩ`) direnç

## Klasör Yapısı

```text
├── Arduino_kodlari/
│   └── Arduino_kodlari.ino     # DIP switch, servo, LED, EEPROM ve SoftwareSerial UART
├── esp-32_kodlari/
│   ├── esp-32_kodlari.ino      # Wi-Fi, WebServer, REST API, HC-SR04, OLED ve Serial2 UART
│   ├── web_ui.h                # PROGMEM gömülü web arayüzü
│   └── pwa_assets.h            # PROGMEM gömülü PWA dosyaları
├── web_preview/                # ESP32 olmadan Demo Modu ile arayüz önizlemesi
├── docs/
│   └── devre_semasi.svg        # Proje devre ve bağlantı şeması
└── BAGLANTI_REHBERI.md         # Detaylı bağlantı, gerilim bölücü ve test rehberi
```

## Kurulum

1. Devreyi [devre_semasi.svg](docs/devre_semasi.svg) ve [BAGLANTI_REHBERI.md](BAGLANTI_REHBERI.md) rehberine göre kurun.
2. `Arduino_kodlari/Arduino_kodlari.ino` dosyasını Arduino IDE ile Arduino kartına yükleyin.
3. `esp-32_kodlari/esp-32_kodlari.ino` içinde aşağıdaki Wi-Fi ayarlarını güncelleyin:
   ```cpp
   const char* WIFI_SSID = "EV_WIFI_ADINIZ";
   const char* WIFI_PASS = "EV_WIFI_SIFRENIZ";
   ```
   *(İsteğe bağlı olarak `PANEL_PASSWORD` belirleyebilirsiniz.)*
4. Gerekli kütüphaneleri (`Adafruit GFX Library`, `Adafruit SSD1306`) yükleyip kodu ESP32 kartına yükleyin.
5. Seri monitörde veya OLED ekranda görünen IP adresinden web paneline bağlanın. Ev Wi-Fi'ına bağlanılamazsa ESP32 **`Kasa-Kurulum`** (`12345678`) yedek erişim noktasını açar.

## Web Arayüzünü Önizleme (Demo Modu)

Donanım olmadan arayüzü incelemek için `web_preview/index.html` dosyasını tarayıcıda açabilirsiniz; otomatik olarak Demo Modu ile çalışır.
