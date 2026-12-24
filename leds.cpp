#include "leds.h"

#include <Arduino.h>

#include "config.h"

namespace {
struct LedTimer {
    uint8_t pin;
    bool active;
    unsigned long startedAt;
};

LedTimer redLed = {RED_LED_PIN, false, 0};
LedTimer greenLed = {GREEN_LED_PIN, false, 0};
LedTimer orangeLed = {ORANGE_LED_PIN, false, 0};

void startFlash(LedTimer &led) {
    digitalWrite(led.pin, HIGH);
    led.startedAt = millis();
    led.active = true;
}

void updateFlash(LedTimer &led, unsigned long now) {
    const unsigned long duration = led.pin == ORANGE_LED_PIN
        ? ORANGE_LED_FLASH_DURATION_MS
        : LED_FLASH_DURATION_MS;

    if (led.active && now - led.startedAt >= duration) {
        digitalWrite(led.pin, LOW);
        led.active = false;
    }
}
} // namespace

void initLeds() {
    pinMode(RED_LED_PIN, OUTPUT);
    pinMode(GREEN_LED_PIN, OUTPUT);
    pinMode(ORANGE_LED_PIN, OUTPUT);
    digitalWrite(RED_LED_PIN, LOW);
    digitalWrite(GREEN_LED_PIN, LOW);
    digitalWrite(ORANGE_LED_PIN, LOW);
}

void flashGreenLed() {
    startFlash(greenLed);
}

void flashRedLed() {
    startFlash(redLed);
}

void flashOrangeLed() {
    startFlash(orangeLed);
}

void updateLeds() {
    const unsigned long now = millis();
    updateFlash(redLed, now);
    updateFlash(greenLed, now);
    updateFlash(orangeLed, now);
}
