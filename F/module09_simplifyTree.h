#pragma once

/*
  module09_simplifyTree.h - Модуль 9: упрощение 0-слагаемых и 1-множителей по дереву

  Автор:
  Группа: 5388
  Node* simplifyZeroOneInTree(tree) - новое дерево. Вход не изменяется.
  0+x=x, x+0=x, 1*x=x, x*1=x.
*/
#include "formulaTree.h"
Node* simplifyZeroOneInTree(Node* tree);
