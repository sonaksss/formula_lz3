#include "formulaNum.h"
#include "formulaNumInternal.h"
#include "formulaText.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

NUMBQ qCopyValue(const NUMBQ* src) {
    NUMBQ q;
    memset(&q, 0, sizeof(q));
    if (!src || !src->a.A || !src->b.A || src->a.n <= 0 || src->b.n <= 0) {
        return q;
    }
    q.a.b = src->a.b; q.a.n = src->a.n;
    q.a.A = (int *)malloc(sizeof(int) * (size_t)src->a.n);
    if (!q.a.A) {
        qFreeValue(&q);
        return q;
    }
    memcpy(q.a.A, src->a.A, sizeof(int) * (size_t)src->a.n);
    q.b.n = src->b.n;
    q.b.A = (int *)malloc(sizeof(int) * (size_t)src->b.n);
    if (!q.b.A) {
        qFreeValue(&q);
        return q;
    }
    memcpy(q.b.A, src->b.A, sizeof(int) * (size_t)src->b.n);
    return q;
}
void qFreeValue(NUMBQ* q) {
    if (!q) {
        return;
    }
    free(q->a.A); free(q->b.A);
    q->a.A = NULL; q->b.A = NULL; q->a.n = 0; q->b.n = 0; q->a.b = 0;
}

int qIsZero(const NUMBQ* q) {
    return q && q->a.A && q->a.n == 1 && q->a.A[0] == 0;
}
int qIsOne(const NUMBQ* q) {
    return q && q->a.A && q->b.A && !q->a.b &&
           q->a.n == 1 && q->a.A[0] == 1 && q->b.n == 1 && q->b.A[0] == 1;
}

char* qToString(const NUMBQ* q) {
    if (!q || !q->a.A || !q->b.A || q->a.n <= 0 || q->b.n <= 0) {
        return NULL;
    }
    StrBuf sb; sbInit(&sb);
    if (!sb.buf) {
        return NULL;
    }
    if (qIsZero(q)) {
        sbAppend(&sb, "0");
        return sbFinish(&sb);
    }
    if (q->a.b) {
        sbAppendChar(&sb, '-');
    }
    for (int i = q->a.n - 1; i >= 0; i--) {
        sbAppendChar(&sb, (char)('0' + q->a.A[i]));
    }
    if (!(q->b.n == 1 && q->b.A[0] == 1)) {
        sbAppendChar(&sb, '/');
        for (int i = q->b.n - 1; i >= 0; i--) {
            sbAppendChar(&sb, (char)('0' + q->b.A[i]));
        }
    }
    return sbFinish(&sb);
}

// числа из строк цифр (внутренние помощники)
// строка вида [+-]?ddd без пробелов; знак уходит в NUMBZ.b
static NUMBZ makeZfromStr(const char* s) {
    NUMBZ z;
    z.b = 0; z.n = 0; z.A = NULL;
    if (!s) {
        return z;
    }
    int neg = 0;
    if (*s == '-') {
        neg = 1;
        s++;
    } else if (*s == '+') {
        s++;
    }
    if (!*s) {
        return z;
    }
    for (const char* p = s; *p; p++) {
        if (!isdigit((unsigned char)*p)) {
            return z;
        }
    }

    while (s[0] == '0' && s[1] != '\0') {
        s++;
    }
    int len = (int)strlen(s);
    z.A = (int *)malloc(sizeof(int) * (size_t)len);
    if (!z.A) {
        return z;
    }
    z.n = len;
    for (int i = 0; i < len; i++) {
        z.A[i] = s[len - 1 - i] - '0';
    }
    if (len == 1 && z.A[0] == 0) {
        z.b = 0;
    } else {
        z.b = neg;
    }
    return z;
}
static NUMBN makeNfromStr(const char* s) {
    NUMBN n;
    n.n = 0; n.A = NULL;
    if (!s) {
        return n;
    }
    if (*s == '+' || *s == '-') {
        s++;
    }
    if (!*s) {
        return n;
    }
    for (const char* p = s; *p; p++) {
        if (!isdigit((unsigned char)*p)) {
            return n;
        }
    }
    while (s[0] == '0' && s[1] != '\0') {
        s++;
    }
    int len = (int)strlen(s);
    n.A = (int *)malloc(sizeof(int) * (size_t)len);
    if (!n.A) {
        return n;
    }
    n.n = len;
    for (int i = 0; i < len; i++) {
        n.A[i] = s[len - 1 - i] - '0';
    }
    return n;
}
// собрать NUMBQ из строк числителя/знаменателя, сократить через RED_Q_Q
// вернуть malloc-NUMBQ* или NULL; знак знаменателя унести в числитель
NUMBQ* qFromStrings(const char* numStr, const char* denStr) {
    if (!numStr || !denStr) {
        return NULL;
    }
    int denNeg = 0;
    const char* ds = denStr;
    if (*ds == '-') {
        denNeg = 1;
        ds++;
    } else if (*ds == '+') {
        ds++;
    }
    {
        const char* p = numStr;
        if (*p == '-' || *p == '+') {
            p++;
        }
        if (!*p) {
            return NULL;
        }
        for (; *p; p++) {
            if (!isdigit((unsigned char)*p)) {
                return NULL;
            }
        }
        p = ds;
        if (!*p) {
            return NULL;
        }
        for (; *p; p++) {
            if (!isdigit((unsigned char)*p)) {
                return NULL;
            }
        }
    }

    {
        const char* p = ds; int allzero = 1;
        while (*p) {
            if (*p != '0') {
                allzero = 0;
            }
            p++;
        }
        if (allzero) {
            return NULL;
        }
    }
    NUMBQ raw;
    raw.a = makeZfromStr(numStr);
    raw.b = makeNfromStr(ds);
    if (!raw.a.A || !raw.b.A) {
        free(raw.a.A);
        free(raw.b.A);
        return NULL;
    }
    if (denNeg && !(raw.a.n == 1 && raw.a.A[0] == 0)) {
        raw.a.b = !raw.a.b;
    }
    NUMBQ* res = RED_Q_Q(&raw);
    free(raw.a.A);
    free(raw.b.A);
    return res;
}
