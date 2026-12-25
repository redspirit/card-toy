#include "game3.h"

#include <MFRC522.h>
#include <string.h>

#include "audio.h"
#include "game2.h"
#include "leds.h"
#include "resources.h"
#include "rfid.h"

// Экзамен по предметам. Каждый вопрос озвучивает предмет,
// правильный ответ — метка этого же предмета.
static const Game2Question GAME3_QUESTIONS[] = {
    {{SOUND_SHOW_ME, SOUND_CONE}, {UID_TAG_CONE}},
    {{SOUND_SHOW_ME, SOUND_CHRISTMAS_TOYS}, {UID_TAG_CHRISTMAS_TOYS}},
    {{SOUND_SHOW_ME, SOUND_LITTLE_TREE}, {UID_TAG_LITTLE_TREE}},
    {{SOUND_SHOW_ME, SOUND_GOLDEN_FISH}, {UID_TAG_GOLDEN_FISH}},
    {{SOUND_SHOW_ME, SOUND_CUP}, {UID_TAG_CUP}},
    {{SOUND_SHOW_ME, SOUND_BEET}, {UID_TAG_BEET}},
    {{SOUND_SHOW_ME, SOUND_LADYBUG}, {UID_TAG_LADYBUG}},
    {{SOUND_SHOW_ME, SOUND_BALL}, {UID_TAG_BALL}},
    {{SOUND_SHOW_ME, SOUND_CARROT}, {UID_TAG_CARROT}},
    {{SOUND_SHOW_ME, SOUND_TOMATO}, {UID_TAG_TOMATO}},
    {{SOUND_SHOW_ME, SOUND_WINDOW}, {UID_TAG_WINDOW}},
    {{SOUND_SHOW_ME, SOUND_PILLOWS}, {UID_TAG_PILLOWS}},
    {{SOUND_SHOW_ME, SOUND_SHIP}, {UID_TAG_SHIP}},
    {{SOUND_SHOW_ME, SOUND_POSTAGE_STAMP}, {UID_TAG_POSTAGE_STAMP}},
    {{SOUND_SHOW_ME, SOUND_BRICKS}, {UID_TAG_BRICKS}},
    {{SOUND_SHOW_ME, SOUND_MUSHROOM}, {UID_TAG_MUSHROOM}},
    {{SOUND_SHOW_ME, SOUND_WATERMELON}, {UID_TAG_WATERMELON}},
    {{SOUND_SHOW_ME, SOUND_LEAF}, {UID_TAG_LEAF}},
    {{SOUND_SHOW_ME, SOUND_SUN}, {UID_TAG_SUN}},
    {{SOUND_SHOW_ME, SOUND_UMBRELLA}, {UID_TAG_UMBRELLA}},
    {{SOUND_SHOW_ME, SOUND_SLICE}, {UID_TAG_SLICE}},
    {{SOUND_SHOW_ME, SOUND_BALLOON}, {UID_TAG_BALLOON}},
    {{SOUND_SHOW_ME, SOUND_EGG}, {UID_TAG_EGG}},
    {{SOUND_SHOW_ME, SOUND_CHOCOLATE}, {UID_TAG_CHOCOLATE}},
    {{SOUND_SHOW_ME, SOUND_CHERRY}, {UID_TAG_CHERRY}},
    {{SOUND_SHOW_ME, SOUND_ORANGE}, {UID_TAG_ORANGE}},
    {{SOUND_SHOW_ME, SOUND_ENVELOPE}, {UID_TAG_ENVELOPE}},
    {{SOUND_SHOW_ME, SOUND_BAGUETTE}, {UID_TAG_BAGUETTE}},
    {{SOUND_SHOW_ME, SOUND_CABBAGE}, {UID_TAG_CABBAGE}},
    {{SOUND_SHOW_ME, SOUND_PLUM}, {UID_TAG_PLUM}},
    {{SOUND_SHOW_ME, SOUND_PYRAMID}, {UID_TAG_PYRAMID}},
    {{SOUND_SHOW_ME, SOUND_CUCUMBER}, {UID_TAG_CUCUMBER}},
    {{SOUND_SHOW_ME, SOUND_TURTLE}, {UID_TAG_TURTLE}},
    {{SOUND_SHOW_ME, SOUND_LEMON}, {UID_TAG_LEMON}},
    {{SOUND_SHOW_ME, SOUND_COOKIE}, {UID_TAG_COOKIE}},
    {{SOUND_SHOW_ME, SOUND_BALL_OF_YARN}, {UID_TAG_BALL_OF_YARN}},
    {{SOUND_SHOW_ME, SOUND_BLUEBERRY}, {UID_TAG_BLUEBERRY}},
    {{SOUND_SHOW_ME, SOUND_TEAPOT}, {UID_TAG_TEAPOT}},
    {{SOUND_SHOW_ME, SOUND_STRAWBERRY}, {UID_TAG_STRAWBERRY}},
    {{SOUND_SHOW_ME, SOUND_GIFT}, {UID_TAG_GIFT}},
    {{SOUND_SHOW_ME, SOUND_BOOK}, {UID_TAG_BOOK}},
    {{SOUND_SHOW_ME, SOUND_BRIEFCASE}, {UID_TAG_BRIEFCASE}},
    {{SOUND_SHOW_ME, SOUND_CHEESE}, {UID_TAG_CHEESE}},
    {{SOUND_SHOW_ME, SOUND_ICE_CREAM}, {UID_TAG_ICE_CREAM}},
    {{SOUND_SHOW_ME, SOUND_DUCK}, {UID_TAG_DUCK}}
};

