/*
 * Mini-Lab 3: PWM Duty Cycle Control (Smooth LED Breathing / Motor Speed Principle)
 * Board: DOIT ESP32 DEVKIT V1 (GPIO 2 = onboard blue LED)
 *
 * Notice how a digital pin (only 0V or 3.3V) creates smooth brightness levels
 * by rapidly pulsing ON/OFF with different duty cycles (0 to 255 = 0% to 100%).
 * This is the exact same principle Flix uses to control quadcopter motor speeds!
 */

const int LED_PIN = 2;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
  delay(500);
  Serial.println("=== Mini-Lab 3: PWM Fade (0% -> 100% -> 0%) ===");
}

void loop() {
  // Ramp UP: 0% to 100% duty cycle (0 to 255)
  for (int duty = 0; duty <= 255; duty += 5) {
    analogWrite(LED_PIN, duty);  // Hardware PWM signal on GPIO 2

    if (duty % 50 == 0 || duty == 255) {
      int percent = (duty * 100) / 255;
      Serial.print("Ramping UP   | PWM: ");
      Serial.print(duty);
      Serial.print("/255 (");
      Serial.print(percent);
      Serial.println("% throttle)");
    }
    delay(25);
  }

  // Ramp DOWN: 100% back to 0% duty cycle
  for (int duty = 255; duty >= 0; duty -= 5) {
    analogWrite(LED_PIN, duty);

    if (duty % 50 == 0) {
      int percent = (duty * 100) / 255;
      Serial.print("Ramping DOWN | PWM: ");
      Serial.print(duty);
      Serial.print("/255 (");
      Serial.print(percent);
      Serial.println("% throttle)");
    }
    delay(25);
  }

  delay(300);  // Brief pause at 0% before breathing again
}
