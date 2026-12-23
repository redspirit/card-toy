#pragma once

// ============================================================
// RFID RC522 — GPIO
// ============================================================

#define RST_PIN  2
#define SS_PIN   5

#define SPI_SCK  6
#define SPI_MISO 1
#define SPI_MOSI 7

// Кнопка подключена между GPIO и GND.
#define BUTTON_PIN 4

// ============================================================
// MAX98357A / I2S — GPIO
// ============================================================

#define I2S_DOUT 40
#define I2S_BCLK 41
#define I2S_LRC  42

// ============================================================
// Настройки
// ============================================================

constexpr float AUDIO_GAIN        = 1.0f; // Максимальный уровень без цифрового усиления.
constexpr unsigned long BUTTON_DEBOUNCE_MS = 30;
constexpr unsigned long RFID_DEBOUNCE_MS  = 1000;
constexpr unsigned long MP3_WATCHDOG_MS   = 60000; // 60 сек