static constexpr size_t GAME3_QUESTION_COUNT =
    sizeof(GAME3_QUESTIONS) / sizeof(GAME3_QUESTIONS[0]);
static constexpr uint8_t MAX_QUESTION_REPEATS = 2;

enum class Game3State : uint8_t {
    NEED_QUESTION,
    PLAYING_QUESTION,
    WAITING_FOR_ANSWER,
    PLAYING_FEEDBACK,
    PLAYING_REPEATED_QUESTION
};

static Game3State state = Game3State::NEED_QUESTION;
static const Game2Question *currentQuestion = nullptr;
static size_t previousQuestionIndex = GAME3_QUESTION_COUNT;
static uint8_t wrongAnswerCount = 0;

static bool isCorrectAnswer(const MFRC522::Uid &uid) {
    if (currentQuestion == nullptr || uid.size != RFID_UID_SIZE) {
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
    size_t questionIndex = random(GAME3_QUESTION_COUNT);
    if (GAME3_QUESTION_COUNT > 1 && questionIndex == previousQuestionIndex) {
        questionIndex = (questionIndex + 1) % GAME3_QUESTION_COUNT;
    }

    previousQuestionIndex = questionIndex;
    currentQuestion = &GAME3_QUESTIONS[questionIndex];
    wrongAnswerCount = 0;

    Serial.printf("Game 3: playing question %u\n",
                  static_cast<unsigned>(questionIndex + 1));

    state = Game3State::PLAYING_QUESTION;
    bool queuedAny = false;
    for (size_t i = 0;
         i < GAME2_MAX_QUESTION_SOUNDS && currentQuestion->soundFiles[i] != nullptr;
         i++) {
        queuedAny = addPlayingFile(currentQuestion->soundFiles[i]) || queuedAny;
    }

    if (!queuedAny) {
        Serial.println("ERROR: Question has no playable audio files");
        state = Game3State::NEED_QUESTION;
    }
}

void startGame3() {
    currentQuestion = nullptr;
    previousQuestionIndex = GAME3_QUESTION_COUNT;
    wrongAnswerCount = 0;
    state = Game3State::NEED_QUESTION;
}

void updateGame3() {
    switch (state) {
        case Game3State::NEED_QUESTION:
            queueRandomQuestion();
            return;

        case Game3State::PLAYING_QUESTION:
            state = Game3State::WAITING_FOR_ANSWER;
            Serial.println("Game 3: waiting for RFID answer");
            return;

        case Game3State::WAITING_FOR_ANSWER: {
            MFRC522::Uid uid;
            if (!readRFIDTag(uid)) {
                return;
            }

            Serial.print("Game 3 answer UID: ");
            printRFIDUid(uid);
            Serial.println();

            const bool correct = isCorrectAnswer(uid);
            finishRFIDTag();

            if (correct) {
                Serial.println("Game 3: correct answer");
                flashGreenLed();
                addPlayingFile(SOUND_YES);
                addPlayingFile(SOUND_RIGHT_ANSWER);
                state = Game3State::PLAYING_FEEDBACK;
                return;
            }

            wrongAnswerCount++;
            flashRedLed();
            Serial.printf("Game 3: wrong answer (%u/%u)\n",
                          static_cast<unsigned>(wrongAnswerCount),
                          static_cast<unsigned>(MAX_QUESTION_REPEATS));
            addPlayingFile(SOUND_NO);
            addPlayingFile(SOUND_WRONG_ANSWER);

            if (wrongAnswerCount <= MAX_QUESTION_REPEATS) {
                addPlayingFile(SOUND_REPEAT_QUESTION);
                for (size_t i = 0;
                     i < GAME2_MAX_QUESTION_SOUNDS && currentQuestion->soundFiles[i] != nullptr;
                     i++) {
                    addPlayingFile(currentQuestion->soundFiles[i]);
                }
                state = Game3State::PLAYING_REPEATED_QUESTION;
            } else {
                state = Game3State::PLAYING_FEEDBACK;
            }
            return;
        }

        case Game3State::PLAYING_FEEDBACK:
            state = Game3State::NEED_QUESTION;
            return;

        case Game3State::PLAYING_REPEATED_QUESTION:
            state = Game3State::WAITING_FOR_ANSWER;
            Serial.println("Game 3: waiting for RFID answer again");
            return;
    }
}
