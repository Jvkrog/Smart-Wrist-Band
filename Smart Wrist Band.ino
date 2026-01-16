/************* BLYNK CONFIG *************/
#define BLYNK_TEMPLATE_ID ""
#define BLYNK_TEMPLATE_NAME "Smart"
#define BLYNK_AUTH_TOKEN ""

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <MPU6050.h>
#include <DHT.h>

/************* TELEGRAM *************/
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>

WiFiClientSecure client;
#define BOT_TOKEN "8296335972:AAGHG6Ih586F-JonFQWLaknVAXtHbSjhUSM"
#define CHAT_ID "6951255724"

UniversalTelegramBot bot(BOT_TOKEN, client);

/************* WIFI *************/
char ssid[] = "Vamshi's A55 5g";
char pass[] = "jvkrog26";

/************* SENSORS *************/
MPU6050 mpu;
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

/************* VPINS *************/
#define VP_FALL   V1
#define VP_HUM    V2
#define VP_TEMP   V3
#define VP_FEVER  V4

BlynkTimer timer;

/************* FALL DETECTION *************/
float IMPACT_THRESHOLD = 1.7;
float ALPHA = 0.85;
float prevMagF = 1.0;

bool fallActive = false;
unsigned long fallTime = 0;

void sendTelegram(String msg) {
  client.setInsecure();  // skip SSL validation
  bot.sendMessage(CHAT_ID, msg, "");
}

/*******************************************
   READ TEMP / HUMIDITY
*******************************************/
void readDHT() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (!isnan(h)) Blynk.virtualWrite(VP_HUM, h);
  if (!isnan(t)) Blynk.virtualWrite(VP_TEMP, t);

  if (t >= 37.5)
    Blynk.virtualWrite(VP_FEVER, "FEVER");
  else
    Blynk.virtualWrite(VP_FEVER, "NORMAL");
}

/*******************************************
   FALL DETECTION + 2s DISPLAY + TELEGRAM ALERT
*******************************************/
void checkFall() {

  int16_t axr, ayr, azr;
  mpu.getAcceleration(&axr, &ayr, &azr);

  float ax = axr / 16384.0;
  float ay = ayr / 16384.0;
  float az = azr / 16384.0;

  float mag = sqrt(ax*ax + ay*ay + az*az);

  float magF = ALPHA * prevMagF + (1 - ALPHA) * mag;
  prevMagF = magF;

  Serial.print("magF = ");
  Serial.println(magF);

  // FALL TRIGGER
  if (magF >= IMPACT_THRESHOLD && !fallActive) 
  {
    fallActive = true;
    fallTime = millis();

    Blynk.virtualWrite(VP_FALL, "FALL DETECTED");

    // SEND TELEGRAM ALERT
    sendTelegram("🚨 FALL DETECTED! Immediate attention required.");
  }

  // AUTO RESET AFTER 2 SECONDS
  if (fallActive && millis() - fallTime >= 2000) 
  {
    fallActive = false;
    Blynk.virtualWrite(VP_FALL, "SAFE");
  }
}

/*******************************************
   SETUP
*******************************************/
void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);
  mpu.initialize();
  dht.begin();

  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
  }
  client.setInsecure();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(100, checkFall);
  timer.setInterval(2000, readDHT);
}

/*******************************************
   LOOP
*******************************************/
void loop() {
  Blynk.run();
  timer.run();
}
