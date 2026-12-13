/*
 * Mini-Lab 2: UART / Serial Monitor Debugging
 * Board: DOIT ESP32 DEVKIT V1 (GPIO 2 = onboard blue LED)
 * Open Arduino IDE Serial Monitor and set baud rate to 115200!
 */

const int LED_PIN = 2;
int blinkCount = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);

  // Start UART serial communication over USB at 115200 bits/sec (baud)
  Serial.begin(115200);
  delay(500);  // Give the Serial Monitor a brief moment to connect

  Serial.println("=== ESP32 Serial Monitor Ready! ===");
}

void loop() {
  blinkCount++;

  digitalWrite(LED_PIN, HIGH);
  Serial.print("Blink #");
  Serial.print(blinkCount);
  Serial.print(" | LED: ON  | Uptime: ");
  Serial.print(millis());
  Serial.println(" ms");
  delay(500);

  digitalWrite(LED_PIN, LOW);
  Serial.println("         | LED: OFF");
  delay(500);
}
