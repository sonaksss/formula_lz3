#pragma once

// работа со значением NUMBQ вне дерева
// все NUMBQ тут канонические: сокращены через RED_Q_Q, знаменатель > 0,
// ноль — это 0/1

#include "formulaTypes.h"

NUMBQ qCopyValue(const NUMBQ* src);  // глубокая копия значением; потом нужен qFreeValue
void qFreeValue(NUMBQ* q);  // освободить массивы значения на стеке
int qIsZero(const NUMBQ* q);
int qIsOne(const NUMBQ* q);
char* qToString(const NUMBQ* q);  // malloc-строка "2", "-3/4"; NULL при плохом q
