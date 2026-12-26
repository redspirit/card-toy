#include "game2.h"

#include "exam.h"
#include "questions.h"

void startGame2() {
    startExam(GAME2_QUESTIONS, GAME2_QUESTION_COUNT, 2);
}

void updateGame2() {
    updateExam();
}
