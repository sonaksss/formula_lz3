#pragma once

// базовые типы дерева формулы
// числовой узел N_NUM просто хранит NUMBQ из числовой базы (N/Z/Q)

#include <stddef.h>
#include "../../include_DM.h"

typedef enum {
    N_NUM,    // рациональное число: val (NUMBQ)
    N_VAR,    // переменная var
    N_ADD, N_SUB, N_MUL, N_DIV, N_POW,  // бинарные операции
    N_FUNC,   // элементарная функция: left - аргумент
    N_LOGB    // логарифм по основанию: left - аргумент, right - основание
} NodeKind;

typedef enum { F_SIN, F_COS, F_TG, F_CTG, F_SQRT, F_LN } FuncKind;

typedef struct Node {
    NodeKind kind;
    NUMBQ val;  // N_NUM: значение (числитель a, знаменатель b); массивы в A
    char var[64];  // N_VAR: имя
    FuncKind func;  // N_FUNC: какая функция
    struct Node* left;
    struct Node* right;
} Node;
