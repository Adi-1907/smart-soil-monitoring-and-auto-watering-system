/*
 * Smart Soil Monitoring and Auto-Watering System
 * ------------------------------------------------
 * ESP32 DevKit + soil moisture sensor (LM393) + DHT22
 * + 1.3" SH1106 OLED + relay module + mini water pump
 * Live data goes to ThingSpeak so you can watch it on your phone.
 *
 * BEFORE UPLOADING:
 *   copy config.example.h -> config.h and fill in your values.
 *   See README.md for the full step-by-step guide.
 *
 * Libraries needed (Arduino Library Manager):
 *   - "DHT sensor library" by Adafruit (+ "Adafruit Unified Sensor")
 *   - "U8g2" by olikraus
 */

#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <DHT.h>
#include <U8g2lib.h>
#include "config.h"

DHT dht(DHT_PIN, DHT22);
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

bool calibrated     = false;   // true once DRY_VALUE and WET_VALUE are set
bool wifiConfigured = false;   // true once WiFi name and API key are set
bool watering       = false;   // true while the soil is "too dry"
bool pumpOn         = false;   // actual pump state right now

int   rawSoil     = 0;
int   moisture    = 0;         // 0 - 100 %
float temperature = NAN;
float humidity    = NAN;

unsigned long lastSensorRead = 0;
unsigned long lastUpload     = 0;
unsigned long lastPumpChange = 0;

// ---------- Relay (active-LOW) ------------------------------
// ON : pin driven LOW.
// OFF: pin released (INPUT). The ESP32 only gives 3.3 V for HIGH,
//      which is not enough to switch this relay module OFF.
void pumpSet(bool on) {
  if (on) {
    pinMode(RELAY_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, LOW);
  } else {
    pinMode(RELAY_PIN, INPUT);
  }
  pumpOn = on;
}

// ---------- Soil sensor -------------------------------------
int readSoilRaw() {
  long sum = 0;
  for (int i = 0; i < 10; i++) {     // average of 10 readings
    sum += analogRead(SOIL_AO_PIN);
    delay(5);
  }
  return sum / 10;
}

int rawToPercent(int raw) {
  // Wet soil gives a LOWER number, so DRY_VALUE is the bigger one.
  return constrain(map(raw, DRY_VALUE, WET_VALUE, 0, 100), 0, 100);
}

// ---------- DHT22 (with retry) ------------------------------
bool readDHT() {
  for (int i = 0; i < 3; i++) {
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (!isnan(t) && !isnan(h)) {
      temperature = t;
      humidity = h;
      return true;
    }
    delay(500);
  }
  temperature = NAN;
  humidity = NAN;
  return false;
}

// ---------- OLED --------------------------------------------
void showScreen() {
  char line[32];
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x10_tf);

  if (!calibrated) {
    u8g2.drawStr(0, 12, "CALIBRATE FIRST!");
    u8g2.drawStr(0, 26, "Set DRY_VALUE and");
    u8g2.drawStr(0, 38, "WET_VALUE in");
    u8g2.drawStr(0, 50, "config.h");
  } else {
    snprintf(line, sizeof(line), "Soil: %d%% (raw %d)", moisture, rawSoil);
    u8g2.drawStr(0, 10, line);

    if (isnan(temperature)) {
      u8g2.drawStr(0, 22, "DHT22 error");
    } else {
      snprintf(line, sizeof(line), "Temp: %.1f C", temperature);
      u8g2.drawStr(0, 22, line);
      snprintf(line, sizeof(line), "Hum : %.1f %%", humidity);
      u8g2.drawStr(0, 34, line);
    }

    snprintf(line, sizeof(line), "Pump: %s", pumpOn ? "ON" : "OFF");
    u8g2.drawStr(0, 46, line);

    if (!wifiConfigured)                    u8g2.drawStr(0, 58, "WiFi: not set");
    else if (WiFi.status() == WL_CONNECTED) u8g2.drawStr(0, 58, "WiFi: OK");
    else                                    u8g2.drawStr(0, 58, "WiFi: connecting");
  }
  u8g2.sendBuffer();
}

