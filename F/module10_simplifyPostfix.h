#pragma once

/*
  module10_simplifyPostfix.h - Модуль 10: упрощение 0-слагаемых и 1-множителей по постфиксной записи
  (переписывание токенов, без дерева).

  Автор:
  Группа: 5388
  char* simplifyZeroOneInPostfix(postfix) - malloc-строка.
  0+x=x, x+0=x, 1*x=x, x*1=x.
*/
#include "formulaTree.h"
char* simplifyZeroOneInPostfix(const char* postfix);
