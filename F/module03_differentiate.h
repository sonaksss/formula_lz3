#pragma once

/*
  module03_differentiate.h - Модуль 3: дифференцирование по дереву

  Автор:
  Группа: 5388

  Node* differentiateTree(tree, "x") - новое дерево производной.
  Вход не изменяется. Правила: сумма, произведение, частное,
  степень (общий случай через ln), sin/cos/tg/ctg/sqrt/ln/logb, композиция.
*/
#include "formulaTree.h"

Node* differentiateTree(Node* tree, const char* varName);
