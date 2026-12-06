# Smart Soil Monitoring and Auto-Watering System

An ESP32-based IoT plant care system. It measures soil moisture, air temperature and humidity, waters the plant automatically only when needed, and uploads live readings to a **ThingSpeak** dashboard you can open on your phone.

Built as a Physics & Electronics PBL project at MIT World Peace University, Pune.

**Author:** Aditya Mandal

## Features

- Soil moisture (%) from a calibrated sensor
- Air temperature and humidity (DHT22)
- Live readings on a 1.3" OLED screen
- Automatic watering with **hysteresis**: starts below 30%, stops above 75%, pump runs in short bursts (3 s ON / 10 s OFF) so water can soak in
- Live charts on ThingSpeak (updated every 20 seconds)
- Safety: the pump stays **off** until you enter your own calibration values

## Components

| Component | Notes |
| --- | --- |
| ESP32 DevKit | Microcontroller with WiFi |
| Soil moisture sensor | Fork probe with LM393 module |
| DHT22 | Temperature and humidity |
| 1.3" OLED (I2C, SH1106) | Shows readings and pump state |
| Relay module | 2-channel board, 1 channel used |
| Mini submersible pump | 5V |
| 5V power supply | Charger or power bank (optional separate battery for pump) |

## Wiring

| Part | Pins | ESP32 |
| --- | --- | --- |
| Moisture sensor | VCC / GND / AO | D27 / GND / D34 |
| DHT22 | VCC / GND / DATA | 3V3 / GND / D4 |
| OLED | VCC / GND / SDA / SCL | 3V3 / GND / D21 / D22 |
| Relay module | VCC / GND / IN | VIN (5V) / GND / D26 |
| Pump (via relay) | COM / NO / pump - | Supply + / pump + / GND |

Use the relay's **COM and NO** terminals (not NC). Join all grounds together.

## Folder structure

```
smart_soil_monitor/
    smart_soil_monitor.ino   <- main program
    config.example.h         <- copy to config.h and fill in
tests/
    dht22_test/              <- test each component on its own
    soil_calibration/        <- find your DRY and WET values
    oled_test/
    relay_test/
```

## Setup

### 1. Install software
1. Install the Arduino IDE and add ESP32 board support (Espressif).
2. In Library Manager install: **DHT sensor library** (Adafruit, plus Adafruit Unified Sensor) and **U8g2** (olikraus).
3. Select the board **ESP32 Dev Module**.

### 2. Test each component
Upload the sketches in `tests/` one by one (DHT22, OLED, relay) and confirm each part works before moving on.

### 3. Calibrate the soil sensor
Every sensor and soil type gives different numbers, so measure your own.
1. Upload `tests/soil_calibration`, open the Serial Monitor (115200 baud).
2. Hold the probe in **dry air** and wait until the number settles. This is your **DRY_VALUE**.
3. Dip the probe tip in a glass of **water** and wait until the number settles. This is your **WET_VALUE**.
4. Note: readings are between 0 and 4095, and the dry number is bigger than the wet number.

### 4. Create a ThingSpeak channel
1. Make a free account at thingspeak.com and create a channel with 4 fields:
   Field 1 = Moisture, Field 2 = Pump, Field 3 = Temperature, Field 4 = Humidity.
2. Open the channel's **API Keys** tab and copy the **Write API Key**.

### 5. Fill in your settings
1. In `smart_soil_monitor/`, copy `config.example.h` and rename the copy to **`config.h`**.
2. Enter your values:

| Setting | What to enter |
| --- | --- |
| `WIFI_SSID` | Your WiFi name (2.4 GHz only) |
| `WIFI_PASSWORD` | Your WiFi password |
| `THINGSPEAK_API_KEY` | Your channel's Write API Key |
| `DRY_VALUE` | Reading in dry air (from step 3) |
| `WET_VALUE` | Reading in water (from step 3) |

`config.h` is listed in `.gitignore`, so your password and API key are never uploaded to GitHub.

### 6. Upload and run
Upload `smart_soil_monitor.ino`. The OLED shows moisture, temperature, humidity, pump state and WiFi status. If it says **CALIBRATE FIRST**, the DRY and WET values are still 0.

## How it works

- Wet soil conducts better, so the sensor's output voltage falls. The ESP32's 12-bit ADC reads it as 0 to 4095, and 10 readings are averaged.
- `Moisture % = map(raw, DRY_VALUE, WET_VALUE, 0, 100)`, limited to 0 to 100.
- Below 30%: watering starts (3 s ON, 10 s OFF). Above 75%: the pump stops at once. In between, the system keeps its current state.
- The relay is active-LOW: pin LOW = ON. To switch OFF, the pin is released (INPUT mode), because the ESP32's 3.3 V HIGH cannot turn this relay off.

You can change the 30% / 75% levels and the pump timing in `config.h`.

## Troubleshooting

| Problem | Fix |
| --- | --- |
| Relay stays ON | Make sure OFF uses `pinMode(pin, INPUT)` (already done in this code) |
| Pump is weak or the ESP32 resets | Use a stronger 5V supply, or a separate battery on the relay COM, with a common ground |
| OLED shows garbage | Use the SH1106 driver from U8g2 (not an SSD1306 one) |
| "DHT22 error" | Check the DATA wire on D4 and the 3V3 supply |
| No data on ThingSpeak | Check the 2.4 GHz WiFi name/password and the Write API Key |

## Future scope
Solar power with deep sleep, phone alerts and remote pump control (Home Assistant / MQTT), a tank water-level sensor, and multiple pots with multiple sensors.


## Project Photos

<img src="Project Images/Project Image.jpeg" width="500" alt="Finished Smart Soil Monitoring system">

## Circuit Diagram

<img src="Project Images/Circuit_Diagram.svg" width="700" alt="ESP32 circuit diagram">

## Block Diagram

<img src="Project Images/Block diagram.png" width="700" alt="ESP32 circuit diagram">

## Live ThingSpeak Dashboard

<img src="Project Images/Thingspeak .png" width="350" alt="Soil moisture chart">

