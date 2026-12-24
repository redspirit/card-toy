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

// Индикаторы ответа игры (не пересекаются с I2S).
#define RED_LED_PIN   38
#define GREEN_LED_PIN 39
#define ORANGE_LED_PIN 37

// ============================================================
// Настройки
// ============================================================

constexpr float AUDIO_GAIN        = 0.9f; // от 0 до 1
constexpr unsigned long LED_FLASH_DURATION_MS = 500;
constexpr unsigned long ORANGE_LED_FLASH_DURATION_MS = 200;
constexpr unsigned long BUTTON_DEBOUNCE_MS = 30;
constexpr unsigned long RFID_DEBOUNCE_MS  = 1000;
constexpr unsigned long MP3_WATCHDOG_MS   = 60000; // 60 сек
