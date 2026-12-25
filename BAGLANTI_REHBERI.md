# Şifreli Kasa — Arduino & ESP32 Bağlantı Rehberi (UART / TX2-RX2)

> [!IMPORTANT]
> **Voltaj Uyarısı (Çok Önemli!):**
> Arduino (5V) ve ESP32 (3.3V) farklı lojik seviyelerde çalışır. ESP32 pinleri **5V toleranslı değildir**.
> Arduino `A1` pininden ESP32 `RX2` pinine giden hattı **doğrudan bağlamayın**; mutlaka aşağıdaki gerilim bölücüyü kullanın.

## 1. Arduino ↔ ESP32 Bağlantıları (Aynı 3 kablo, `D26`/`D27` yerine `TX2`/`RX2`)

| Sinyal | Kaynak | Hedef | Bağlantı Şekli |
| :--- | :--- | :--- | :--- |
| **Ortak Şase** | Arduino `GND` | ESP32 `GND` | Doğrudan bağla *(zorunlu)* |
| **ESP32 → Arduino Komutları** (`LOCK:1` / `LOCK:0`) | ESP32 **`TX2`** (`GPIO 17`, 3.3V) | Arduino **`A0`** (`RX`) | Doğrudan bağla |
| **Arduino → ESP32 Olayları** (`STATE`, `EVT:OK/WRONG/BLOCKED`) | Arduino **`A1`** (`TX`, 5V) | ESP32 **`RX2`** (`GPIO 16`, 3.3V) | **Gerilim bölücü ile bağla** *(aşağıya bakın)* |

> **Önemli:** İki kart arasında `TX2 → A0` ve `A1 → RX2` **çapraz** bağlanır (birinin gönderdiği diğerinin alıcısına gider).

### Gerilim Bölücü Şeması (Arduino `A1` → ESP32 `RX2`)

```text
  Arduino A1 (5V)
        │
     ┌──┴──┐
     │ 1kΩ │
     └──┬──┘
        ├───────────────────►  ESP32 RX2  (~3.3V)
     ┌──┴──┐
     │ 2kΩ │   (veya 2 adet 1kΩ seri)
     └──┬──┘
  ──────┴──────  GND  (Arduino GND + ESP32 GND ortak)
```

## 2. Kart Üzerindeki Pin Etiketleri

### Arduino
- `D2`: Buton (`INPUT_PULLUP`, basılı = `LOW`)
- `D3`: Yeşil LED (Kasa açık)
- `D4`: Kırmızı LED (Kasa kapalı / Hatalı / Bloklu)
- `D5`–`D12`: 8'li DIP Switch şifre (`{1, 0, 0, 1, 0, 1, 0, 0}`)
- `D13`: Servo motor (`0°` kilitli, `180°` açık)
- `A0`: ESP32 **`TX2`**'den gelen `RX` hattı
- `A1`: ESP32 **`RX2`**'ye giden `TX` hattı *(gerilim bölücü ile!)*

### ESP32 (30 Pinli Type-C Kart Etiketleri)
- `D5`: HC-SR04 `Trig`
- `D18`: HC-SR04 `Echo`
- `D21`: OLED `SDA`
- `D22`: OLED `SCL`
- `RX2`: Arduino `A1`'den gelen hat *(gerilim bölücü ile!)*
- `TX2`: Arduino `A0`'a giden hat

## 3. Hızlı Test ve Doğrulama

1. Hem `Arduino_kodlari/Arduino_kodlari.ino` hem `esp-32_kodlari/esp-32_kodlari.ino` dosyalarını yeniden yükleyin *(önce `WIFI_SSID` / `WIFI_PASS` ayarlarını kontrol edin)*.
2. Web panelinde **Güvenli Kilit** kartının altında **`Arduino onayı: Güvenli Kilit KAPALI / AKTİF`** yazısını görmelisiniz. Bu yazı görünüyorsa iki kart birbiriyle canlı haberleşiyor demektir.
3. **Güvenli Kilit KAPALI** iken doğru şifreyle butona basın → **Son Şifre Denemesi** kartında `DOĞRU` ve `Güvenli Kilit: KAPALI` görünür, kasa açılır.
4. Yanlış şifreyle butona basın → `YANLIŞ` ve `Güvenli Kilit: KAPALI` görünür, kasa kilitli kalır.
5. **Güvenli Kilit AKTİF** yapın → kasa açıksa otomatik kapanır; doğru şifreyle butona bassanız bile servo açılmaz, kırmızı LED 3 kez yanıp söner ve ekranda `BLOKLANDI` (`Şifre DOĞRU ama BLOKLANDI` + `Güvenli Kilit: AKTİF`) görünür.
