#pragma once

#include <stddef.h>
#include <stdint.h>

// ============================================================
// UID RFID-меток
// ============================================================

constexpr size_t RFID_UID_SIZE = 7;

const uint8_t UID_TAG_NUM_1[]  = {0x53, 0x0B, 0x40, 0x9C, 0x24, 0x00, 0x01};
const uint8_t UID_TAG_NUM_2[]  = {0x53, 0x0C, 0x40, 0x9C, 0x24, 0x00, 0x01};
const uint8_t UID_TAG_NUM_3[]  = {0x53, 0xFA, 0x3F, 0x9C, 0x24, 0x00, 0x01};
const uint8_t UID_TAG_NUM_4[]  = {0x53, 0x13, 0x40, 0x9C, 0x24, 0x00, 0x01};
const uint8_t UID_TAG_NUM_5[]  = {0x53, 0x12, 0x40, 0x9C, 0x24, 0x00, 0x01};
const uint8_t UID_TAG_NUM_6[]  = {0x53, 0x04, 0x40, 0x9C, 0x24, 0x00, 0x01};
const uint8_t UID_TAG_NUM_7[]  = {0x53, 0x09, 0x40, 0x9C, 0x24, 0x00, 0x01};
const uint8_t UID_TAG_NUM_8[]  = {0x53, 0x0A, 0x40, 0x9C, 0x24, 0x00, 0x01};
const uint8_t UID_TAG_NUM_9[]  = {0x53, 0x11, 0x40, 0x9C, 0x24, 0x00, 0x01};
const uint8_t UID_TAG_NUM_10[] = {0x53, 0xF1, 0x3F, 0x9C, 0x24, 0x00, 0x01};

