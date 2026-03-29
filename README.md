# ESP32-C3 SuperMini - Hardware Test

Minimal firmware to verify that an **ESP32-C3 SuperMini** board is working correctly. Flash, run, and in a few seconds you know if the chip is OK.

With a single upload it tests:
- **USB Serial** - prints "Hello World" on the native CDC port
- **WiFi** - connects to a network, shows IP and signal strength (RSSI)
- **Built-in LED** (GPIO8) - turns on when WiFi connection succeeds
- **BOOT button** (GPIO9) - toggles the LED on/off with each press

## Requirements

- [VS Code](https://code.visualstudio.com/) with the [PlatformIO IDE](https://platformio.org/install/ide?install=vscode) extension
- An **ESP32-C3 SuperMini** connected via USB-C

PlatformIO automatically downloads the toolchain and dependencies on the first build.

## Quick Start

### 1. Clone and configure WiFi credentials

```bash
git clone https://github.com/Engel30/esp32c3-test.git
cd esp32c3-test
cp include/credentials.h.example include/credentials.h
```

Edit `include/credentials.h` with your SSID and password:

```c
#define WIFI_SSID     "Your_SSID"
#define WIFI_PASSWORD "Your_Password"
```

> **Note:** `credentials.h` is in `.gitignore` and will never be committed.

### 2. Build and Upload

1. Open the project folder in VS Code
2. Click **Build** (checkmark icon) to compile
3. Click **Upload** (arrow icon) to flash the board
4. Open the **Serial Monitor** (plug icon) at **115200 baud**

### 3. Verify

If everything works you should see:

```
=========================
  ESP32-C3 SuperMini
  Hello World!
=========================
Connecting to MyWiFi... OK!
IP: 192.168.1.42
RSSI: -45 dBm

Press BOOT button to toggle LED
```

The blue LED turns on when WiFi connects. Press the BOOT button to verify it toggles on/off.

## Troubleshooting

| Problem | Solution |
|---------|----------|
| `Serial` not declared | Make sure `build_flags` in `platformio.ini` contains `-DARDUINO_USB_CDC_ON_BOOT=1` |
| No serial output | Press **RESET** with the Serial Monitor already open |
| Upload fails | Hold **BOOT** → press **RESET** → release **BOOT** → retry upload |
| LED on immediately | Normal if firmware is not flashed yet; after flashing it only turns on after WiFi connects |

## Project Structure

```
├── platformio.ini              # PlatformIO configuration (board, flags)
├── include/
│   ├── credentials.h.example   # WiFi credentials template
│   └── credentials.h           # Your credentials (gitignored)
├── src/
│   └── main.cpp                # Firmware source
└── docs/
    └── DOCUMENTATION.md        # Detailed code documentation
```

For an in-depth explanation of the code, configuration, and design choices, see [`docs/DOCUMENTATION.md`](docs/DOCUMENTATION.md).

## Development Environment

| Tool | Version |
|------|---------|
| PlatformIO Core | 6.x |
| Platform | espressif32 |
| Framework | Arduino |
| Board | esp32-c3-devkitc-02 (SuperMini compatible) |
