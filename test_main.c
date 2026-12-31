#include "include_DM.h"
#include "F/formula.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_tests_passed = 0;
static int g_tests_failed = 0;

#define CHECK(label, cond) \
    do { \
        if (cond) { printf("  [OK]   %s\n", label); g_tests_passed++; } \
        else      { printf("  [FAIL] %s\n", label); g_tests_failed++; } \
    } while(0)

static int streq_free(char *s, const char *expected) {
    int ok = (s != NULL && strcmp(s, expected) == 0);
    free(s);
    return ok;
}

/* проверка дерева без других номерных модулей: эталон собирается парсером */
static void checkTreeEq(const char *label, Node *actual, const char *expectedInfix) {
    Node *expected = parseInfix(expectedInfix);
    int ok = (actual != NULL && expected != NULL && equalTree(actual, expected));
    CHECK(label, ok);
    freeTree(actual);
    freeTree(expected);
}

static void test_F(void)
{
    printf("\n=== ФОРМУЛЫ (ЛЗ №3, F) ===\n");

    /* М1: инфикс -> префикс */
    {
        char *r = convertInfixToPrefix("2*x+sin(x)");
        CHECK("M1: 2*x+sin(x)", streq_free(r, "+ * 2 x sin x"));
    }
    {
        char *r = convertInfixToPrefix("(x+1)*(y-2)");
        CHECK("M1: (x+1)*(y-2)", streq_free(r, "* + x 1 - y 2"));
    }
    {
        char *r = convertInfixToPrefix("logb(x,2)");
        CHECK("M1: logb(x,2)", streq_free(r, "logb x 2"));
    }

    /* М2: постфикс -> дерево (эталон - парсер, без М6) */
    checkTreeEq("M2: 2 x * x sin +", buildTreeFromPostfix("2 x * x sin +"), "2*x+sin(x)");
    checkTreeEq("M2: x 2 ^", buildTreeFromPostfix("x 2 ^"), "x^2");
    checkTreeEq("M2: -1 x *", buildTreeFromPostfix("-1 x *"), "-1*x");
    checkTreeEq("M2: logb x 2 logb", buildTreeFromPostfix("x 2 logb"), "logb(x,2)");

    /* М4: дерево -> постфикс */
    {
        Node *t = parseInfix("2*x+sin(x)");
        char *r = t ? buildPostfixFromTree(t) : NULL;
        CHECK("M4: 2*x+sin(x)", streq_free(r, "2 x * x sin +"));
        freeTree(t);
    }
    {
        Node *t = parseInfix("(-1)*(x+1)");
        char *r = t ? buildPostfixFromTree(t) : NULL;
        CHECK("M4: (-1)*(x+1)", streq_free(r, "-1 x 1 + *"));
        freeTree(t);
    }

    {
        Node *t = parseInfix("logb(x,2)");
        char *r = t ? buildPostfixFromTree(t) : NULL;
        CHECK("M4: logb(x,2)", streq_free(r, "x 2 logb"));
        freeTree(t);
    }

    /* М5: постфикс -> строка с полными скобками */
    {
        char *r = buildStringFromPostfix("2 x * x sin +");
        CHECK("M5: 2 x * x sin +", streq_free(r, "((2*x)+sin(x))"));
    }
    {
        char *r = buildStringFromPostfix("x y -");
        CHECK("M5: x y -", streq_free(r, "(x-y)"));
    }
    {
        char *r = buildStringFromPostfix("x 2 logb");
        CHECK("M5: logb", streq_free(r, "logb(x,2)"));
    }
    {
        char *r = buildStringFromPostfix("1/2 x *");
        CHECK("M5: дробный токен 1/2 в скобках", streq_free(r, "((1/2)*x)"));
    }
    {
        char *r = buildStringFromPostfix("-2 x *");
        CHECK("M5: отрицательное число в скобках", streq_free(r, "((-2)*x)"));
    }

    /* М6: дерево -> строка с полными скобками */
    {
        Node *t = parseInfix("2*x+sin(x)");
        char *r = t ? buildStringFromTree(t) : NULL;
        CHECK("M6: 2*x+sin(x)", streq_free(r, "((2*x)+sin(x))"));
        freeTree(t);
    }
    {
        Node *t = parseInfix("x*y*z-a/(b+c)");
        char *r = t ? buildStringFromTree(t) : NULL;
        CHECK("M6: x*y*z-a/(b+c)", streq_free(r, "(((x*y)*z)-(a/(b+c)))"));
        freeTree(t);
    }

    {
        Node *t = parseInfix("logb(x,2)");
        char *r = t ? buildStringFromTree(t) : NULL;
        CHECK("M6: logb(x,2)", streq_free(r, "logb(x,2)"));
        freeTree(t);
    }
    {
        Node *t = parseInfix("(-2)*x");
        char *r = t ? buildStringFromTree(t) : NULL;
        CHECK("M6: (-2)*x отрицательное в скобках", streq_free(r, "((-2)*x)"));
        freeTree(t);
    }
    {
        Node *t = makeBinary(N_MUL, parseNumberToken("1/2"), makeVar("x"));
        char *r = t ? buildStringFromTree(t) : NULL;
        CHECK("M6: дробный N_NUM в скобках", streq_free(r, "((1/2)*x)"));
        freeTree(t);
    }

    /* М3: производная без упрощения и печати другими модулями */
    {
        Node *t = parseInfix("x");
        checkTreeEq("M3: d/dx x", t ? differentiateTree(t, "x") : NULL, "1");
        freeTree(t);
    }
    {
        Node *t = parseInfix("sin(x)");
        checkTreeEq("M3: d/dx sin(x)", t ? differentiateTree(t, "x") : NULL, "1*cos(x)");
        freeTree(t);
    }
    {
        Node *t = parseInfix("x^2");
        checkTreeEq("M3: d/dx x^2", t ? differentiateTree(t, "x") : NULL, "2*x^1*1");
        freeTree(t);
    }
    {
        Node *t = parseInfix("ln(x)");
        checkTreeEq("M3: d/dx ln(x)", t ? differentiateTree(t, "x") : NULL, "1/x");
        freeTree(t);
    }
    {
        Node *t = parseInfix("tg(x)");
        checkTreeEq("M3: d/dx tg(x)", t ? differentiateTree(t, "x") : NULL, "1/cos(x)^2");
        freeTree(t);
    }
    {
        Node *t = parseInfix("logb(x,2)");
        checkTreeEq("M3: d/dx logb(x,2)", t ? differentiateTree(t, "x") : NULL, "1/ln(2)*(1/x)");
        freeTree(t);
    }

    /* М7: снятие скобок по ассоциативности умножения */
    {
        Node *t = parseInfix("(x*y)*z");
        char *r = t ? removeExtraParensByAssoc(t) : NULL;
        CHECK("M7: (x*y)*z", streq_free(r, "(x*y*z)"));
        freeTree(t);
    }
    {
        Node *t = parseInfix("x*(y*z)");
        char *r = t ? removeExtraParensByAssoc(t) : NULL;
        CHECK("M7: x*(y*z)", streq_free(r, "(x*y*z)"));
        freeTree(t);
    }
    {
        Node *t = parseInfix("a*(b*c)*d");
        char *r = t ? removeExtraParensByAssoc(t) : NULL;
        CHECK("M7: a*(b*c)*d", streq_free(r, "(a*b*c*d)"));
        freeTree(t);
    }

    /* М8: снятие скобок по приоритету операций */
    {
        Node *t = parseInfix("(2*x+sin(x))");
        char *r = t ? removeExtraParensByPriority(t) : NULL;
        CHECK("M8: (2*x+sin(x))", streq_free(r, "2*x+sin(x)"));
        freeTree(t);
    }
    {
        Node *t = parseInfix("((x^2)^3)");
        char *r = t ? removeExtraParensByPriority(t) : NULL;
        CHECK("M8: ((x^2)^3)", streq_free(r, "(x^2)^3"));
        freeTree(t);
    }
    {
        Node *t = parseInfix("x^(2^3)");
        char *r = t ? removeExtraParensByPriority(t) : NULL;
        CHECK("M8: x^(2^3) без скобок", streq_free(r, "x^2^3"));
        freeTree(t);
    }
    {
        Node *t = parseInfix("x-(y-z)");
        char *r = t ? removeExtraParensByPriority(t) : NULL;
        CHECK("M8: x-(y-z) со скобками", streq_free(r, "x-(y-z)"));
        freeTree(t);
    }

    {
        Node *t = makeBinary(N_POW, makeVar("x"), parseNumberToken("1/2"));
        char *r = t ? removeExtraParensByPriority(t) : NULL;
        CHECK("M8: x^(1/2) со скобками", streq_free(r, "x^(1/2)"));
        freeTree(t);
    }
    {
        Node *t = parseInfix("x^(-1)");
        char *r = t ? removeExtraParensByPriority(t) : NULL;
        CHECK("M8: x^-1 без скобок", streq_free(r, "x^-1"));
        freeTree(t);
    }

    /* М9: 0-слагаемые и 1-множители по дереву */
    {
        Node *t = parseInfix("0+x");
        checkTreeEq("M9: 0+x", t ? simplifyZeroOneInTree(t) : NULL, "x");
        freeTree(t);
    }
    {
        Node *t = parseInfix("5*x+0");
        checkTreeEq("M9: 5*x+0", t ? simplifyZeroOneInTree(t) : NULL, "5*x");
        freeTree(t);
    }
    {
        Node *t = parseInfix("x-0");
        checkTreeEq("M9: x-0", t ? simplifyZeroOneInTree(t) : NULL, "x-0");
        freeTree(t);
    }
    {
        Node *t = parseInfix("0-x");
        checkTreeEq("M9: 0-x", t ? simplifyZeroOneInTree(t) : NULL, "0-x");
        freeTree(t);
    }
    {
        Node *t = parseInfix("1*x");
        checkTreeEq("M9: 1*x", t ? simplifyZeroOneInTree(t) : NULL, "x");
        freeTree(t);
    }
    {
        Node *t = parseInfix("x*1");
        checkTreeEq("M9: x*1", t ? simplifyZeroOneInTree(t) : NULL, "x");
        freeTree(t);
    }
    {
        Node *t = parseInfix("sin(0+x)+1*y");
        checkTreeEq("M9: sin(0+x)+1*y", t ? simplifyZeroOneInTree(t) : NULL, "sin(x)+y");
        freeTree(t);
    }
    {
        Node *t = parseInfix("1/2+1/3");
        checkTreeEq("M9: числа не сворачиваются", t ? simplifyZeroOneInTree(t) : NULL, "1/2+1/3");
        freeTree(t);
    }

    /* М10: 0-слагаемые и 1-множители по постфиксу */
    {
        char *r = simplifyZeroOneInPostfix("0 x +");
        CHECK("M10: 0 x +", streq_free(r, "x"));
    }
    {
        char *r = simplifyZeroOneInPostfix("5 x * 0 +");
        CHECK("M10: 5 x * 0 +", streq_free(r, "5 x *"));
    }
    {
        char *r = simplifyZeroOneInPostfix("x 0 -");
        CHECK("M10: x 0 -", streq_free(r, "x 0 -"));
    }
    {
        char *r = simplifyZeroOneInPostfix("0 x -");
        CHECK("M10: 0 x -", streq_free(r, "0 x -"));
    }
    {
        char *r = simplifyZeroOneInPostfix("1 x *");
        CHECK("M10: 1 x *", streq_free(r, "x"));
    }
    {
        char *r = simplifyZeroOneInPostfix("x 1 *");
        CHECK("M10: x 1 *", streq_free(r, "x"));
    }
    {
        char *r = simplifyZeroOneInPostfix("0 x + 1 *");
        CHECK("M10: (0+x)*1 по постфиксу", streq_free(r, "x"));
    }
    {
        char *r = simplifyZeroOneInPostfix("2 3 +");
        CHECK("M10: числа не сворачиваются", streq_free(r, "2 3 +"));
    }

    /* М11: подобные по постфиксу */
    {
        char *r = combineLikeTermsInPostfix("x x +");
        CHECK("M11: x x +", streq_free(r, "2 x *"));
    }
    {
        char *r = combineLikeTermsInPostfix("2 x * 3 x * +");
        CHECK("M11: 2 x * 3 x * +", streq_free(r, "5 x *"));
    }
    {
        char *r = combineLikeTermsInPostfix("3 x * x -");
        CHECK("M11: 3 x * x -", streq_free(r, "2 x *"));
    }
    {
        char *r = combineLikeTermsInPostfix("x x -");
        CHECK("M11: x x -", streq_free(r, "0"));
    }
    {
        char *r = combineLikeTermsInPostfix("x 2 / x 2 / +");
        CHECK("M11: x/2 + x/2", streq_free(r, "x"));
    }
    {
        char *r = combineLikeTermsInPostfix("2 x * 3 y * +");
        CHECK("M11: непохожие не теряются", streq_free(r, "2 x * 3 y * +"));
    }
    {
        char *r = combineLikeTermsInPostfix("x sin x sin +");
        CHECK("M11: sin(x)+sin(x)", streq_free(r, "2 x sin *"));
    }

    /* М12: подобные по дереву, эталон - парсер, без М8 */
    {
        Node *t = parseInfix("2*x+3*x+x");
        checkTreeEq("M12: 2*x+3*x+x", t ? combineLikeTermsInTree(t) : NULL, "6*x");
        freeTree(t);
    }
    {
        Node *t = parseInfix("3*x-x");
        checkTreeEq("M12: 3*x-x", t ? combineLikeTermsInTree(t) : NULL, "2*x");
        freeTree(t);
    }
    {
        Node *t = parseInfix("x-x");
        checkTreeEq("M12: x-x", t ? combineLikeTermsInTree(t) : NULL, "0");
        freeTree(t);
    }
    {
        Node *t = parseInfix("x/2+x/2");
        checkTreeEq("M12: x/2+x/2", t ? combineLikeTermsInTree(t) : NULL, "x");
        freeTree(t);
    }
    {
        Node *t = parseInfix("x+y+x");
        checkTreeEq("M12: x+y+x", t ? combineLikeTermsInTree(t) : NULL, "2*x+y");
        freeTree(t);
    }

    /* М13: порядок множителей по заданию, эталон - парсер, без М8 */
    {
        Node *t = parseInfix("sin(x)*z*3*y");
        checkTreeEq("M13: sin(x)*z*3*y", t ? sortMultipliersInTree(t) : NULL, "3*y*z*sin(x)");
        freeTree(t);
    }
    {
        Node *t = parseInfix("sin(y)*ln(y)*2^y*y^2*sqrt(y)*y*5");
        checkTreeEq("M13: категории по заданию", t ? sortMultipliersInTree(t) : NULL,
                    "5*y*sqrt(y)*y^2*2^y*ln(y)*sin(y)");
        freeTree(t);
    }
    {
        Node *t = parseInfix("2^x*x^x");
        checkTreeEq("M13: x^x — степенная", t ? sortMultipliersInTree(t) : NULL, "x^x*2^x");
        freeTree(t);
    }
    {
        Node *t = parseInfix("ctg(y)*tg(y)*cos(y)*sin(y)");
        checkTreeEq("M13: тригонометрия sin<cos<tg<ctg", t ? sortMultipliersInTree(t) : NULL,
                    "sin(y)*cos(y)*tg(y)*ctg(y)");
        freeTree(t);
    }
    {
        Node *t = parseInfix("sqrt(y)*x*sqrt(x)*y");
        checkTreeEq("M13: sqrt рядом со своей переменной", t ? sortMultipliersInTree(t) : NULL,
                    "x*sqrt(x)*y*sqrt(y)");
        freeTree(t);
    }
    {
        Node *t = parseInfix("y*sqrt(x)");
        checkTreeEq("M13: sqrt(x) без множителя x", t ? sortMultipliersInTree(t) : NULL,
                    "sqrt(x)*y");
        freeTree(t);
    }
}

