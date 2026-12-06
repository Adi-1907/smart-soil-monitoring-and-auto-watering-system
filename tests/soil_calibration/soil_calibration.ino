// TEST 2 - Soil moisture sensor + CALIBRATION
// Wiring: module VCC -> D27, GND -> GND, AO -> D34
//
// HOW TO CALIBRATE
//  1. Upload this sketch, open Serial Monitor at 115200 baud.
//  2. Hold the probe in DRY AIR. Wait until the number settles.
//     Write it down  ->  this is your DRY_VALUE.
//  3. Dip the probe tip in a glass of WATER (do not wet the electronics).
//     Wait until the number settles. Write it down -> this is your WET_VALUE.
//  4. Put both numbers into config.h (DRY_VALUE and WET_VALUE).
//
// Readings are between 0 and 4095. The dry number is bigger than the wet one.
// Moisture % = map(raw, DRY_VALUE, WET_VALUE, 0, 100)

void setup() {
  Serial.begin(115200);
  pinMode(27, OUTPUT);
  digitalWrite(27, HIGH);   // power sensor
}

int readSoil() {
  long s = 0;
  for (int i = 0; i < 20; i++) {
    s += analogRead(34);
    delay(5);
  }
  return s / 20;            // average
}

void loop() {
  Serial.println(readSoil()); // air = DRY, water = WET
  delay(500);
}
