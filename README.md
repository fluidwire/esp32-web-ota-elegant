# ESP32-WEB-OTA-ELEGANT — upload firmware from a browser drag-and-drop page

IoT example by [Fluidwire](https://fluidwire.com/).

Update the ESP32's firmware straight from a web browser. Open the device's `/update` page, drag in a compiled `.bin`, and a progress bar pushes it over WiFi — then the board reboots into the new firmware. This is the friendliest of the three OTA examples in this collection: no Arduino IDE network port to discover (that's the ArduinoOTA sample) and no release plumbing (that's the HTTPS-from-GitHub sample), just a page you open and drop a file on.

## What it does

- Connects to your WiFi in station mode and starts an HTTP server
- Serves a small landing page at `/` with a link to the updater
- Hands the `/update` route to **ElegantOTA**, which renders the drag-and-drop upload UI and handles the flash write
- Prints upload progress and the final result over Serial via ElegantOTA callbacks
- Blinks the on-board LED once a second as a heartbeat so you can tell the running firmware is alive

## Required hardware

- 1x ESP32 dev board (DevKitC, NodeMCU-32, WROOM, S3 — anything with WiFi)
- Nothing else — uses only the on-board LED

## Required libraries

Install via **Library Manager**:

- `ElegantOTA` by Ayush Sharma

Built into the **ESP32 Arduino core** (nothing to install):

- `WiFi.h`
- `WebServer.h`

This sketch sets `#define ELEGANTOTA_USE_ASYNC_WEBSERVER 0` before including ElegantOTA, so it builds against the core `WebServer.h` — you do **not** need to install ESPAsyncWebServer.

## Setup

1. Copy `config.h.example` to `config.h` and fill in your WiFi SSID and password.
2. Select **Tools → Board → ESP32 Dev Module** (or your specific board) and the correct COM port.
3. Click **Upload** to flash this sketch once over USB.
4. Later updates go over the air: in the IDE run **Sketch → Export Compiled Binary**, then drop the resulting `.bin` (from the sketch's `build/` folder) onto the `/update` page.

## Expected output

Open **Tools → Serial Monitor**, baud rate **115200**:

```
WiFi: connecting to my-ssid .... OK, ip=192.168.1.42
HTTP server started — open http://192.168.1.42/ then /update
```

Browse to `http://192.168.1.42/`, click **Open OTA updater**, and drop in a `.bin`. During the upload you'll see:

```
OTA: update started
OTA: 65536 / 812304 bytes
OTA: 524288 / 812304 bytes
OTA: success, rebooting
```

## Troubleshooting

- **`/update` page 404s or is blank** — make sure `ElegantOTA.begin(&server)` runs *before* `server.begin()`, and that you opened `/update` (the `/` landing page just links to it).
- **Compile error about `AsyncWebServer` / `ESPAsyncWebServer.h`** — the `#define ELEGANTOTA_USE_ASYNC_WEBSERVER 0` must appear **before** `#include <ElegantOTA.h>`. Keep the include order as shipped.
- **Upload fails at the end / "Not enough space"** — the board's partition scheme needs room for two app slots. Pick an OTA-capable scheme under **Tools → Partition Scheme** (e.g. "Default 4MB with spiffs (1.2MB APP/1.5MB SPIFFS)" or "Minimal SPIFFS" for larger apps).
- **Can't reach the device IP** — confirm the IP printed in Serial and that your computer is on the same 2.4 GHz network; the ESP32 (non-S3) is 2.4 GHz only.
- **Wrong image bricks the app** — only upload a `.bin` built for this exact board/partition scheme. A bad flash just means re-uploading over USB; it won't damage the hardware.

## Security note

The `/update` page has **no authentication** as shipped — anyone who can reach the device's IP can flash arbitrary firmware. That is fine on a trusted bench network but dangerous on a shared or exposed LAN. Before deploying, add a username/password (ElegantOTA supports `setAuth()` / `begin(&server, "user", "pass")`), keep the device on an isolated VLAN, and never expose the OTA port to the public internet.

## License

MIT — see [LICENSE](LICENSE).

## Got stuck?

Drop by [fluidwire.com](https://fluidwire.com/) — we ship IoT building blocks and are happy to help.
