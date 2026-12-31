#pragma once

/*
  module06_treeString.h - Модуль 6: строка по дереву (полные скобки)

  Автор:
  Группа: 5388
  char* buildStringFromTree(tree) - malloc-строка вида "((2*x)+sin(x))".
  Дробные и отрицательные N_NUM печатаются в скобках: (1/2), (-2); целые положительные - без скобок.
*/
#include "formulaTree.h"
char* buildStringFromTree(Node* tree);
