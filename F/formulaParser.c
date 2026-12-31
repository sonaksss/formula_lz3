/*
  formulaParser.c - служебный парсер инфиксной записи в дерево

  Разбор - рекурсивный спуск. Порядок вызовов в коде такой:
    parseExpr    := parseTerm { ('+'|'-') parseTerm }
    parseTerm    := parsePower { ('*'|'/') parsePower }
    parsePower   := parsePrimary [ '^' parsePower ]    // ^ правоассоциативна
    parsePrimary := число | переменная | '(' expr ')' |
                    func '(' expr ')' | logb '(' expr ',' expr ')'
  Функции: sin cos tg ctg sqrt ln; logb(x,a) - логарифм по основанию.
  отрицание пишется как (-1)*x; '/' всегда деление, поэтому дробный
  показатель пишется в скобках: x^(-1/2).
*/
#include "formulaParser.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct { const char* s; int pos; int error; } Parser;

static void skipSpaces(Parser *p) {
    while (p->s[p->pos] && isspace((unsigned char)p->s[p->pos])) {
        p->pos++;
    }
}
static Node* parseExpr(Parser *p);

static Node* parsePrimary(Parser *p) {
    skipSpaces(p);
    char c = p->s[p->pos];
    if (c == '(') {
        p->pos++;
        Node* inside = parseExpr(p);
        if (!inside) {
            return NULL;
        }
        skipSpaces(p);
        if (p->s[p->pos] != ')') {
            p->error = 1;
            freeTree(inside);
            return NULL;
        }
        p->pos++;
        return inside;
    }
    if (isdigit((unsigned char)c)) {
        int start = p->pos;
        while (isdigit((unsigned char)p->s[p->pos])) {
            p->pos++;
        }
        int n = p->pos - start;
        char* buf = (char*)malloc((size_t)n + 1);
        if (!buf) {
            p->error = 1;
            return NULL;
        }
        memcpy(buf, p->s + start, (size_t)n); buf[n] = '\0';
        Node* num = parseNumberToken(buf);
        free(buf);
        if (!num) {
            p->error = 1;
        }
        return num;
    }
    if (c == '-' && isdigit((unsigned char)p->s[p->pos + 1])) {
        int start = p->pos;
        p->pos++;
        while (isdigit((unsigned char)p->s[p->pos])) {
            p->pos++;
        }
        int n = p->pos - start;
        char* buf = (char*)malloc((size_t)n + 1);
        if (!buf) {
            p->error = 1;
            return NULL;
        }
        memcpy(buf, p->s + start, (size_t)n); buf[n] = '\0';
        Node* num = parseNumberToken(buf);
        free(buf);
        if (!num) {
            p->error = 1;
        }
        return num;
    }
    if (isalpha((unsigned char)c) || c == '_') {
        int start = p->pos;
        while (isalnum((unsigned char)p->s[p->pos]) || p->s[p->pos] == '_') {
            p->pos++;
        }
        char name[64]; int n = p->pos - start;
        if (n >= (int)sizeof(name)) {
            p->error = 1;
            return NULL;
        }
        memcpy(name, p->s + start, n); name[n] = '\0';
        skipSpaces(p);
        if (p->s[p->pos] == '(') {
            p->pos++;
            if (strcmp(name, "logb") == 0) {
                Node* a = parseExpr(p);
                if (!a) {
                    return NULL;
                }
                skipSpaces(p);
                if (p->s[p->pos] != ',') {
                    p->error = 1;
                    freeTree(a);
                    return NULL;
                }
                p->pos++;
                Node* b = parseExpr(p);
                if (!b) {
                    freeTree(a);
                    return NULL;
                }
                skipSpaces(p);
                if (p->s[p->pos] != ')') {
                    p->error = 1;
                    freeTree(a);
                    freeTree(b);
                    return NULL;
                }
                p->pos++;
                return makeLogBase(a, b);
            }
            int ok; FuncKind f = funcFromName(name, &ok);
            if (!ok) {
                p->error = 1;
                return NULL;
            }
            Node* arg = parseExpr(p);
            if (!arg) {
                return NULL;
            }
            skipSpaces(p);
            if (p->s[p->pos] != ')') {
                p->error = 1;
                freeTree(arg);
                return NULL;
            }
            p->pos++;
            return makeFunc(f, arg);
        }
        int ok; 
        funcFromName(name, &ok);
        if (ok) {
            p->error = 1;
            return NULL;
        }
        if (strcmp(name, "logb") == 0) {
            p->error = 1;
            return NULL;
        }
        return makeVar(name);
    }
    p->error = 1;
    return NULL;
}

/* power: primary [ '^' power ]; показатель снова идёт через parsePower,
   поэтому x^a^b = x^(a^b), а x^-2 допустим без скобок (число-атом). */
static Node* parsePower(Parser *p) {
    Node* base = parsePrimary(p);
    if (!base) {
        return NULL;
    }
    skipSpaces(p);
    if (p->s[p->pos] == '^') {
        p->pos++;
        Node* exponent = parsePower(p);
        if (!exponent) {
            freeTree(base);
            return NULL;
        }
        return makeBinary(N_POW, base, exponent);
    }
    return base;
}

static Node* parseTerm(Parser *p) {
    Node* left = parsePower(p);
    if (!left) {
        return NULL;
    }
    for (;;) {
        skipSpaces(p);
        char c = p->s[p->pos];
        if (c != '*' && c != '/') {
            break;
        }
        p->pos++;
        Node* right = parsePower(p);
        if (!right) {
            freeTree(left);
            return NULL;
        }
        NodeKind kind = N_DIV;
        if (c == '*') {
            kind = N_MUL;
        }
        left = makeBinary(kind, left, right);
        if (!left) {
            p->error = 1;
            return NULL;
        }
    }
    return left;
}

static Node* parseExpr(Parser *p) {
    Node* left = parseTerm(p);
    if (!left) {
        return NULL;
    }
    for (;;) {
        skipSpaces(p);
        char c = p->s[p->pos];
        if (c != '+' && c != '-') {
            break;
        }
        p->pos++;
        Node* right = parseTerm(p);
        if (!right) {
            freeTree(left);
            return NULL;
        }
        NodeKind kind = N_SUB;
        if (c == '+') {
            kind = N_ADD;
        }
        left = makeBinary(kind, left, right);
        if (!left) {
            p->error = 1;
            return NULL;
        }
    }
    return left;
}

Node* parseInfix(const char* infix) {
    if (!infix) {
        return NULL;
    }
    Parser p; p.s = infix; p.pos = 0; p.error = 0;
    Node* t = parseExpr(&p);
    skipSpaces(&p);
    if (p.error || p.s[p.pos] != '\0' || !t) {
        freeTree(t);
        return NULL;
    }
    return t;
}
