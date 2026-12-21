#include <SPI.h>
#include <LittleFS.h>

#include "config.h"
#include "sounds.h"
#include "rfid.h"
#include "audio.h"

// ============================================================
// Глобальное состояние
// ============================================================

bool systemReady = false;

// ============================================================
// Setup
// ============================================================

void setup() {
    Serial.begin(115200);
    delay(500);

    Serial.println();
    Serial.println("================================");
    Serial.println("ESP32 RFID Audio Toy");
    Serial.println("================================");

    // RFID — SPI с кастомными пинами (не пины по умолчанию 18/19/23).
    SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI, SS_PIN);
    rfid.PCD_Init();
    Serial.println("RC522 initialized");

    // LittleFS
    if (!LittleFS.begin(false)) {
        Serial.println("ERROR: LittleFS mount failed!");
        return;
    }

    Serial.println("LittleFS mounted!");
    Serial.printf("Total: %u bytes\n", LittleFS.totalBytes());
    Serial.printf("Used: %u bytes\n", LittleFS.usedBytes());
    Serial.printf("Free: %u bytes\n",
                  LittleFS.totalBytes() - LittleFS.usedBytes());

    if (!LittleFS.exists("/sounds/unknown.mp3")) {
        Serial.println("WARNING: /sounds/unknown.mp3 not found");
    }

    systemReady = true;

    Serial.println("Waiting for RFID tag...");
}

// ============================================================
// Main loop — два чётких состояния
// ============================================================

void loop() {
    if (!systemReady) {
        return;
    }

    switch (appState) {
        case AppState::WAITING_FOR_TAG:
            // В этом состоянии только ожидаем NFC-метку.
            handleRFID();
            break;

        case AppState::PLAYING_AUDIO:
            // Во время воспроизведения RFID не опрашиваем.
            updateAudio();
            break;
    }

    // yield() + пауза для ESP32 HW watchdog и BT/WiFi стека на Core 0.
    delay(10);
}
