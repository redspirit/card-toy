#pragma once

#include <stddef.h>
#include <stdint.h>

// Вопрос содержит списки аудио и UID-ответов, завершающиеся nullptr.
constexpr size_t EXAM_MAX_QUESTION_SOUNDS = 4;
constexpr size_t EXAM_MAX_CORRECT_ANSWERS = 4;
constexpr size_t EXAM_MAX_QUESTIONS = 64;

struct ExamQuestion {
    const char *soundFiles[EXAM_MAX_QUESTION_SOUNDS];
    const uint8_t *correctAnswers[EXAM_MAX_CORRECT_ANSWERS];
};

void startExam(const ExamQuestion *questions, size_t questionCount, uint8_t gameNumber);
void updateExam();
