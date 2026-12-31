#pragma once

/*
  module02_postfixTree.h - Модуль 2: построение дерева по постфиксной записи

  Автор:
  Группа: 5388

  Вход: постфиксная запись "2 x * x sin +"
  Выход: новое дерево (freeTree), NULL при ошибке.
  logb: "x 2 logb" <-> logb(x, 2) (аргумент, основание).
*/
#include "formulaTree.h"

Node* buildTreeFromPostfix(const char* postfix);