static void test_core_parser(void)
{
    printf("\n=== ЯДРО И ПАРСЕР (CORE) ===\n");

    {
        Node *t = parseInfix("1/2");
        CHECK("CORE: parseInfix 1/2 - это N_DIV(1,2)",
              t && t->kind == N_DIV && t->left && t->left->kind == N_NUM &&
              t->right && t->right->kind == N_NUM);
        freeTree(t);
    }
    {
        Node *t = parseNumberToken("1/2");
        char *r = t ? numNodeToString(t) : NULL;
        CHECK("CORE: токен 1/2 - один N_NUM", t && t->kind == N_NUM && streq_free(r, "1/2"));
        freeTree(t);
    }
    {
        Node *t = parseNumberToken("2/4");
        char *r = t ? numNodeToString(t) : NULL;
        CHECK("CORE: токен 2/4 сокращается в 1/2", streq_free(r, "1/2"));
        freeTree(t);
    }
    {
        TokenList tl = tokenizeString("2 x *");
        CHECK("CORE: tokenize без ошибки, 3 токена",
              tl.error == 0 && tl.count == 3 && strcmp(tl.tokens[0], "2") == 0);
        freeTokenList(&tl);
    }
    {
        TokenList tl = tokenizeString("");
        CHECK("CORE: tokenize пустого ввода - пустой список без ошибки",
              tl.error == 0 && tl.count == 0);
        freeTokenList(&tl);
    }
    {
        Node *a = parseInfix("x^2^3");
        Node *b = parseInfix("x^(2^3)");
        CHECK("CORE: ^ правоассоциативна", a && b && equalTree(a, b));
        freeTree(a);
        freeTree(b);
    }
    {
        Node *t = parseInfix("x+y");
        Node *c = t ? copyTree(t) : NULL;
        CHECK("CORE: copyTree равен оригиналу", t && c && equalTree(t, c));
        CHECK("CORE: dependsOnVar", t && dependsOnVar(t, "y") == 1 && dependsOnVar(t, "z") == 0);
        freeTree(t);
        freeTree(c);
    }
}

