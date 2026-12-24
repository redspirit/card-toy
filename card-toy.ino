#include <SPI.h>
#include <LittleFS.h>
#include <esp_system.h>

#include "config.h"
#include "audio.h"
#include "game1.h"
#include "game2.h"
#include "game_mode.h"
#include "leds.h"
#include "resources.h"
#include "rfid.h"

// ============================================================
// Глобальное состояние
// ============================================================

bool systemReady = false;
GameMode gameMode = GameMode::TRAINING;

static bool buttonLastReading = HIGH;
static bool buttonStableState = HIGH;
static unsigned long buttonLastChangeTime = 0;

void onButtonReleased() {
    if (!systemReady) {
        return;
    }

    gameMode = (gameMode == GameMode::TRAINING)
        ? GameMode::EXAM
        : GameMode::TRAINING;

    const bool isTraining = gameMode == GameMode::TRAINING;
    const char *modeName = isTraining ? "Training" : "Exam";
    const char *introFile = isTraining
        ? SOUND_START_MODE_1
        : SOUND_START_MODE_2;

    Serial.printf("Game mode changed: %s\n", modeName);
    stopAudioQueue();
    if (!isTraining) {
        startGame2();
    }
    addPlayingFile(introFile);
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
    Serial.begin(115200);
    delay(500);

    Serial.println();
    Serial.println("================================");
    Serial.println("ESP32 RFID Audio Toy");
    Serial.println("================================");

    pinMode(BUTTON_PIN, INPUT_PULLUP);
    initLeds();
    buttonLastReading = digitalRead(BUTTON_PIN);
    buttonStableState = buttonLastReading;
    buttonLastChangeTime = millis();
    randomSeed(esp_random());

    // RFID — SPI с кастомными пинами (не пины по умолчанию 18/19/23).
    SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI, SS_PIN);
    initRFID();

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

    // По умолчанию запускаемся в режиме обучения.
    Serial.println("Game mode: Training");
    addPlayingFile(SOUND_STARTUP);
    addPlayingFile(SOUND_START_MODE_1);

    systemReady = true;

    Serial.println("System initialized");
}

// ============================================================
// Main loop — два чётких состояния
// ============================================================

void loop() {
    handleButton();
    updateLeds();

    if (!systemReady) {
        return;
    }

    if (isSoundPlaying) {
        updateAudio();
    } else if (gameMode == GameMode::TRAINING) {
        updateGame1();
    } else if (gameMode == GameMode::EXAM) {
        updateGame2();
    }

    delay(10);
}
