/*
  menuF.c - меню ЛЗ 3 (формулы)

  Группа 5388
  Формулы вводятся строкой: инфиксная (2*x+sin(x)) или постфиксная
  (2 x * x sin +) в зависимости от операции. Числа - NUMBQ (Q-модули).
*/
#include "../menu.h"
#include "formula.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

static void stripNl(char* s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n-1] == '\n' || s[n-1] == '\r')) {
        s[--n] = '\0';
    }
}
// 1 - строка прочитана, 0 - конец ввода, -1 - строка длиннее буфера (остаток съеден)
static int readLine(char* buf, size_t cap) {
    if (!fgets(buf, (int)cap, stdin)) {
        return 0;
    }
    size_t n = strlen(buf);
    if (n == cap - 1 && n > 0 && buf[n - 1] != '\n') {
        int c = getchar();
        if (c == EOF) {
            stripNl(buf);
            return 1;
        }
        if (c != '\n') {
            while ((c = getchar()) != EOF && c != '\n') {
            }
        }
        buf[0] = '\0';
        return -1;
    }
    stripNl(buf);
    return 1;
}
/* Запасной ручной вывод дерева для меню, если модули 6 и 8 ещё не готовы.
   Это не модуль 6/8, а только отладочная печать полных скобок. */
static void appendDebugTree(StrBuf* sb, Node* t) {
    if (!t) {
        sbAppend(sb, "NULL");
        return;
    }
    switch (t->kind) {
        case N_NUM: {
            char* s = numNodeToString(t);
            sbAppend(sb, s ? s : "<badnum>");
            free(s);
            break;
        }
        case N_VAR:
            sbAppend(sb, t->var);
            break;
        case N_FUNC:
            sbAppend(sb, funcName(t->func));
            sbAppendChar(sb, '(');
            appendDebugTree(sb, t->left);
            sbAppendChar(sb, ')');
            break;
        case N_LOGB:
            sbAppend(sb, "logb(");
            appendDebugTree(sb, t->left);
            sbAppendChar(sb, ',');
            appendDebugTree(sb, t->right);
            sbAppendChar(sb, ')');
            break;
        default: {
            const char ops[] = "+-*/^";
            sbAppendChar(sb, '(');
            appendDebugTree(sb, t->left);
            sbAppendChar(sb, ops[t->kind - N_ADD]);
            appendDebugTree(sb, t->right);
            sbAppendChar(sb, ')');
            break;
        }
    }
}
static char* debugTreeToString(Node* t) {
    StrBuf sb;
    sbInit(&sb);
    if (!sb.buf) {
        return NULL;
    }
    appendDebugTree(&sb, t);
    return sbFinish(&sb);
}
static void printTreeResult(const char* label, Node* res) {
    if (!res) {
        printf("ОШИБКА: не удалось выполнить операцию\n");
        return;
    }
    char* s = removeExtraParensByPriority(res);
    if (!s) {
        s = buildStringFromTree(res); // ручная проверка, пока модуль 8 не готов
    }
    if (!s) {
        s = debugTreeToString(res); // ручная проверка, пока модули 6 и 8 не готовы
    }
    const char* shown_s = s;
    if (!shown_s) {
        shown_s = "(не удалось напечатать дерево)";
    }
    printf("%s: %s\n", label, shown_s);
    free(s);
}
void menuF(void) {
    char line[1024];
    char varName[64];
    for (;;) {
        printf("  ФОРМУЛЫ (ЛЗ №3)\n");
        printf("  1  - Инфиксная -> префиксная запись\n");
        printf("  2  - Постфиксная -> дерево -> строка (полные скобки)\n");
        printf("  3  - Производная по переменной (дерево)\n");
        printf("  4  - Дерево -> постфиксная запись\n");
        printf("  5  - Постфиксная -> строка (полные скобки)\n");
        printf("  6  - Строка по дереву, полные скобки\n");
        printf("  7  - Снять скобки по ассоциативности умножения\n");
        printf("  8  - Снять скобки по приоритету операций\n");
        printf("  9  - Упрощение 0-слагаемых и 1-множителей по дереву\n");
        printf("  10 - Упрощение 0-слагаемых и 1-множителей по постфиксу\n");
        printf("  11 - Приведение подобных по постфиксной записи\n");
        printf("  12 - Приведение подобных по дереву\n");
        printf("  13 - Канонический порядок множителей (коммутативность)\n");
        printf("  0  - Назад\n");
        printf("Выберите операцию: ");
        int rc = readLine(line, sizeof(line));
        if (rc == 0) {
            return;
        }
        if (rc < 0) {
            printf("ОШИБКА: строка слишком длинная\n");
            continue;
        }
        errno = 0;
        char* end = NULL;
        long v = strtol(line, &end, 10);
        while (end && (*end == ' ' || *end == '\t')) {
            end++;
        }
        if (end == line || !end || *end != '\0' || errno == ERANGE) {
            printf("ОШИБКА: введите число от 0 до 13\n");
            continue;
        }
        if (v < 0 || v > 13) {
            printf("ОШИБКА: неверный выбор операции\n");
            continue;
        }
        int op = (int)v;
        if (op == 0) {
            return;
        }

        if (op == 10 || op == 11) {
            printf("Введите постфиксную запись (токены через пробел): ");
            rc = readLine(line, sizeof(line));
            if (rc == 0) {
                return;
            }
            if (rc < 0) {
                printf("ОШИБКА: строка слишком длинная\n");
                continue;
            }
            char* r;
            if (op == 10) {
                r = simplifyZeroOneInPostfix(line);
            } else {
                r = combineLikeTermsInPostfix(line);
            }
            const char* shown_r = r;
            if (!shown_r) {
                shown_r = "ОШИБКА разбора";
            }
            printf("Результат: %s\n", shown_r);
            free(r);
            continue;
        }
        if (op == 2) {
            printf("Введите постфиксную запись (токены через пробел): ");
            rc = readLine(line, sizeof(line));
            if (rc == 0) {
                return;
            }
            if (rc < 0) {
                printf("ОШИБКА: строка слишком длинная\n");
                continue;
            }
            Node* t = buildTreeFromPostfix(line);
            if (!t) {
                printf("ОШИБКА: не удалось построить дерево\n");
                continue;
            }
            char* s = buildStringFromTree(t);
            const char* shown_s = s;
            if (!shown_s) {
                shown_s = "ОШИБКА";
            }
            printf("Дерево -> строка: %s\n", shown_s);
            free(s);
            freeTree(t);
            continue;
        }
        if (op == 5) {
            printf("Введите постфиксную запись (токены через пробел): ");
            rc = readLine(line, sizeof(line));
            if (rc == 0) {
                return;
            }
            if (rc < 0) {
                printf("ОШИБКА: строка слишком длинная\n");
                continue;
            }
            char* s = buildStringFromPostfix(line);
            const char* shown_s = s;
            if (!shown_s) {
                shown_s = "ОШИБКА";
            }
            printf("Строка: %s\n", shown_s);
            free(s);
            continue;
        }
        if (op < 1 || op > 13) {
            printf("ОШИБКА: неверный выбор операции\n");
            continue;
        }

        printf("Введите формулу (инфиксная запись, например 2*x+sin(x)): ");
        rc = readLine(line, sizeof(line));
        if (rc == 0) {
            return;
        }
        if (rc < 0) {
            printf("ОШИБКА: строка слишком длинная\n");
            continue;
        }

        if (op == 1) {
            char* r = convertInfixToPrefix(line);
            const char* shown_r = r;
            if (!shown_r) {
                shown_r = "ОШИБКА разбора";
            }
            printf("Префиксная: %s\n", shown_r);
            free(r); continue;
        }
        Node* t = parseInfix(line);
        if (!t) {
            printf("ОШИБКА: не удалось разобрать формулу\n");
            continue;
        }

        switch (op) {
            case 3: {
                printf("Переменная (пусто = x): ");
                rc = readLine(varName, sizeof(varName));
                if (rc == 0) {
                    freeTree(t);
                    return;
                }
                if (rc < 0) {
                    freeTree(t);
                    printf("ОШИБКА: строка слишком длинная\n");
                    continue;
                }
                if (varName[0] == '\0') {
                    strcpy(varName, "x");
                }
                Node* d = differentiateTree(t, varName);
                Node* sim = NULL;
                const char* derivLabel = "Производная (упрощённая)";
                if (d) {
                    sim = simplifyZeroOneInTree(d);
                    if (!sim) {
                        sim = copyTree(d); // ручная проверка, пока модуль 9 не готов
                        derivLabel = "Производная (без упрощения)";
                    }
                }
                if (d) {
                    freeTree(d);
                }
                printTreeResult(derivLabel, sim);
                if (sim) {
                    freeTree(sim);
                }
                break;
            }
            case 4: {
                char* s = buildPostfixFromTree(t);
                const char* shown_s = s;
                if (!shown_s) {
                    shown_s = "ОШИБКА";
                }
                printf("Постфиксная: %s\n", shown_s);
                free(s);
                break;
            }
            case 6: {
                char* s = buildStringFromTree(t);
                const char* shown_s = s;
                if (!shown_s) {
                    shown_s = "ОШИБКА";
                }
                printf("Строка (полные скобки): %s\n", shown_s);
                free(s);
                break;
            }
            case 7: {
                char* s = removeExtraParensByAssoc(t);
                const char* shown_s = s;
                if (!shown_s) {
                    shown_s = "ОШИБКА";
                }
                printf("По ассоциативности: %s\n", shown_s);
                free(s);
                break;
            }
            case 8: {
                char* s = removeExtraParensByPriority(t);
                const char* shown_s = s;
                if (!shown_s) {
                    shown_s = "ОШИБКА";
                }
                printf("По приоритету: %s\n", shown_s);
                free(s);
                break;
            }
            case 9: {
                Node* r = simplifyZeroOneInTree(t);
                printTreeResult("Упрощённая формула", r);
                if (r) {
                    freeTree(r);
                }
                break;
            }
            case 12: {
                Node* r = combineLikeTermsInTree(t);
                Node* sim = NULL;
                const char* likeLabel = "Подобные приведены";
                if (r) {
                    sim = simplifyZeroOneInTree(r);
                    if (!sim) {
                        sim = copyTree(r); // ручная проверка, пока модуль 9 не готов
                        likeLabel = "Подобные приведены (без упрощения 0/1)";
                    }
                }
                if (r) {
                    freeTree(r);
                }
                printTreeResult(likeLabel, sim);
                if (sim) {
                    freeTree(sim);
                }
                break;
            }
            case 13: {
                Node* r = sortMultipliersInTree(t);
                printTreeResult("Множители упорядочены", r);
                if (r) {
                    freeTree(r);
                }
                break;
            }
            default: break;
        }
        freeTree(t);
    }
}
