// TEST 1 - DHT22 (temperature and humidity)
// Wiring: VCC -> 3V3, GND -> GND, DATA -> D4
// Library: "DHT sensor library" by Adafruit (+ Adafruit Unified Sensor)
// Open Serial Monitor at 115200 baud. You should see Temp and Hum values.

#include <DHT.h>
DHT dht(4, DHT22);          // DATA on D4

void setup() {
  Serial.begin(115200);
  dht.begin();
}

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (isnan(t) || isnan(h))
    Serial.println("DHT22 read FAILED");
  else {
    Serial.print("Temp ");  Serial.print(t);
    Serial.print(" C  Hum "); Serial.println(h);
  }
  delay(2500);
}
