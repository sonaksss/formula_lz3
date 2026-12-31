#pragma once

/*
  module05_postfixString.h - Модуль 5: строка по постфиксной записи
  (полные скобочные записи), без построения дерева - стеком строк.

  Автор:
  Группа: 5388
  char* buildStringFromPostfix(postfix) - malloc-строка вида "((2*x)+sin(x))".
  logb: "x 2 logb" <-> logb(x, 2).
  Дробные и отрицательные числа - в скобках, как в модуле 6: токен "1/2" даёт "(1/2)".
*/
#include "formulaTree.h"
char* buildStringFromPostfix(const char* postfix);
