# ESP32, IoT & Drone Basics (Super-Simple Notes)

> Short, plain-English notes from Phase 1 (Day 1 & Day 2) — zero scary jargon!

---

## 1. ESP32 & IoT Basics

- **Microcontroller (ESP32):** A tiny $5 brain with built-in Wi-Fi. Unlike a laptop running Windows and 50 apps, an ESP32 runs **one job forever**:
  - `setup()` runs **once** when power turns on.
  - `loop()` repeats **forever** until you unplug it.
- **GPIO Pins:** The little metal legs on the board. Each pin works like a simple switch — **ON (`HIGH` = 3.3V)** or **OFF (`LOW` = 0V)**. On our board, the built-in blue LED is on **GPIO 2**.
- **PWM (Pulse Width Modulation):** A pin can only be ON or OFF, so how do you make a light half-bright or a motor half-speed? You blink it ON and OFF **thousands of times per second**!
  - ON 10% of the time = dim light / slow motor.
  - ON 50% of the time = medium light / half speed.
  - ON 100% of the time = full bright / full throttle.
- **UART / Serial (USB):** How the ESP32 sends text messages back to your laptop screen (`Serial.println(...)`). Both sides just have to agree on the same talking speed (**baud rate**, like `115200`), otherwise you see funny symbols!
- **I2C:** Just **2 wires** (`SDA` and `SCL`) that let the ESP32 ask tiny sensor chips (like a tilt sensor) for numbers.
- **Wi-Fi, UDP & MAVLink:**
  - **UDP** is like shouting the latest score instead of waiting for a receipt — on a flying drone, you always want the **newest** message right now, never an old delayed one.
  - **MAVLink** is the standard language drones and ground-control apps speak to each other.

---

## 2. How a Drone Flies & Balances

- **4 Basic Moves:**
  - **Throttle:** Up / Down
  - **Pitch:** Tilt nose Forward / Backward (like nodding "yes")
  - **Roll:** Tilt Left / Right (ear toward shoulder)
  - **Yaw:** Spin Left / Right in place (like shaking your head "no")
- **Why 4 Propellers Spin Different Ways:** Two spin **clockwise** and two spin **counter-clockwise**. That cancels out the twisting force so the drone doesn't spin like a top!
  - Spin the **back 2** faster → nose tilts down → drone flies forward!
  - Spin the **left 2** faster → drone tilts and flies right!
- **IMU (The Drone's Inner Ear):** A tiny chip with two helpers inside:
  - **Accelerometer:** Feels gravity ("which way is down?"), but gets shaky from motor vibration.
  - **Gyroscope:** Feels smooth, fast turning, but slowly loses track of center over time.
  - **Sensor Fusion:** Mixes both together so the drone always knows its exact tilt smoothly without drifting.
- **PID (The Automatic Balancing Brain):** Every tiny fraction of a second, the drone checks *"how far off am I from my target angle?"* and fixes it with 3 helpers:
  - **P (Push now):** Bigger tilt → push back harder. *(Too high = wobbles!)*
  - **I (Fix stubborn drift):** If wind keeps pushing the drone sideways, add extra steady push until it's truly level.
  - **D (Brakes):** Slow down right before reaching level so it doesn't overshoot!

---

## 3. Practicals Completed on Real ESP32 (`DOIT ESP32 DEVKIT V1`)

1. **Lab 1 — Blink (`01-blink-gpio`):** Made the built-in blue LED (`GPIO 2`) blink ON and OFF every second using `digitalWrite()`. Learned that code stays saved in the ESP32's flash memory and keeps running whenever it has power.
2. **Lab 2 — Serial Monitor (`02-serial-monitor`):** Made the ESP32 talk back to the laptop over USB at `115200` baud, printing a live blink counter and uptime in milliseconds (`millis()`). Saw firsthand why matching baud rates matters!
3. **Lab 3 — Smooth PWM Fade (`03-pwm-fade`):** Used `analogWrite()` from `0` to `255` (`0%` to `100%`) so the blue LED breathed smoothly up and down — the exact same trick used to smoothly control drone motor speed.
4. **Lab 4 — Wi-Fi Web Controller (`04-wifi-connect`):** Connected the ESP32 to 2.4 GHz home Wi-Fi (keeping the Wi-Fi password safely in a gitignored `secrets.h` file) and ran a tiny web page right on the ESP32 so clicking **Turn ON / Turn OFF** in a browser controlled the real physical blue LED over Wi-Fi!
