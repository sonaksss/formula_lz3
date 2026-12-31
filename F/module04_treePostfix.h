#pragma once

/*
  module04_treePostfix.h - Модуль 4: постфиксная запись по дереву

  Автор:
  Группа: 5388

  Вход: дерево формулы, например из "2*x + sin(x)"
  Выход: постфиксная запись, разделённая пробелами: "2 x * x sin +"
  char* buildPostfixFromTree(tree) - malloc-строка.
  logb: logb(x, 2) -> "x 2 logb" (аргумент, основание).
*/
#include "formulaTree.h"
char* buildPostfixFromTree(Node* tree);
