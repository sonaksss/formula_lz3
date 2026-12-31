#pragma once

/*
реализация в F/core/ по четырём темам:
типы дерева, числа NUMBQ, узлы и текст (имена, буфер, токены)

про память:
 - parseInfix и buildTreeFromPostfix возвращают новое дерево (freeTree)
 - функции Node* -> Node* возвращают новое дерево и не меняют вход
 - функции char* возвращают malloc-строку (free)
 - NUMBQ внутри узла принадлежит узлу, его освободит freeTree
*/
#include "core/formulaTypes.h"
#include "core/formulaNum.h"
#include "core/formulaText.h"
#include "core/formulaNode.h"
