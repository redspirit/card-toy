#pragma once

// Инициализировать выводы светодиодов до их использования.
void initLeds();

// Включает соответствующий светодиод на LED_FLASH_DURATION_MS без блокировки.
void flashGreenLed();
void flashRedLed();
void flashOrangeLed();

// Обслуживает таймеры светодиодов; вызывать регулярно из loop().
void updateLeds();
