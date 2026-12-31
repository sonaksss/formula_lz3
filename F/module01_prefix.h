#pragma once

/*
  module01_prefix.h - Модуль 1: перевод формул в префиксную запись

  Автор:
  Группа: 5388

  Вход: инфиксная строка, например "2*x + sin(x)"
  Выход: префиксная запись, разделённая пробелами: "+ * 2 x sin x"
  NULL при ошибке разбора.
*/
#include "formulaTree.h"

char* convertInfixToPrefix(const char* infix);
