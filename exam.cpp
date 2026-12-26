#include "exam.h"

#include <string.h>

#include "audio.h"
#include "leds.h"
#include "resources.h"
#include "rfid.h"

static constexpr uint8_t MAX_QUESTION_REPEATS = 2;

enum class ExamState : uint8_t {
    NEED_QUESTION,
    PLAYING_QUESTION,
    WAITING_FOR_ANSWER,
    PLAYING_FEEDBACK,
    PLAYING_REPEATED_QUESTION
};

static const ExamQuestion *questions = nullptr;
static size_t questionCount = 0;
static uint8_t gameNumber = 0;
static ExamState state = ExamState::NEED_QUESTION;
static const ExamQuestion *currentQuestion = nullptr;
static size_t questionOrder[EXAM_MAX_QUESTIONS];
static size_t questionOrderPosition = 0;
static size_t previousQuestionIndex = 0;
static uint8_t wrongAnswerCount = 0;

static void shuffleQuestions(size_t previousIndex) {
    for (size_t i = 0; i < questionCount; i++) {
        questionOrder[i] = i;
    }

    for (size_t i = questionCount; i > 1; i--) {
        const size_t j = random(i);
        const size_t temp = questionOrder[i - 1];
        questionOrder[i - 1] = questionOrder[j];
        questionOrder[j] = temp;
    }

    // Не повторяем последний вопрос прошлого круга первым в новом.
    if (questionCount > 1 && questionOrder[0] == previousIndex) {
        const size_t swapIndex = 1 + random(questionCount - 1);
        const size_t temp = questionOrder[0];
        questionOrder[0] = questionOrder[swapIndex];
        questionOrder[swapIndex] = temp;
    }

    questionOrderPosition = 0;
}

static bool isCorrectAnswer(const TagUID &uid) {
    if (currentQuestion == nullptr || uid.size != RFID_UID_SIZE) {
        return false;
    }

    for (size_t i = 0;
         i < EXAM_MAX_CORRECT_ANSWERS && currentQuestion->correctAnswers[i] != nullptr;
         i++) {
        if (memcmp(uid.uidByte, currentQuestion->correctAnswers[i], RFID_UID_SIZE) == 0) {
            return true;
        }
    }
    return false;
}

static void queueNextQuestion() {
    if (questions == nullptr || questionCount == 0 || questionCount > EXAM_MAX_QUESTIONS) {
        Serial.printf("ERROR: No questions configured for game %u\n",
                      static_cast<unsigned>(gameNumber));
        return;
    }

    if (questionOrderPosition >= questionCount) {
        shuffleQuestions(previousQuestionIndex);
    }

    const size_t questionIndex = questionOrder[questionOrderPosition++];
    previousQuestionIndex = questionIndex;
    currentQuestion = &questions[questionIndex];
    wrongAnswerCount = 0;

    Serial.printf("Game %u: playing question %u\n",
                  static_cast<unsigned>(gameNumber),
                  static_cast<unsigned>(questionIndex + 1));

    state = ExamState::PLAYING_QUESTION;
    bool queuedAny = false;
    for (size_t i = 0;
         i < EXAM_MAX_QUESTION_SOUNDS && currentQuestion->soundFiles[i] != nullptr;
         i++) {
        queuedAny = addPlayingFile(currentQuestion->soundFiles[i]) || queuedAny;
    }

    if (!queuedAny) {
        Serial.println("ERROR: Question has no playable audio files");
        state = ExamState::NEED_QUESTION;
    }
}

void startExam(const ExamQuestion *examQuestions, size_t examQuestionCount,
               uint8_t examGameNumber) {
    questions = examQuestions;
    questionCount = examQuestionCount;
    gameNumber = examGameNumber;
    currentQuestion = nullptr;
    wrongAnswerCount = 0;
    questionOrderPosition = questionCount;
    previousQuestionIndex = questionCount;

    if (questions == nullptr || questionCount == 0 || questionCount > EXAM_MAX_QUESTIONS) {
        Serial.printf("ERROR: Invalid question list for game %u (count=%u, max=%u)\n",
                      static_cast<unsigned>(gameNumber),
                      static_cast<unsigned>(questionCount),
                      static_cast<unsigned>(EXAM_MAX_QUESTIONS));
        state = ExamState::NEED_QUESTION;
        return;
    }

    shuffleQuestions(questionCount);
    state = ExamState::NEED_QUESTION;
}

void updateExam() {
    // Основной цикл вызывает updateExam только когда очередь звука пуста.
    switch (state) {
        case ExamState::NEED_QUESTION:
            queueNextQuestion();
            return;

        case ExamState::PLAYING_QUESTION:
            state = ExamState::WAITING_FOR_ANSWER;
            Serial.printf("Game %u: waiting for tag answer\n",
                          static_cast<unsigned>(gameNumber));
            return;

        case ExamState::WAITING_FOR_ANSWER: {
            TagUID uid;
            if (!readTagUID(uid)) {
                return;
            }

            Serial.printf("Game %u answer UID: ", static_cast<unsigned>(gameNumber));
            printTagUID(uid);
            Serial.println();

            if (isCorrectAnswer(uid)) {
                Serial.printf("Game %u: correct answer\n", static_cast<unsigned>(gameNumber));
                flashGreenLed();
                addPlayingFile(SOUND_YES);
                addPlayingFile(SOUND_RIGHT_ANSWER);
                state = ExamState::PLAYING_FEEDBACK;
                return;
            }

            wrongAnswerCount++;
            flashRedLed();
            Serial.printf("Game %u: wrong answer (%u/%u)\n",
                          static_cast<unsigned>(gameNumber),
                          static_cast<unsigned>(wrongAnswerCount),
                          static_cast<unsigned>(MAX_QUESTION_REPEATS));
            addPlayingFile(SOUND_NO);
            addPlayingFile(SOUND_WRONG_ANSWER);

            if (wrongAnswerCount <= MAX_QUESTION_REPEATS) {
                addPlayingFile(SOUND_REPEAT_QUESTION);
                for (size_t i = 0;
                     i < EXAM_MAX_QUESTION_SOUNDS &&
                     currentQuestion->soundFiles[i] != nullptr;
                     i++) {
                    addPlayingFile(currentQuestion->soundFiles[i]);
                }
                state = ExamState::PLAYING_REPEATED_QUESTION;
            } else {
                state = ExamState::PLAYING_FEEDBACK;
            }
            return;
        }

        case ExamState::PLAYING_FEEDBACK:
            state = ExamState::NEED_QUESTION;
            return;

        case ExamState::PLAYING_REPEATED_QUESTION:
            state = ExamState::WAITING_FOR_ANSWER;
            Serial.printf("Game %u: waiting for tag answer again\n",
                          static_cast<unsigned>(gameNumber));
            return;
    }
}
