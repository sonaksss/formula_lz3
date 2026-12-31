#pragma once

/*
  module07_assocParens.h - Модуль 7: удаление лишних скобок
  на основе ассоциативности умножения.

  Автор:
  Группа: 5388
  char* removeExtraParensByAssoc(tree) - malloc-строка:
  ((x*y)*z) -> (x*y*z), (x*(y*z)) -> (x*y*z); остальные скобки как в М6.
*/
#include "formulaTree.h"
char* removeExtraParensByAssoc(Node* tree);
