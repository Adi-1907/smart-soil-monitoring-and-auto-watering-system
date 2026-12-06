// ============================================================
//  config.example.h  -  YOUR SETTINGS
//  1. Copy this file and rename the copy to  config.h
//     (keep it in the same folder as smart_soil_monitor.ino)
//  2. Fill in every value marked  <-- CHANGE THIS
//  3. NEVER upload config.h to GitHub (it holds your passwords)
// ============================================================
#ifndef CONFIG_H
#define CONFIG_H

// ---------- 1. WiFi ----------------------------------------
// Use your own WiFi name and password.
// The ESP32 only works on 2.4 GHz WiFi (not 5 GHz).
#define WIFI_SSID      "YOUR_WIFI_NAME"       // <-- CHANGE THIS
#define WIFI_PASSWORD  "YOUR_WIFI_PASSWORD"   // <-- CHANGE THIS

// ---------- 2. ThingSpeak ----------------------------------
// ThingSpeak > Channels > your channel > API Keys > "Write API Key"
// The channel needs 4 fields:
//   Field 1 = Moisture (%)   Field 2 = Pump state (0/1)
//   Field 3 = Temperature    Field 4 = Humidity
#define THINGSPEAK_API_KEY  "YOUR_WRITE_API_KEY"   // <-- CHANGE THIS

// ---------- 3. Sensor calibration --------------------------
// Upload tests/soil_calibration first and open the Serial Monitor
// (115200 baud). Then:
//   DRY_VALUE = number shown when the probe is held in DRY AIR
//   WET_VALUE = number shown when the probe is dipped in WATER
// Both are numbers between 0 and 4095. The dry number is normally
// BIGGER than the wet number. Every sensor and soil is different,
// so always measure your own values.
// While both are 0, the pump stays OFF and the screen says CALIBRATE.
#define DRY_VALUE  0    // <-- CHANGE THIS (reading in dry air)
#define WET_VALUE  0    // <-- CHANGE THIS (reading in water)

// ---------- 4. Watering rules (defaults are fine) ----------
#define START_BELOW_PERCENT  30     // start watering below this moisture %
#define STOP_ABOVE_PERCENT   75     // stop watering above this moisture %
#define PUMP_ON_MS           3000   // pump runs this long (3 s) ...
#define PUMP_OFF_MS          10000  // ... then rests this long (10 s)

// ---------- 5. Timing (defaults are fine) ------------------
#define SENSOR_INTERVAL_MS   2500   // read sensors every 2.5 s
#define UPLOAD_INTERVAL_MS   20000  // upload to ThingSpeak every 20 s

// ---------- 6. Pins (change only if you wired differently) -
#define SOIL_POWER_PIN  27   // soil module VCC
#define SOIL_AO_PIN     34   // soil module AO (analog out)
#define DHT_PIN         4    // DHT22 DATA
#define OLED_SDA        21
#define OLED_SCL        22
#define RELAY_PIN       26   // relay IN (active-LOW)

#endif