static void test_BIG_F(void)
{
    printf("\n=== БОЛЬШИЕ ЗНАЧЕНИЯ: ФОРМУЛЫ (BIG) ===\n");

    checkTreeEq("BIG F2: 27-разрядный токен",
                buildTreeFromPostfix("123456789123456789123456789 x +"),
                "123456789123456789123456789+x");
    {
        Node *t = parseInfix("123456789*x+987654321*x");
        checkTreeEq("BIG F12: коэффициенты", t ? combineLikeTermsInTree(t) : NULL, "1111111110*x");
        freeTree(t);
    }
    {
        char *r = combineLikeTermsInPostfix("123456789 x * 987654321 x * +");
        CHECK("BIG F11: коэффициенты", streq_free(r, "1111111110 x *"));
    }
    {
        Node *t = parseInfix("x^100");
        checkTreeEq("BIG F3: d/dx x^100", t ? differentiateTree(t, "x") : NULL, "100*x^99*1");
        freeTree(t);
    }
    {
        Node *t = parseInfix("z*123456789123456789123456789*y");
        checkTreeEq("BIG F13: большое число первым", t ? sortMultipliersInTree(t) : NULL,
                    "123456789123456789123456789*y*z");
        freeTree(t);
    }
}

int main(void)
{
    printf("  АВТОМАТИЧЕСКОЕ ТЕСТИРОВАНИЕ ЛЗ 3 (F)\n");

    test_F();
    test_core_parser();
    test_BIG_F();
    printf("  ИТОГ: пройдено %d, провалено %d\n", g_tests_passed, g_tests_failed);

    return (g_tests_failed == 0) ? 0 : 1;
}
