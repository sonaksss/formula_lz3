#pragma once

// внутренняя сборка NUMBQ из строк числителя и знаменателя
// в зонтик formulaTree.h не входит: это просто мост между файлами ядра
// (formulaNode.c и formulaText.c), а не API для модулей

#include "formulaTypes.h"

NUMBQ* qFromStrings(const char* numStr, const char* denStr);  // malloc-NUMBQ* или NULL
