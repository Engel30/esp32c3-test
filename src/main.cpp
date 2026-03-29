#include <Arduino.h>
#include <WiFi.h>
#include "credentials.h"

#define LED_PIN    8
#define BUTTON_PIN 9

bool ledState = false;
unsigned long lastPress = 0;

void setup() {
    Serial.begin(115200);
    delay(1000);

    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, HIGH); // off (active low)
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    // --- Hello World ---
    Serial.println("=========================");
    Serial.println("  ESP32-C3 SuperMini");
    Serial.println("  Hello World!");
    Serial.println("=========================");

    // --- WiFi ---
    Serial.printf("Connecting to %s", WIFI_SSID);
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println(" OK!");
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
    Serial.printf("RSSI: %d dBm\n", WiFi.RSSI());

    // LED on = connected
    digitalWrite(LED_PIN, LOW); // active low on SuperMini
    Serial.println("\nPress BOOT button to toggle LED");
}

void loop() {
    if (digitalRead(BUTTON_PIN) == LOW && (millis() - lastPress) > 200) {
        lastPress = millis();
        ledState = !ledState;
        digitalWrite(LED_PIN, ledState ? HIGH : LOW);
        Serial.printf("Button pressed! LED %s\n", ledState ? "OFF" : "ON");
    }
}
