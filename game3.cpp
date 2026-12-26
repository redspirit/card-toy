#include "game3.h"

#include "exam.h"
#include "questions.h"

void startGame3() {
    startExam(GAME3_QUESTIONS, GAME3_QUESTION_COUNT, 3);
}

void updateGame3() {
    updateExam();
}
