/*
 * Mini-Lab 4: IoT Wi-Fi & Local Web Server LED Control
 * Board: DOIT ESP32 DEVKIT V1 (GPIO 2 = onboard blue LED)
 *
 * IMPORTANT: ESP32 only supports 2.4 GHz Wi-Fi (not 5 GHz-only networks).
 * Edit the "secrets.h" tab in Arduino IDE with your Wi-Fi name & password,
 * upload, then open the printed IP address in your laptop or phone browser!
 */

#include <WiFi.h>
#include <WebServer.h>
#include "secrets.h"  // Local gitignored file holding WIFI_SSID & WIFI_PASSWORD

const int LED_PIN = 2;
bool ledState = false;

WebServer server(80);  // HTTP server on port 80 (just like a tiny Express.js server!)

String buildPage() {
  String stateText = ledState ? "ON" : "OFF";
  String color = ledState ? "#16a34a" : "#64748b";

  String html = "<!DOCTYPE html><html><head><meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<title>ESP32 IoT Control</title><style>";
  html += "body{font-family:sans-serif;text-align:center;margin-top:50px;background:#0f172a;color:#f8fafc;}";
  html += ".status{font-size:28px;margin:20px;color:" + color + ";font-weight:bold;}";
  html += "a.btn{display:inline-block;padding:16px 32px;margin:10px;font-size:20px;color:#fff;text-decoration:none;border-radius:10px;}";
  html += ".on{background:#2563eb;} .off{background:#475569;}";
  html += "</style></head><body>";
  html += "<h1>ESP32 IoT Controller</h1>";
  html += "<div class='status'>Blue LED is " + stateText + "</div>";
  html += "<a class='btn on' href='/on'>Turn ON</a>";
  html += "<a class='btn off' href='/off'>Turn OFF</a>";
  html += "</body></html>";
  return html;
}

void handleRoot() {
  server.send(200, "text/html", buildPage());
}

void handleLedOn() {
  ledState = true;
  digitalWrite(LED_PIN, HIGH);
  Serial.println("[HTTP] GET /on  -> LED turned ON");
  server.send(200, "text/html", buildPage());
}

void handleLedOff() {
  ledState = false;
  digitalWrite(LED_PIN, LOW);
  Serial.println("[HTTP] GET /off -> LED turned OFF");
  server.send(200, "text/html", buildPage());
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.begin(115200);
  delay(500);

  Serial.println("\n=== Mini-Lab 4: Connecting ESP32 to Wi-Fi ===");
  Serial.print("SSID: ");
  Serial.println(WIFI_SSID);

  WiFi.mode(WIFI_STA);  // Station mode: join an existing Wi-Fi router
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nConnected to Wi-Fi!");
    Serial.print("Open this URL in your browser: http://");
    Serial.println(WiFi.localIP());

    // Register HTTP routes (just like Express.js / Spring Boot!)
    server.on("/", handleRoot);
    server.on("/on", handleLedOn);
    server.on("/off", handleLedOff);
    server.begin();
    Serial.println("HTTP server started on port 80.");
  } else {
    Serial.println("\nCould not connect. Check:");
    Serial.println("1) Wi-Fi name/password in secrets.h (case-sensitive)");
    Serial.println("2) Network is 2.4 GHz (ESP32 does not support 5 GHz-only Wi-Fi)");
  }
}

void loop() {
  // Listen for incoming browser requests
  server.handleClient();
}
