# Documentation - ESP32-C3 SuperMini Hardware Test

## Table of Contents

1. [Board Overview](#board-overview)
2. [PlatformIO Configuration](#platformio-configuration)
3. [Code Walkthrough](#code-walkthrough)
4. [Common Issues and Solutions](#common-issues-and-solutions)

---

## Board Overview

The **ESP32-C3 SuperMini** is a compact development board ("stamp-sized") based on Espressif's ESP32-C3 chip.

### Key Specifications

| Feature         | Value                        |
|-----------------|------------------------------|
| CPU             | RISC-V single-core, 160 MHz |
| RAM             | 400 KB                       |
| Flash           | 4 MB                         |
| WiFi            | 802.11 b/g/n (2.4 GHz)      |
| Bluetooth       | BLE 5.0                      |
| USB             | Native USB-C (CDC)           |
| Logic level     | 3.3V                         |

### Relevant Pinout

| Function       | GPIO | Notes                                       |
|----------------|------|---------------------------------------------|
| Built-in LED   | 8    | Active low (LOW = on, HIGH = off)           |
| BOOT button    | 9    | Active low with internal pull-up            |

### The BOOT Button

The BOOT button serves a **dual purpose**:

- **At power-on/reset**: if held while the board starts, it puts the chip into **download mode** (flash mode). This is used to upload firmware via USB when the normal upload fails.
- **During normal operation**: it has no built-in function. It is connected to GPIO9 and can be used as a regular button in user code.

### The Built-in LED and Active-Low Logic

The SuperMini's blue LED is connected to GPIO8 with **active-low** logic:

- `digitalWrite(LED_PIN, LOW)` → LED **on**
- `digitalWrite(LED_PIN, HIGH)` → LED **off**

This is the opposite of what you might intuitively expect. The reason is that the LED is wired between VCC and the GPIO pin: when the pin goes LOW, current flows from VCC through the LED to the pin, turning it on.

---

## PlatformIO Configuration

### platformio.ini

```ini
[env:esp32-c3-supermini]
platform = espressif32
board = esp32-c3-devkitc-02
framework = arduino
monitor_speed = 115200

build_flags =
    -DARDUINO_USB_CDC_ON_BOOT=1
    -DARDUINO_USB_MODE=1
```

### Parameter Explanation

#### Board: `esp32-c3-devkitc-02`

There is no specific "SuperMini" board in the PlatformIO catalog. The `esp32-c3-devkitc-02` is Espressif's official DevKit based on the same chip and is **fully compatible** with the SuperMini. It shares the same flash size (4MB), the same chip, and the same pin configuration.

#### Framework: `arduino`

We use the Arduino framework (based on Espressif's `arduino-esp32`) because it is the simplest and best documented. The alternative would be ESP-IDF, Espressif's native framework, which offers more control but is significantly more complex.

#### Build Flags

- **`-DARDUINO_USB_CDC_ON_BOOT=1`**: Enables the USB CDC (Communications Device Class) serial port at boot. Without this flag, the `Serial` object **is not declared** and the code won't compile. This happens because the ESP32-C3 does not have an external USB-to-UART chip (like the CP2102 or CH340): the serial port goes directly through the chip's native USB, which must be explicitly enabled.

- **`-DARDUINO_USB_MODE=1`**: Configures the USB mode. Together with the previous flag, it ensures that `Serial` points to the chip's native USB-CDC port.

#### Monitor Speed: `115200`

Standard baud rate for serial monitoring. It must match the value used in `Serial.begin()` in the code.

---

## Code Walkthrough

### General Structure

The program follows the standard Arduino model with two functions:

- **`setup()`**: runs once at startup
- **`loop()`**: runs continuously after setup

### Includes and Definitions

```cpp
#include <Arduino.h>     // Base Arduino framework
#include <WiFi.h>        // arduino-esp32 WiFi library
#include "credentials.h" // SSID and password (local file, not committed)

#define LED_PIN    8      // Built-in LED
#define BUTTON_PIN 9      // BOOT button
```

`credentials.h` is a separate file containing the `WIFI_SSID` and `WIFI_PASSWORD` macros. This approach allows you to:
- Keep credentials out of the Git repository (the file is in `.gitignore`)
- Change credentials without modifying the source code

### Global Variables

```cpp
bool ledState = false;
unsigned long lastPress = 0;
```

- `ledState`: tracks the current LED state (on/off)
- `lastPress`: timestamp of the last button press, used for debouncing

### setup() - Initialization

#### Serial

```cpp
Serial.begin(115200);
delay(1000);
```

Initializes serial communication at 115200 baud. The `delay(1000)` gives the serial monitor time to connect before the program starts printing. Without this delay, the first messages might be lost because the monitor isn't ready yet.

#### GPIO

```cpp
pinMode(LED_PIN, OUTPUT);
digitalWrite(LED_PIN, HIGH); // off (active low)
pinMode(BUTTON_PIN, INPUT_PULLUP);
```

- The LED is configured as output and immediately **turned off** (HIGH = off, active-low logic)
- The button is configured as input with **internal pull-up**: reads HIGH when not pressed, LOW when pressed

#### WiFi Connection

```cpp
WiFi.mode(WIFI_STA);
WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
}
```

- `WIFI_STA` (Station Mode): the chip connects to an existing access point (your home network). The alternative would be `WIFI_AP` where the chip creates its own network.
- The `while` loop blocks execution until the connection is established, printing a dot every half second as visual feedback.

#### Post-Connection Feedback

```cpp
Serial.println(WiFi.localIP());
Serial.printf("RSSI: %d dBm\n", WiFi.RSSI());
digitalWrite(LED_PIN, LOW); // LED on
```

- **Local IP**: the address assigned by the router via DHCP
- **RSSI** (Received Signal Strength Indicator): signal strength in dBm. Typical values:
  - -30 to -50: excellent signal
  - -50 to -70: good signal
  - -70 to -80: weak signal
  - below -80: very weak signal
- The LED turns on as visual confirmation of a successful connection

### loop() - Button Handling

```cpp
void loop() {
    if (digitalRead(BUTTON_PIN) == LOW && (millis() - lastPress) > 200) {
        lastPress = millis();
        ledState = !ledState;
        digitalWrite(LED_PIN, ledState ? HIGH : LOW);
        Serial.printf("Button pressed! LED %s\n", ledState ? "OFF" : "ON");
    }
}
```

#### Debouncing

When you press a mechanical button, the metal contact "bounces" for a few milliseconds, generating a rapid series of on/off signals before settling. Without debouncing, a single press would be read as multiple presses.

The solution used here is **time-based debouncing**: after each press, further presses are ignored for 200ms. This value is generous (typical mechanical bounce lasts 5-20ms) but ensures clean behavior even with low-quality buttons.

#### LED Toggle

`ledState ? HIGH : LOW` takes advantage of the LED's inverted logic:
- `ledState = true` → `HIGH` → LED **off**
- `ledState = false` → `LOW` → LED **on**

The serial message reports the human-readable state ("ON"/"OFF") accordingly.

---

## Common Issues and Solutions

### `Serial` Not Declared (Compilation Error)

**Error**: `'Serial' was not declared in this scope`

**Cause**: the build flags for USB CDC are missing.

**Solution**: make sure `platformio.ini` contains:
```ini
build_flags =
    -DARDUINO_USB_CDC_ON_BOOT=1
    -DARDUINO_USB_MODE=1
```

### No Output on Serial Monitor

**Cause**: the monitor connects after `setup()` has already printed everything.

**Solution**: press the **RESET** button on the board with the Serial Monitor already open. The chip reboots and prints everything from the beginning.

### Upload Fails / Board Not Recognized

**Solution**: enter flash mode manually:
1. Hold **BOOT**
2. Press and release **RESET** (or unplug and replug USB)
3. Release **BOOT**
4. Retry the upload

### LED On Immediately at Boot

**Cause**: GPIO8 defaults to LOW, which on the SuperMini means LED on.

**Solution**: force HIGH on the pin as early as possible in setup:
```cpp
pinMode(LED_PIN, OUTPUT);
digitalWrite(LED_PIN, HIGH); // force off
```

### Button Not Responding

**Possible causes**:
- Faulty debounce logic (the button triggers but the code doesn't detect it)
- GPIO9 not configured as `INPUT_PULLUP`

**Solution**: verify that `pinMode(BUTTON_PIN, INPUT_PULLUP)` is present in setup.
