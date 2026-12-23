#include "audio.h"
#include <LittleFS.h>
#include <string.h>

// ============================================================
// Аудио-объекты (определяются здесь, заголовочный файл — extern)
// ============================================================

AudioFileSourceFS audioFileObj(LittleFS, "");
AudioFileSourceID3 *audioID3Obj = nullptr;
AudioGeneratorMP3 mp3Obj;
AudioOutputI2S audioOutputObj;

bool isSoundPlaying = false;

// Кольцевая очередь хранит копии путей, поэтому вызывающий код может
// передавать в addPlayingFile() и временные строки.
static constexpr size_t AUDIO_QUEUE_CAPACITY = 32;
static constexpr size_t AUDIO_PATH_MAX_LENGTH = 96;
static char audioQueue[AUDIO_QUEUE_CAPACITY][AUDIO_PATH_MAX_LENGTH];
static size_t audioQueueHead = 0;
static size_t audioQueueCount = 0;
static unsigned long audioStartTime = 0;
static bool audioPipeOpen = false;

static bool startAudioFile(const char *filename);
static bool startNextQueuedFile();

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
    isSoundPlaying = false;
}

void stopAudioQueue() {
    stopAudio();
    audioQueueHead = 0;
    audioQueueCount = 0;
}

static bool startAudioFile(const char *filename) {
    stopAudio();

    Serial.printf("Opening audio: %s\n", filename);

    if (!audioFileObj.open(filename)) {
        Serial.printf("ERROR: Cannot open audio file: %s\n", filename);
        return false;
    }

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

static bool startNextQueuedFile() {
    while (audioQueueCount > 0) {
        const char *filename = audioQueue[audioQueueHead];
        audioQueueHead = (audioQueueHead + 1) % AUDIO_QUEUE_CAPACITY;
        audioQueueCount--;

        if (startAudioFile(filename)) {
            isSoundPlaying = true;
            return true;
        }

        Serial.printf("Skipping queued audio file: %s\n", filename);
    }

    isSoundPlaying = false;
    return false;
}

bool addPlayingFile(const char *fileName) {
    if (fileName == nullptr || fileName[0] == '\0') {
        Serial.println("ERROR: Cannot queue an empty audio filename");
        return false;
    }

    if (audioQueueCount >= AUDIO_QUEUE_CAPACITY) {
        Serial.printf("ERROR: Audio queue full, cannot add: %s\n", fileName);
        return false;
    }

    const size_t pathLength = strlen(fileName);
    if (pathLength >= AUDIO_PATH_MAX_LENGTH) {
        Serial.printf("ERROR: Audio filename is too long: %s\n", fileName);
        return false;
    }

    const size_t tail = (audioQueueHead + audioQueueCount) % AUDIO_QUEUE_CAPACITY;
    memcpy(audioQueue[tail], fileName, pathLength + 1);
    audioQueueCount++;
    Serial.printf("Queued audio: %s\n", fileName);

    if (!isSoundPlaying) {
        startNextQueuedFile();
    }

    return true;
}

void updateAudio() {
    if (!isSoundPlaying || !audioPipeOpen) {
        return;
    }

    // MP3 watchdog.
    if (mp3Obj.isRunning() &&
        (millis() - audioStartTime) > MP3_WATCHDOG_MS) {

        Serial.println("MP3 watchdog: track stalled");

        stopAudio();
        startNextQueuedFile();
        return;
    }

    // Обслуживаем декодер. Пока он работает, выходим.
    if (mp3Obj.loop()) {
        return;
    }

    Serial.println("Audio track finished");

    stopAudio();
    startNextQueuedFile();
}
