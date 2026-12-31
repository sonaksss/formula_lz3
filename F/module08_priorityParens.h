#pragma once

/*
  module08_priorityParens.h - Модуль 8: удаление лишних скобок
  на основе приоритета операций.

  Автор:
  Группа: 5388
  char* removeExtraParensByPriority(tree) - malloc-строка с минимальными
  скобками: ^ > * / > + - ; ^ правоассоциативна.
  Дробный N_NUM (знаменатель не 1) печатается в скобках, когда без них меняется смысл: x^(1/2), а не x^1/2; отрицательные числа - атомы, скобки им не нужны (x^-1).
*/
#include "formulaTree.h"
char* removeExtraParensByPriority(Node* tree);
