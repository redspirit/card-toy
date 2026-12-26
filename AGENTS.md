# Repository notes

- This is a single Arduino IDE sketch for ESP32-S3, not a PlatformIO project. Verify changes with `arduino-cli compile --fqbn esp32:esp32:esp32s3 .`; the local Arduino environment must have ESP8266Audio, MFRC522, and NimBLE-Arduino installed.
- `card-toy.ino` owns setup, loop, and game-mode selection. `game1.cpp` implements training; `game2.cpp` and `game3.cpp` are thin exam-mode wrappers around shared logic in `exam.cpp`. Keep the exam question tables in `questions.cpp`; all tag input must go through `readTagUID()` in `rfid.cpp` so RFID and BLE share gameplay handling.
- Audio files under `data/` are LittleFS assets; paths and UID-to-sound mappings are declared in `resources.h`. Keep asset paths and those mappings in sync.
- BLE uses NimBLE-Arduino 2.6.1: Flipper must advertise service `28e28c01-48c1-49d7-b39e-68b258ad4f22`; UID characteristic is `28e28c02-48c1-49d7-b39e-68b258ad4f22` and uses indications. Packet format is version `0x01`, 2-byte little-endian event number, 1-byte UID length, then UID bytes. BLE callbacks should enqueue UIDs; game logic runs from the main loop.
- Pin assignments, RFID debounce, audio gain, and watchdog timings are centralized in `config.h`; check pin overlap before changing wiring settings.
