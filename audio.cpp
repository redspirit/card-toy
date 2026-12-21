#include "audio.h"
#include "sounds.h"
#include <LittleFS.h>

// ============================================================
// Аудио-объекты (определяются здесь, заголовочный файл — extern)
// ============================================================

AudioFileSourceFS audioFileObj(LittleFS, "");
AudioFileSourceID3 *audioID3Obj = nullptr;
AudioGeneratorMP3 mp3Obj;
AudioOutputI2S audioOutputObj;

AppState appState = AppState::WAITING_FOR_TAG;
bool audioPipeOpen = false;
unsigned long audioStartTime = 0;

// Текущий плейлист и индекс воспроизводимого файла.
static const char *const *activePlaylist = nullptr;
static size_t activePlaylistSize = 0;
static size_t activeTrackIndex = 0;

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
