#include <SPI.h>
#include <MFRC522.h>
#include <LittleFS.h>
#include <string.h>

#include "AudioFileSourceFS.h"
#include "AudioFileSourceID3.h"
#include "AudioGeneratorMP3.h"
#include "AudioOutputI2S.h"

// ============================================================
// RFID RC522
// ============================================================

#define RST_PIN  2
#define SS_PIN   5

#define SPI_SCK  6
#define SPI_MISO 1
#define SPI_MOSI 7

MFRC522 rfid(SS_PIN, RST_PIN);

// ============================================================
// MAX98357A / I2S
// ============================================================

#define I2S_DOUT 40
#define I2S_BCLK 41
#define I2S_LRC  42

constexpr float AUDIO_GAIN = 0.5f;

// Файл, который воспроизводится для неизвестной метки.
const char *const UNKNOWN_PLAYLIST[] = {
    "/sounds/unknown.mp3"
};

// ============================================================
// UID → плейлист
// ============================================================

const byte UID_TAG_1[] = {0x00, 0x25, 0x71, 0x56};  // 00 25 71 56
const byte UID_TAG_2[] = {0xB6, 0x71, 0x7F, 0xDC};  // B6 71 7F DC
const byte UID_TAG_3[] = {0x53, 0x14, 0x40, 0x9C, 0x24, 0x00, 0x01}; // 53 14 40 9C 24 00 01

// Для одной метки можно указать один или несколько файлов.
// Файлы будут воспроизводиться последовательно в порядке массива.
const char *const TAG_1_PLAYLIST[] = {
    "/sounds/o1.mp3"
    // Для последовательного воспроизведения добавь следующие файлы:
    // , "/sounds/o1_part2.mp3"
    // , "/sounds/o1_part3.mp3"
};

const char *const TAG_2_PLAYLIST[] = {
    "/sounds/o2.mp3"
};

const char *const TAG_3_PLAYLIST[] = {
    "/sounds/o3.mp3"
};


struct TagMapping {
    const byte *uid;
    size_t uidSize;
    const char *const *playlist;
    size_t playlistSize;
};

const TagMapping TAG_MAPPINGS[] = {
    {
        UID_TAG_1,
        sizeof(UID_TAG_1),
        TAG_1_PLAYLIST,
        sizeof(TAG_1_PLAYLIST) / sizeof(TAG_1_PLAYLIST[0])
    },
    {
        UID_TAG_2,
        sizeof(UID_TAG_2),
        TAG_2_PLAYLIST,
        sizeof(TAG_2_PLAYLIST) / sizeof(TAG_2_PLAYLIST[0])
    },
    {
        UID_TAG_3,
        sizeof(UID_TAG_3),
        TAG_3_PLAYLIST,
        sizeof(TAG_3_PLAYLIST) / sizeof(TAG_3_PLAYLIST[0])
    }
};

const size_t TAG_MAPPINGS_COUNT =
    sizeof(TAG_MAPPINGS) / sizeof(TAG_MAPPINGS[0]);

// ============================================================
// Состояния приложения
// ============================================================

enum class AppState : uint8_t {
    WAITING_FOR_TAG,
    PLAYING_AUDIO
};

AppState appState = AppState::WAITING_FOR_TAG;
bool systemReady = false;

// Текущий плейлист и индекс воспроизводимого файла.
const char *const *activePlaylist = nullptr;
size_t activePlaylistSize = 0;
size_t activeTrackIndex = 0;

// ============================================================
// Аудио-объекты (статические, кроме AudioFileSourceID3)
// ============================================================

static AudioFileSourceFS audioFileObj(LittleFS, "");
static AudioFileSourceID3 *audioID3Obj = nullptr;
static AudioGeneratorMP3 mp3Obj;
static AudioOutputI2S audioOutputObj;

static bool audioPipeOpen = false;

// ============================================================
// RFID debounce — защита от двойного срабатывания
// ============================================================

static bool tagJustRead = false;
static unsigned long lastTagReadTime = 0;
constexpr unsigned long RFID_DEBOUNCE_MS = 3000;

// ============================================================
// MP3 watchdog — защита от зависания декодера
// ============================================================

static unsigned long audioStartTime = 0;
constexpr unsigned long MP3_WATCHDOG_MS = 60000; // 60 сек

// ============================================================
// RFID helpers
// ============================================================

void printHex(const byte *buffer, byte bufferSize) {
    char buf[3 * bufferSize + 1];
    size_t idx = 0;
    for (byte i = 0; i < bufferSize; i++) {
        idx += sprintf(buf + idx, "%02X", buffer[i]);
        if (i + 1 < bufferSize) {
            buf[idx++] = ' ';
        }
    }
    buf[idx] = '\0';
    Serial.print(buf);
}

const TagMapping *findTagMapping(const MFRC522::Uid &cardUid) {
    for (size_t i = 0; i < TAG_MAPPINGS_COUNT; i++) {
        const TagMapping &mapping = TAG_MAPPINGS[i];

        // Сравниваем и длину UID, и все его байты.
        if (cardUid.size == mapping.uidSize &&
            memcmp(cardUid.uidByte, mapping.uid, mapping.uidSize) == 0) {
            return &mapping;
        }
    }

    return nullptr;
}

// ============================================================
// Audio helpers
// ============================================================

