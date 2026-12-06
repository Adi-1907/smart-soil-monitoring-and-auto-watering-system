// TEST 4 - Relay module and pump
// Wiring: relay VCC -> VIN (5V), GND -> GND, IN -> D26
//         pump through relay COM and NO (not NC); join all grounds.
// The relay is active-LOW: pin LOW = ON, pin released (INPUT) = OFF.
// The pump should run 3 seconds, then stop 3 seconds, again and again.
// TIP: keep the pump OUT of water for the first click test.

const int RELAY_PIN = 26;

void relayOn() {
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);   // ON
}
void relayOff() {
  pinMode(RELAY_PIN, INPUT);      // OFF
}
void setup() {
  relayOff();
}
void loop() {
  relayOn();  delay(3000);  // pump runs
  relayOff(); delay(3000);  // pump stops
}
