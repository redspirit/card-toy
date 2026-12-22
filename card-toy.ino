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

static bool buttonLastReading = HIGH;
static bool buttonStableState = HIGH;
static unsigned long buttonLastChangeTime = 0;

void onButtonReleased() {
    Serial.println("Button released: change game mode");
}

void handleButton() {
    const bool reading = digitalRead(BUTTON_PIN);

    if (reading != buttonLastReading) {
        buttonLastChangeTime = millis();
        buttonLastReading = reading;
    }

    if (millis() - buttonLastChangeTime >= BUTTON_DEBOUNCE_MS &&
        reading != buttonStableState) {
        buttonStableState = reading;

        // При INPUT_PULLUP нажатие дает LOW, отпускание — HIGH.
        if (buttonStableState == HIGH) {
            onButtonReleased();
        }
    }
}

// ============================================================
// Setup
// ============================================================

void setup() {
    appState = AppState::STARTUP_SOUND;
    Serial.begin(115200);
    delay(500);

    Serial.println();
    Serial.println("================================");
    Serial.println("ESP32 RFID Audio Toy");
    Serial.println("================================");

    pinMode(BUTTON_PIN, INPUT_PULLUP);
    buttonLastReading = digitalRead(BUTTON_PIN);
    buttonStableState = buttonLastReading;
    buttonLastChangeTime = millis();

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

    startStartupSound();

    systemReady = true;

    Serial.println("System initialized");
}

// ============================================================
// Main loop — два чётких состояния
// ============================================================

void loop() {
    handleButton();

    if (!systemReady) {
        return;
    }

    switch (appState) {

        case AppState::STARTUP_SOUND:
            // Стартовая мелодия. RFID пока не опрашиваем.
            updateAudio();
            break;

        case AppState::WAITING_FOR_TAG:
            // Ожидаем RFID-метку.
            handleRFID();
            break;

        case AppState::PLAYING_AUDIO:
            // Воспроизводим плейлист.
            updateAudio();
            break;
    }

    delay(10);
}
