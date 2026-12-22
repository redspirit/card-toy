#pragma once

#include "config.h"
#include "AudioFileSourceFS.h"
#include "AudioFileSourceID3.h"
#include "AudioGeneratorMP3.h"
#include "AudioOutputI2S.h"

// ============================================================
// Состояния приложения (определяются здесь, т.к. audio.cpp
// управляет переходами между состояниями)
// ============================================================

enum class AppState : uint8_t {
    WAITING_FOR_TAG,
    PLAYING_AUDIO,
    STARTUP_SOUND
};

// Текущее состояние приложения (определяется в audio.cpp).
extern AppState appState;

// ============================================================
// Аудио-объекты (определяются в audio.cpp)
// ============================================================

extern AudioFileSourceFS audioFileObj;
extern AudioFileSourceID3 *audioID3Obj;
extern AudioGeneratorMP3 mp3Obj;
extern AudioOutputI2S audioOutputObj;

// Состояние воспроизведения (определяются в audio.cpp)
extern bool audioPipeOpen;
extern unsigned long audioStartTime;

// ============================================================
// Публичные функции
// ============================================================

// Запуск воспроизведения файла. Возвращает true при успехе.
bool startAudioFile(const char *filename);

// Остановка текущего воспроизведения.
void stopAudio();

// Запуск следующего трека в плейлисте.
bool startNextTrack();

// Завершение плейлиста, возврат в режим ожидания карты.
void finishPlaylist();

// Запуск плейлиста. description — только для диагностического вывода.
void startPlaylist(
    const char *const *playlist,
    size_t playlistSize,
    const char *description
);

// Обновление состояния декодера: обработка окончания трека, watchdog.
void updateAudio();

bool startStartupSound();
