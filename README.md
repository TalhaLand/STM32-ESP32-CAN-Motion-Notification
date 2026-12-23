# CAN Bus, Bluetooth ve WiFi ile Hareket Bildirim Sistemi

[English](#english)

Hareket sensöründen web sayfasına kadar uzanan, üç kartlı bir gömülü sistem projesi. İki STM32 CAN bus üzerinden haberleşiyor, ESP32 de sonucu WiFi ağındaki tarayıcıya taşıyor.

```mermaid
flowchart LR
  S[APDS-9930<br/>hareket sensörü] -- I2C --> A[STM32F401RE<br/>1. kart]
  A -- SPI --> M1[MCP2515]
  M1 == CAN 125 kbit/s ==> M2[MCP2515]
  M2 -- SPI --> B[STM32F401RE<br/>2. kart]
  B -- I2C --> O[SSD1306 OLED]
  B -- UART --> H[HC-05]
  H -. Bluetooth .-> E[ESP32]
  E -. WiFi .-> W[Web sayfası]
```

> Durum: zincir uçtan uca çalışıyor, geliştirme sürüyor.

## Nasıl çalışıyor

1. **1. kart:** Sensör hareket algılayınca kesme üretir. Kart, `0x123` ID'li CAN mesajını yollar. 200 ms boyunca yeni kesme gelmezse "hareket yok" mesajı gider.
2. **2. kart:** Mesajı alır, OLED ekrana yazar ve HC-05'e `hareket var` / `hareket yok` satırını gönderir.
3. **ESP32:** HC-05'e Bluetooth ile bağlanır, gelen satırı saklar ve kendi üzerindeki web sunucusundan yayınlar. Sayfa durumu yaklaşık her 500 ms'de yeniler: hareket varsa kırmızı, yoksa yeşil olur.

## Klasörler

| Klasör | İçerik |
|---|---|
| `001_birinci_stm32/` | Sensör kartı (STM32CubeIDE) |
| `002_ikinci_stm32/` | Ekran ve Bluetooth kartı (STM32CubeIDE) |
| `MCP2515/` | İki kartın ortak CAN sürücüsü |
| `esp32_web_server/` | Bluetooth alıcı ve web sunucusu (Arduino IDE) |

MCP2515, SSD1306 ve APDS-9930 için HAL tabanlı C sürücüleri bu projede yer alıyor.

## CAN mesajları

| ID | Yön | İçerik |
|---|---|---|
| 0x123 | 1 → 2 | Hareket var (1 bayt) / hareket yok (0 bayt) |
| 0x104, 0x105 | 1 → 2 | Butona basınca giden iki parçalı deneme yazısı |

## Bağlantılar

| Sinyal | STM32 pini | Kart |
|---|---|---|
| MCP2515 SCK / MISO / MOSI | PB3 / PA6 / PA7 | 1 ve 2 |
| MCP2515 CS / INT | PB5 / PB4 | 1 ve 2 |
| I2C SCL / SDA | PB6 / PB7 | 1 (sensör), 2 (OLED) |
| APDS-9930 INT | PB0 | 1 |
| HC-05 (USART1 TX / RX) | PA9 / PA10 | 2 |

CAN hattının iki ucunda 120 Ω sonlandırma direnci olmalı. MCP2515 modüllerinin kristali 8 MHz.

## Çalıştırma

**STM32:** HAL ve STM32CubeIDE proje dosyaları repoda yok. Her kart için `.ioc` dosyasını STM32CubeMX ile açıp **Generate Code** deyin. Sonra `MCP2515.c` dosyasını `Core/Src`, `MCP2515.h` dosyasını `Core/Inc` klasörüne kopyalayın ve klasörü STM32CubeIDE'ye alın.

**ESP32:** Klasik Bluetooth destekleyen orijinal ESP32 gerekir (S3 ve C3 olmaz). `esp32_web_server.ino` içinde `wifiAdi`, `wifiSifre` ve `hc05Adres` değerlerini doldurun. Açılışta seri monitör (115200) sayfanın adresini yazar.

## Bilinen eksikler

- ESP32, HC-05'e bağlanmayı denerken web sayfası kısa süre cevap vermeyebilir.
- Gönderme sırasında `CANINTF` oku-yaz ile temizleniyor; tam o anda gelen mesajın bayrağı silinebilir.
- CAN alımında belirli bir ID'ye göre filtreleme yok, ayrım yazılımda yapılıyor.

---

## English

A three-board motion notification system. Board 1 (STM32F401RE) reads an APDS-9930 sensor by interrupt and reports over CAN through an MCP2515. Board 2 shows the state on an SSD1306 OLED and forwards it to an HC-05. An ESP32 receives it over Bluetooth and serves a live web page on the local WiFi network.

**Build:** HAL and STM32CubeIDE project files are not included. For each board, open its `.ioc` in STM32CubeMX and run **Generate Code**, copy `MCP2515.c` to `Core/Src` and `MCP2515.h` to `Core/Inc`, then import the folder into STM32CubeIDE. For the ESP32 (original chip, Classic Bluetooth required), fill in the WiFi credentials and HC-05 address in the sketch.

**Status:** the full chain works; development continues. Known gaps are a blocking Bluetooth reconnect on the ESP32, a possible lost receive flag during CAN transmit, and no ID-specific hardware filter.
