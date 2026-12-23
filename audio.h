#pragma once

#include "config.h"
#include "AudioFileSourceFS.h"
#include "AudioFileSourceID3.h"
#include "AudioGeneratorMP3.h"
#include "AudioOutputI2S.h"

// ============================================================
// Аудио-объекты (определяются в audio.cpp)
// ============================================================

extern AudioFileSourceFS audioFileObj;
extern AudioFileSourceID3 *audioID3Obj;
extern AudioGeneratorMP3 mp3Obj;
extern AudioOutputI2S audioOutputObj;

// True, пока воспроизводится файл или очередь запускает следующий файл.
extern bool isSoundPlaying;

// ============================================================
// Публичные функции
// ============================================================

// Добавляет файл в очередь. Файл будет воспроизведён после уже поставленных.
bool addPlayingFile(const char *fileName);

// Остановка текущего воспроизведения.
void stopAudio();

// Останавливает текущий звук и удаляет все ожидающие файлы из очереди.
void stopAudioQueue();

// Обновление состояния декодера: обработка окончания трека, watchdog.
void updateAudio();
