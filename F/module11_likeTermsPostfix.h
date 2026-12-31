#pragma once

/*
  module11_likeTermsPostfix.h - Модуль 11: приведение подобных
  (сравнение подстрок без преобразований) по постфиксной записи.

  Автор:
  Группа: 5388
  char* combineLikeTermsInPostfix(postfix) - malloc-строка.
  x x + -> 2 x * ;  2 x * 3 x * + -> 5 x *
  3 x * x - -> 2 x * ;  x x - -> 0 ;  x 2 / x 2 / + -> x
*/
#include "formulaTree.h"
char* combineLikeTermsInPostfix(const char* postfix);
