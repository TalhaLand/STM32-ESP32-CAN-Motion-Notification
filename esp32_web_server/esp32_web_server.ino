#include "BluetoothSerial.h"
#include <WiFi.h>
#include <WebServer.h>

const char *wifiAdi = "WIFI_ADI";
const char *wifiSifre = "WIFI_SIFRE";

BluetoothSerial SerialBT;
WebServer server(80);

uint8_t hc05Adres[6] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
String gelenYazi = "";
String durum = "bekleniyor";

const char sayfa[] = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Hareket Takip</title>
<style>
body { font-family: sans-serif; text-align: center; margin-top: 40vh; color: white; background: #444; }
h1 { font-size: 40px; }
</style>
</head>
<body>
<h1 id="yazi">...</h1>
<script>
async function guncelle() {
  try {
    const cevap = await fetch('/durum');
    const d = await cevap.text();
    document.getElementById('yazi').textContent = d;
    document.body.style.background = d === 'hareket var' ? '#c0392b' : d === 'hareket yok' ? '#27ae60' : '#444';
  } catch (e) {
    document.getElementById('yazi').textContent = 'ESP32 cevap vermiyor';
    document.body.style.background = '#444';
  }
  setTimeout(guncelle, 500);
}
guncelle();
</script>
</body>
</html>
)rawliteral";

void hc05Baglan()
{
  durum = "bluetooth yok";
  Serial.println("HC-05'e baglaniliyor...");

  if (SerialBT.connect(hc05Adres))
  {
    durum = "bekleniyor";
    Serial.println("Baglandi");
  }
  else
  {
    Serial.println("Baglanamadi, tekrar denenecek");
  }
}

void setup()
{
  Serial.begin(115200);

  WiFi.begin(wifiAdi, wifiSifre);
  Serial.print("WiFi baglaniyor");
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Adres: http://");
  Serial.println(WiFi.localIP());

  server.on("/", []() { server.send(200, "text/html", sayfa); });
  server.on("/durum", []() { server.send(200, "text/plain", durum); });
  server.begin();

  SerialBT.begin("ESP32", true);

#if ESP_ARDUINO_VERSION_MAJOR >= 3
  SerialBT.setPin("1234", 4);
#else
  SerialBT.setPin("1234");
#endif
}

void loop()
{
  server.handleClient();

  if (!SerialBT.connected())
  {
    hc05Baglan();
    return;
  }

  while (SerialBT.available())
  {
    char c = SerialBT.read();

    if (c == '\n')
    {
      durum = gelenYazi;
      Serial.println("Gelen: " + gelenYazi);
      gelenYazi = "";
    }
    else if (c != '\r')
    {
      gelenYazi += c;
    }
  }
}