// ---------- Pump control with hysteresis --------------------
//  below START_BELOW_PERCENT : start watering (pump ON/OFF bursts)
//  above STOP_ABOVE_PERCENT  : stop at once
//  in between                : keep whatever it was doing
void updatePump() {
  if (!calibrated) {            // never run the pump without calibration
    watering = false;
    if (pumpOn) pumpSet(false);
    return;
  }

  unsigned long now = millis();

  if (!watering && moisture < START_BELOW_PERCENT) {
    watering = true;
    pumpSet(true);
    lastPumpChange = now;
  } else if (watering && moisture > STOP_ABOVE_PERCENT) {
    watering = false;
    pumpSet(false);
  }

  if (!watering) return;

  if (pumpOn && now - lastPumpChange >= PUMP_ON_MS) {
    pumpSet(false);
    lastPumpChange = now;
  } else if (!pumpOn && now - lastPumpChange >= PUMP_OFF_MS) {
    pumpSet(true);
    lastPumpChange = now;
  }
}

// ---------- ThingSpeak upload -------------------------------
void uploadToThingSpeak() {
  if (!wifiConfigured || !calibrated) return;
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
    return;
  }

  String url = "http://api.thingspeak.com/update?api_key=";
  url += THINGSPEAK_API_KEY;
  url += "&field1=";
  url += moisture;
  url += "&field2=";
  url += (pumpOn ? 1 : 0);
  if (!isnan(temperature)) {
    url += "&field3=";
    url += String(temperature, 1);
    url += "&field4=";
    url += String(humidity, 1);
  }

  HTTPClient http;
  http.begin(url);
  int code = http.GET();
  Serial.print("ThingSpeak response: ");
  Serial.println(code);
  http.end();
}

// ---------- WiFi --------------------------------------------
void connectWiFi() {
  if (!wifiConfigured) {
    Serial.println("WiFi / API key not set in config.h - running without upload.");
    return;
  }
  Serial.print("Connecting to WiFi");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(WiFi.status() == WL_CONNECTED ? " connected" : " failed (will keep retrying)");
}

// ---------- Read everything once ----------------------------
void readSensors() {
  rawSoil  = readSoilRaw();
  moisture = calibrated ? rawToPercent(rawSoil) : 0;
  bool dhtOk = readDHT();

  Serial.print("raw=");       Serial.print(rawSoil);
  Serial.print("  moisture="); Serial.print(moisture);
  Serial.print("%  pump=");    Serial.print(pumpOn ? "ON" : "OFF");
  if (dhtOk) {
    Serial.print("  temp="); Serial.print(temperature);
    Serial.print("  hum=");  Serial.println(humidity);
  } else {
    Serial.println("  DHT22 read FAILED");
  }
}

// ============================================================
void setup() {
  Serial.begin(115200);
  pumpSet(false);                         // pump OFF at start

  pinMode(SOIL_POWER_PIN, OUTPUT);
  digitalWrite(SOIL_POWER_PIN, HIGH);     // power the soil module from a GPIO

  Wire.begin(OLED_SDA, OLED_SCL);
  u8g2.begin();
  dht.begin();

  calibrated = (DRY_VALUE != WET_VALUE);
  wifiConfigured =
      strlen(WIFI_SSID) > 0 && strcmp(WIFI_SSID, "YOUR_WIFI_NAME") != 0 &&
      strlen(THINGSPEAK_API_KEY) > 0 && strcmp(THINGSPEAK_API_KEY, "YOUR_WRITE_API_KEY") != 0;

  if (!calibrated) Serial.println("NOT CALIBRATED: set DRY_VALUE and WET_VALUE in config.h. Pump disabled.");

  connectWiFi();
  readSensors();
  showScreen();
  lastSensorRead = millis();
  lastUpload = millis();
}

void loop() {
  unsigned long now = millis();

  if (now - lastSensorRead >= SENSOR_INTERVAL_MS) {
    lastSensorRead = now;
    readSensors();
  }

  updatePump();                           // runs every pass so the timing stays accurate
  showScreen();

  if (now - lastUpload >= UPLOAD_INTERVAL_MS) {
    lastUpload = now;
    uploadToThingSpeak();                 // field2 = actual pump state at upload time
  }

  delay(200);
}
