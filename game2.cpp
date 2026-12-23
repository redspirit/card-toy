#include "game2.h"

#include <MFRC522.h>
#include <string.h>

#include "audio.h"
#include "resources.h"
#include "rfid.h"

// Звуки вопроса и правильные UID указываются прямо внутри GAME2_QUESTIONS.
// Оставшиеся элементы массивов автоматически заполняются nullptr.
static const Game2Question GAME2_QUESTIONS[] = {
    {
        {SOUND_SHOW_ME, SOUND_NUM_1},
        {UID_TAG_NUM_1}
    },
    {
        {SOUND_SHOW_ME, SOUND_NUM_2},
        {UID_TAG_NUM_2}
    },
    {
        {SOUND_SHOW_ME, SOUND_NUM_3},
        {UID_TAG_NUM_3}
    },
    {
        {SOUND_SHOW_ME, SOUND_NUM_4},
        {UID_TAG_NUM_4}
    },
    {
        {SOUND_SHOW_ME, SOUND_NUM_5},
        {UID_TAG_NUM_5}
    },
    {
        {SOUND_SHOW_ME, SOUND_NUM_6},
        {UID_TAG_NUM_6}
    },
    {
        {SOUND_SHOW_ME, SOUND_NUM_7},
        {UID_TAG_NUM_7}
    },
    {
        {SOUND_SHOW_ME, SOUND_NUM_8},
        {UID_TAG_NUM_8}
    },
    {
        {SOUND_SHOW_ME, SOUND_NUM_9},
        {UID_TAG_NUM_9}
    },
    {
        {SOUND_SHOW_ME, SOUND_NUM_10},
        {UID_TAG_NUM_10}
    }
};

static constexpr size_t GAME2_QUESTION_COUNT =
    sizeof(GAME2_QUESTIONS) / sizeof(GAME2_QUESTIONS[0]);

enum class Game2State : uint8_t {
    NEED_QUESTION,
    PLAYING_QUESTION,
    WAITING_FOR_ANSWER,
    PLAYING_FEEDBACK
};

static Game2State state = Game2State::NEED_QUESTION;
static const Game2Question *currentQuestion = nullptr;
static size_t previousQuestionIndex = GAME2_QUESTION_COUNT;

static bool isCorrectAnswer(const MFRC522::Uid &uid) {
    if (currentQuestion == nullptr) {
        return false;
    }

    if (uid.size != RFID_UID_SIZE) {
        return false;
    }

    for (size_t i = 0;
         i < GAME2_MAX_CORRECT_ANSWERS && currentQuestion->correctAnswers[i] != nullptr;
         i++) {
        if (memcmp(uid.uidByte, currentQuestion->correctAnswers[i], RFID_UID_SIZE) == 0) {
            return true;
        }
    }

    return false;
}

static void queueRandomQuestion() {
    if (GAME2_QUESTION_COUNT == 0) {
        Serial.println("ERROR: No questions configured for game 2");
        return;
    }

    size_t questionIndex = random(GAME2_QUESTION_COUNT);
    if (GAME2_QUESTION_COUNT > 1 && questionIndex == previousQuestionIndex) {
        questionIndex = (questionIndex + 1) % GAME2_QUESTION_COUNT;
    }

    previousQuestionIndex = questionIndex;
    currentQuestion = &GAME2_QUESTIONS[questionIndex];

    Serial.printf("Game 2: playing question %u\n",
                  static_cast<unsigned>(questionIndex + 1));

    state = Game2State::PLAYING_QUESTION;
    bool queuedAny = false;
    for (size_t i = 0;
         i < GAME2_MAX_QUESTION_SOUNDS && currentQuestion->soundFiles[i] != nullptr;
         i++) {
        queuedAny = addPlayingFile(currentQuestion->soundFiles[i]) || queuedAny;
    }

    if (!queuedAny) {
        Serial.println("ERROR: Question has no playable audio files");
        state = Game2State::NEED_QUESTION;
    }
}

void startGame2() {
    currentQuestion = nullptr;
    previousQuestionIndex = GAME2_QUESTION_COUNT;
    state = Game2State::NEED_QUESTION;
}

void updateGame2() {
    // Main loop вызывает updateGame2 только когда очередь звука пуста.
    switch (state) {
        case Game2State::NEED_QUESTION:
            queueRandomQuestion();
            return;

        case Game2State::PLAYING_QUESTION:
            state = Game2State::WAITING_FOR_ANSWER;
            Serial.println("Game 2: waiting for RFID answer");
            return;

        case Game2State::WAITING_FOR_ANSWER: {
            MFRC522::Uid uid;
            if (!readRFIDTag(uid)) {
                return;
            }

            Serial.print("Game 2 answer UID: ");
            printRFIDUid(uid);
            Serial.println();

            const bool correct = isCorrectAnswer(uid);
            finishRFIDTag();
            addPlayingFile(correct ? SOUND_RIGHT_ANSWER : SOUND_WRONG_ANSWER);
            state = Game2State::PLAYING_FEEDBACK;
            return;
        }

        case Game2State::PLAYING_FEEDBACK:
            state = Game2State::NEED_QUESTION;
            return;
    }
}
