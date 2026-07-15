/*
 * ESP32 Browser OTA (ElegantOTA)
 * ------------------------------
 * Update the firmware from a web browser: open the device's /update page,
 * drag-and-drop a compiled .bin (or filesystem image), and watch a progress
 * bar push it over WiFi. This is the friendliest of the three OTA examples in
 * this collection — no Arduino IDE network port (ArduinoOTA) and no GitHub
 * release plumbing (HTTPS-from-GitHub), just a page you open and drop a file on.
 *
 * The sketch runs a normal WebServer with a landing page at "/" and hands the
 * "/update" route to ElegantOTA. We force ElegantOTA's synchronous-WebServer
 * mode with the #define below so it builds against the core WebServer.h with
 * nothing else to install.
 *
 * Required libraries (install via Library Manager):
 *   - "ElegantOTA" by Ayush Sharma
 * Built into the ESP32 Arduino core (nothing to install):
 *   - WiFi.h, WebServer.h
 *
 * Board: any ESP32 dev board (ESP32 core for Arduino installed via Boards Mgr)
 *
 * No wiring required — uses only the on-board LED (GPIO2 on most dev boards)
 * as a heartbeat so you can see the sketch is alive.
 *
 * Setup:
 *   1. Copy config.h.example to config.h and fill in your WiFi credentials.
 *   2. Flash this sketch once over USB. Open Serial Monitor at 115200.
 *   3. Browse to http://<device-ip>/ then click through to /update.
 *   4. To build a .bin in the Arduino IDE: Sketch -> Export Compiled Binary,
 *      then drop the .bin from the sketch's build folder onto the page.
 *
 * (c) 2026 Fluidwire. Released under the MIT License.
 * https://github.com/fluidwire
 */

#include <WiFi.h>
#include <WebServer.h>

// Force the synchronous WebServer backend so this builds with only the core
// WebServer.h (no ESPAsyncWebServer). Must come before the ElegantOTA include.
#define ELEGANTOTA_USE_ASYNC_WEBSERVER 0
#include <ElegantOTA.h>

#include "config.h"

#define LED_PIN 2                    // on-board LED on most ESP32 dev boards

WebServer server(80);

const uint32_t HEARTBEAT_MS = 1000;
uint32_t lastBeat = 0;
bool     ledState = false;

void connectWiFi() {
  Serial.printf("WiFi: connecting to %s ", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.printf(" OK, ip=%s\n", WiFi.localIP().toString().c_str());
}

void handleRoot() {
  String h = F("<!DOCTYPE html><html><head><meta charset='utf-8'>"
               "<meta name='viewport' content='width=device-width,initial-scale=1'>"
               "<title>Fluidwire OTA</title>"
               "<style>body{font-family:sans-serif;max-width:480px;margin:24px auto;"
               "padding:0 16px;color:#111}h1{font-size:1.3rem}a.btn{display:inline-block;"
               "margin-top:16px;padding:10px 18px;background:#111;color:#fff;"
               "text-decoration:none;border-radius:6px}code{background:#f2f2f2;"
               "padding:1px 5px;border-radius:4px}</style></head><body>"
               "<h1>Fluidwire device</h1>"
               "<p>Firmware is running. To push a new build, open the OTA page and "
               "drop in a compiled <code>.bin</code>.</p>"
               "<a class='btn' href='/update'>Open OTA updater</a>"
               "</body></html>");
  server.send(200, "text/html", h);
}

// ElegantOTA callbacks — handy for pausing app work during an upload.
void onOTAStart() {
  Serial.println("OTA: update started");
}

void onOTAProgress(size_t current, size_t final) {
  static uint32_t lastLog = 0;
  if (millis() - lastLog > 500) {
    lastLog = millis();
    Serial.printf("OTA: %u / %u bytes\n", (unsigned)current, (unsigned)final);
  }
}

void onOTAEnd(bool success) {
  Serial.printf("OTA: %s\n", success ? "success, rebooting" : "FAILED");
}

void setup() {
  Serial.begin(115200);
  delay(200);
  pinMode(LED_PIN, OUTPUT);

  connectWiFi();

  server.on("/", HTTP_GET, handleRoot);

  ElegantOTA.begin(&server);                 // serves the /update page
  ElegantOTA.onStart(onOTAStart);
  ElegantOTA.onProgress(onOTAProgress);
  ElegantOTA.onEnd(onOTAEnd);

  server.begin();
  Serial.printf("HTTP server started — open http://%s/ then /update\n",
                WiFi.localIP().toString().c_str());
}

void loop() {
  server.handleClient();
  ElegantOTA.loop();

  // ---- Heartbeat so you can see the running firmware is alive ----
  if (millis() - lastBeat >= HEARTBEAT_MS) {
    lastBeat = millis();
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState ? HIGH : LOW);
  }

  // ---- Your application code goes here ----
}