void stopAudio() {
    if (audioPipeOpen) {
        if (mp3Obj.isRunning()) {
            mp3Obj.stop();
        }
        audioPipeOpen = false;
    }

    delete audioID3Obj;
    audioID3Obj = nullptr;

    audioFileObj.close();
}

bool startAudioFile(const char *filename) {
    stopAudio();

    Serial.printf("Opening audio: %s\n", filename);

    if (!audioFileObj.open(filename)) {
        Serial.printf("ERROR: Cannot open audio file: %s\n", filename);
        return false;
    }

    Serial.printf("Audio file size: %u bytes\n", audioFileObj.getSize());

    audioID3Obj = new AudioFileSourceID3(&audioFileObj);

    audioOutputObj.SetPinout(I2S_BCLK, I2S_LRC, I2S_DOUT);
    audioOutputObj.SetGain(AUDIO_GAIN);

    if (!mp3Obj.begin(audioID3Obj, &audioOutputObj)) {
        Serial.printf("ERROR: MP3 decoder initialization failed: %s\n", filename);
        audioFileObj.close();
        return false;
    }

    audioPipeOpen = true;
    audioStartTime = millis();
    Serial.printf("Now playing: %s\n", filename);
    return true;
}

// Пытается запустить следующий файл. Отсутствующие или повреждённые
// файлы пропускаются, остальные элементы плейлиста продолжают играть.
bool startNextTrack() {
    while (activeTrackIndex < activePlaylistSize) {
        const char *filename = activePlaylist[activeTrackIndex];

        if (startAudioFile(filename)) {
            return true;
        }

        Serial.printf("Skipping audio file: %s\n", filename);
        activeTrackIndex++;
    }

    return false;
}

void finishPlaylist() {
    stopAudio();

    activePlaylist = nullptr;
    activePlaylistSize = 0;
    activeTrackIndex = 0;

    appState = AppState::WAITING_FOR_TAG;
    Serial.println("Playlist finished. Waiting for RFID tag...");
}

void startPlaylist(
    const char *const *playlist,
    size_t playlistSize,
    const char *description
) {
    stopAudio();

    activePlaylist = playlist;
    activePlaylistSize = playlistSize;
    activeTrackIndex = 0;
    appState = AppState::PLAYING_AUDIO;

    Serial.printf("Starting playlist: %s (%u file(s))\n",
                  description,
                  static_cast<unsigned>(playlistSize));

    if (!startNextTrack()) {
        Serial.println("ERROR: No playable files in playlist");
        finishPlaylist();
    }
}

void updateAudio() {
    if (appState != AppState::PLAYING_AUDIO) {
        return;
    }

    if (!audioPipeOpen) {
        return;
    }

    // MP3 watchdog — если декодер "завис" без прогресса > 60 сек,
    // принудительно переходим к следующему треку.
    if (mp3Obj.isRunning() &&
        (millis() - audioStartTime) > MP3_WATCHDOG_MS) {
        Serial.println("MP3 watchdog: track stalled, skipping");
        stopAudio();
        activeTrackIndex++;
        if (!startNextTrack()) {
            finishPlaylist();
        }
        return;
    }

    // true — декодер ещё воспроизводит текущий файл.
    if (mp3Obj.loop()) {
        return;
    }

    Serial.println("Audio track finished");
    stopAudio();
    activeTrackIndex++;

    // Текущий файл закончился: запускаем следующий.
    if (!startNextTrack()) {
        finishPlaylist();
    }
}

// ============================================================
// Обработка RFID
// ============================================================

void handleRFID() {
    // Debounce: если карта только что прочитана — пропускаем.
    if (tagJustRead) {
        if ((millis() - lastTagReadTime) < RFID_DEBOUNCE_MS) {
            return;
        }
        tagJustRead = false;
    }

    if (!rfid.PICC_IsNewCardPresent()) {
        return;
    }

    if (!rfid.PICC_ReadCardSerial()) {
        return;
    }

    Serial.println();
    Serial.println("========== RFID CARD ==========");

    Serial.print("UID: ");
    printHex(rfid.uid.uidByte, rfid.uid.size);
    Serial.println();

    Serial.printf("UID size: %u bytes\n", rfid.uid.size);

    // Ищем UID в таблице сопоставлений.
    const TagMapping *mapping = findTagMapping(rfid.uid);

    // Завершаем обмен с картой до запуска аудио.
    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();

    Serial.println("===============================");

    if (mapping != nullptr) {
        Serial.println("Known tag detected");

        // Находим имя плейлиста только для диагностического вывода.
        size_t mappingIndex = mapping - TAG_MAPPINGS;
        Serial.printf("Mapping index: %u\n",
                      static_cast<unsigned>(mappingIndex));

        startPlaylist(
            mapping->playlist,
            mapping->playlistSize,
            "known tag"
        );
    } else {
        Serial.println("Unknown tag detected");

        startPlaylist(
            UNKNOWN_PLAYLIST,
            sizeof(UNKNOWN_PLAYLIST) / sizeof(UNKNOWN_PLAYLIST[0]),
            "unknown tag"
        );
    }

    // Ставим debounce-флаг, чтобы не прочитать ту же карту повторно.
    tagJustRead = true;
    lastTagReadTime = millis();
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
    appState = AppState::WAITING_FOR_TAG;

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
