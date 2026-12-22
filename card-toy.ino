#include <SPI.h>
#include <LittleFS.h>

#include "config.h"
#include "sounds.h"
#include "rfid.h"
#include "audio.h"
#include "game_mode.h"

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
        ? "/voice/start_mode_1.mp3"
        : "/voice/start_mode_2.mp3";

    Serial.printf("Game mode changed: %s\n", modeName);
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

    // По умолчанию запускаемся в режиме обучения.
    Serial.println("Game mode: Training");
    addPlayingFile("/sounds/start.mp3");
    addPlayingFile("/voice/start_mode_1.mp3");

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

    if (isSoundPlaying) {
        // Пока воспроизводится звук, RFID не опрашиваем.
        updateAudio();
    } else if (gameMode == GameMode::TRAINING) {
        // В экзаменационном режиме чтение меток пока не реализовано.
        handleRFID();
    }

    delay(10);
}
