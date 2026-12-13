/*
 * Mini-Lab 1: Blinking the Onboard LED (GPIO Digital Output)
 * Board: DOIT ESP32 DEVKIT V1 (30-pin, SILABS CP2102)
 * Onboard Blue LED: GPIO 2 (D2)
 */

const int LED_PIN = 2;  // Built-in blue LED on ESP32 DevKit V1

// setup() runs ONCE when the ESP32 powers on or resets
void setup() {
  pinMode(LED_PIN, OUTPUT);  // Configure GPIO 2 as a digital output pin
}

// loop() runs FOREVER (hundreds/thousands of times per second unless delayed)
void loop() {
  digitalWrite(LED_PIN, HIGH);  // Output 3.3V -> turn blue LED ON
  delay(1000);                  // Wait 1000 milliseconds (1 second)

  digitalWrite(LED_PIN, LOW);   // Output 0V   -> turn blue LED OFF
  delay(1000);                  // Wait 1000 milliseconds (1 second)
}