const uint8_t UID_TAG_CONE[] = {0x53, 0xF4, 0x3F, 0x9C, 0x24, 0x00, 0x01}; // Шишка
const uint8_t UID_TAG_CHRISTMAS_TOYS[] = {0x53, 0xF9, 0x3F, 0x9C, 0x24, 0x00, 0x01}; // Елочные игрушки
const uint8_t UID_TAG_LITTLE_TREE[] = {0x53, 0xF3, 0x3F, 0x9C, 0x24, 0x00, 0x01}; // Елочка
const uint8_t UID_TAG_GOLDEN_FISH[] = {0x53, 0xF2, 0x3F, 0x9C, 0x24, 0x00, 0x01}; // Золотая рыбка
const uint8_t UID_TAG_CUP[] = {0x53, 0x03, 0x40, 0x9C, 0x24, 0x00, 0x01}; // Чашка
const uint8_t UID_TAG_BEET[] = {0x53, 0x02, 0x40, 0x9C, 0x24, 0x00, 0x01}; // Свекла
const uint8_t UID_TAG_LADYBUG[] = {0x53, 0xFB, 0x3F, 0x9C, 0x24, 0x00, 0x01}; // Божья коровка
const uint8_t UID_TAG_BALL[] = {0x53, 0x14, 0x40, 0x9C, 0x24, 0x00, 0x01}; // Мячик
const uint8_t UID_TAG_CARROT[] = {0x53, 0x01, 0x40, 0x9C, 0x24, 0x00, 0x01}; // Морковка
const uint8_t UID_TAG_TOMATO[] = {0x53, 0xFC, 0x3F, 0x9C, 0x24, 0x00, 0x01}; // Помидор
const uint8_t UID_TAG_WINDOW[] = {0x04, 0xCA, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Окно
const uint8_t UID_TAG_PILLOWS[] = {0x04, 0xD1, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Подушки
const uint8_t UID_TAG_SHIP[] = {0x04, 0xD2, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Кораблик
const uint8_t UID_TAG_POSTAGE_STAMP[] = {0x04, 0xCB, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Почтовая марка
const uint8_t UID_TAG_BRICKS[] = {0x04, 0xD3, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Кирпичи
const uint8_t UID_TAG_MUSHROOM[] = {0x04, 0xD4, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Гриб
const uint8_t UID_TAG_WATERMELON[] = {0x04, 0xD9, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Арбуз
const uint8_t UID_TAG_LEAF[] = {0x04, 0xDA, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Листик
const uint8_t UID_TAG_SUN[] = {0x04, 0xDB, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Солнышко
const uint8_t UID_TAG_UMBRELLA[] = {0x04, 0xDC, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Зонтик
const uint8_t UID_TAG_SLICE[] = {0x04, 0xE2, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Долька
const uint8_t UID_TAG_BALLOON[] = {0x04, 0xE4, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Воздушный шарик
const uint8_t UID_TAG_EGG[] = {0x04, 0xE5, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Яйцо
const uint8_t UID_TAG_CHOCOLATE[] = {0x04, 0xEA, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Шоколадка
const uint8_t UID_TAG_CHERRY[] = {0x04, 0xEB, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Вишня
const uint8_t UID_TAG_ORANGE[] = {0x04, 0xEC, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Апельсин
const uint8_t UID_TAG_ENVELOPE[] = {0x04, 0xED, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Конверт
const uint8_t UID_TAG_BAGUETTE[] = {0x04, 0xF3, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Батон
const uint8_t UID_TAG_CABBAGE[] = {0x04, 0xF4, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Капуста
const uint8_t UID_TAG_PLUM[] = {0x04, 0xF5, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Слива
const uint8_t UID_TAG_PYRAMID[] = {0x04, 0xF6, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Пирамидка
const uint8_t UID_TAG_CUCUMBER[] = {0x04, 0xFB, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Огурец
const uint8_t UID_TAG_TURTLE[] = {0x04, 0xFC, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Черепаха
const uint8_t UID_TAG_LEMON[] = {0x04, 0xFD, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Лимон
const uint8_t UID_TAG_COOKIE[] = {0x04, 0xFE, 0xBD, 0x32, 0xD1, 0x2A, 0x81}; // Печенье
const uint8_t UID_TAG_BALL_OF_YARN[] = {0x04, 0x14, 0xBE, 0x32, 0xD1, 0x2A, 0x81}; // Клубок
const uint8_t UID_TAG_BLUEBERRY[] = {0x04, 0x15, 0xBE, 0x32, 0xD1, 0x2A, 0x81}; // Черника
const uint8_t UID_TAG_TEAPOT[] = {0x04, 0x16, 0xBE, 0x32, 0xD1, 0x2A, 0x81}; // Чайник
const uint8_t UID_TAG_STRAWBERRY[] = {0x04, 0x27, 0xBE, 0x32, 0xD1, 0x2A, 0x81}; // Клубника
const uint8_t UID_TAG_GIFT[] = {0x04, 0x17, 0xBE, 0x32, 0xD1, 0x2A, 0x81}; // Подарок
const uint8_t UID_TAG_BOOK[] = {0x04, 0x1C, 0xBE, 0x32, 0xD1, 0x2A, 0x81}; // Книга
const uint8_t UID_TAG_BRIEFCASE[] = {0x04, 0x1D, 0xBE, 0x32, 0xD1, 0x2A, 0x81}; // Портфель
const uint8_t UID_TAG_CHEESE[] = {0x04, 0x1E, 0xBE, 0x32, 0xD1, 0x2A, 0x81}; // Сыр
const uint8_t UID_TAG_ICE_CREAM[] = {0x04, 0x25, 0xBE, 0x32, 0xD1, 0x2A, 0x81}; // Мороженое
const uint8_t UID_TAG_DUCK[] = {0x04, 0x26, 0xBE, 0x32, 0xD1, 0x2A, 0x81}; // Уточка

// Карточки
const char SOUND_NUM_0[] = "/items/num_0.mp3";
const char SOUND_NUM_1[] = "/items/num_1.mp3";
const char SOUND_NUM_2[] = "/items/num_2.mp3";
const char SOUND_NUM_3[] = "/items/num_3.mp3";
const char SOUND_NUM_4[] = "/items/num_4.mp3";
const char SOUND_NUM_5[] = "/items/num_5.mp3";
const char SOUND_NUM_6[] = "/items/num_6.mp3";
const char SOUND_NUM_7[] = "/items/num_7.mp3";
const char SOUND_NUM_8[] = "/items/num_8.mp3";
const char SOUND_NUM_9[] = "/items/num_9.mp3";
const char SOUND_NUM_10[] = "/items/num_10.mp3";
const char SOUND_CONE[] = "/items/cone.mp3";
const char SOUND_CHRISTMAS_TOYS[] = "/items/christmas_toys.mp3";
const char SOUND_LITTLE_TREE[] = "/items/little_tree.mp3";
const char SOUND_GOLDEN_FISH[] = "/items/golden_fish.mp3";
const char SOUND_CUP[] = "/items/cup.mp3";
const char SOUND_BEET[] = "/items/beet.mp3";
const char SOUND_LADYBUG[] = "/items/ladybug.mp3";
const char SOUND_BALL[] = "/items/ball.mp3";
const char SOUND_CARROT[] = "/items/carrot.mp3";
const char SOUND_TOMATO[] = "/items/tomato.mp3";
const char SOUND_WINDOW[] = "/items/window.mp3";
const char SOUND_PILLOWS[] = "/items/pillows.mp3";
const char SOUND_SHIP[] = "/items/ship.mp3";
const char SOUND_POSTAGE_STAMP[] = "/items/postage_stamp.mp3";
const char SOUND_BRICKS[] = "/items/bricks.mp3";
const char SOUND_MUSHROOM[] = "/items/mushroom.mp3";
const char SOUND_WATERMELON[] = "/items/watermelon.mp3";
const char SOUND_LEAF[] = "/items/leaf.mp3";
const char SOUND_SUN[] = "/items/sun.mp3";
const char SOUND_UMBRELLA[] = "/items/umbrella.mp3";
const char SOUND_SLICE[] = "/items/slice.mp3";
const char SOUND_BALLOON[] = "/items/balloon.mp3";
const char SOUND_EGG[] = "/items/egg.mp3";
const char SOUND_CHOCOLATE[] = "/items/chocolate.mp3";
const char SOUND_CHERRY[] = "/items/cherry.mp3";
const char SOUND_ORANGE[] = "/items/orange.mp3";
const char SOUND_ENVELOPE[] = "/items/envelope.mp3";
const char SOUND_BAGUETTE[] = "/items/baguette.mp3";
const char SOUND_CABBAGE[] = "/items/cabbage.mp3";
const char SOUND_PLUM[] = "/items/plum.mp3";
const char SOUND_PYRAMID[] = "/items/pyramid.mp3";
const char SOUND_CUCUMBER[] = "/items/cucumber.mp3";
const char SOUND_TURTLE[] = "/items/turtle.mp3";
const char SOUND_LEMON[] = "/items/lemon.mp3";
const char SOUND_COOKIE[] = "/items/cookie.mp3";
const char SOUND_BALL_OF_YARN[] = "/items/ball_of_yarn.mp3";
const char SOUND_BLUEBERRY[] = "/items/blueberry.mp3";
const char SOUND_TEAPOT[] = "/items/teapot.mp3";
const char SOUND_STRAWBERRY[] = "/items/strawberry.mp3";
const char SOUND_GIFT[] = "/items/gift.mp3";
const char SOUND_BOOK[] = "/items/book.mp3";
const char SOUND_BRIEFCASE[] = "/items/briefcase.mp3";
const char SOUND_CHEESE[] = "/items/cheese.mp3";
const char SOUND_ICE_CREAM[] = "/items/ice_cream.mp3";
const char SOUND_DUCK[] = "/items/duck.mp3";

// Голоса
const char SOUND_SHOW_ME[] = "/voice/show.mp3";
const char SOUND_START_MODE_1[] = "/voice/start_mode_1.mp3";
const char SOUND_START_MODE_2[] = "/voice/start_mode_2.mp3";
const char SOUND_START_MODE_3[] = "/voice/start_mode_3.mp3";
const char SOUND_RIGHT_ANSWER[] = "/voice/right_answer.mp3";
const char SOUND_WRONG_ANSWER[] = "/voice/wrong_answer.mp3";
const char SOUND_REPEAT_QUESTION[] = "/voice/repeat_question.mp3";

// Звуки
const char SOUND_STARTUP[] = "/sounds/start.mp3";
const char UNKNOWN_SOUND[] = "/sounds/unknown.mp3"; 
const char SOUND_YES[] = "/sounds/uey-minion.mp3";
const char SOUND_NO[] = "/sounds/wrong-way.mp3";

