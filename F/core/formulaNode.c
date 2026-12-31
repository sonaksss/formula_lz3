#include "formulaNode.h"
#include "formulaNum.h"
#include "formulaNumInternal.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// внутреннее сравнение NUMBQ для equalTree
static int digitsEqual(const int *a, int an, const int *b, int bn) {
    if (an != bn) {
        return 0;
    }
    for (int i = 0; i < an; i++) {
        if (a[i] != b[i]) {
            return 0;
        }
    }
    return 1;
}
static int qEqual(const NUMBQ* a, const NUMBQ* b) {
    if (!a || !b || !a->a.A || !b->a.A || !a->b.A || !b->b.A) {
        return 0;
    }
    int asign = a->a.b;
    if (qIsZero(a)) {
        asign = 0;
    }
    int bsign = b->a.b;
    if (qIsZero(b)) {
        bsign = 0;
    }
    return asign == bsign &&
           digitsEqual(a->a.A, a->a.n, b->a.A, b->a.n) &&
           digitsEqual(a->b.A, a->b.n, b->b.A, b->b.n);
}

static Node* newNode(NodeKind kind) {
    Node* t = (Node*)calloc(1, sizeof(Node));
    if (!t) {
        return NULL;
    }
    t->kind = kind;
    return t;
}
Node* makeNumCopyQ(const NUMBQ* q) {
    if (!q || !q->a.A || !q->b.A) {
        return NULL;
    }
    Node* t = newNode(N_NUM);
    if (!t) {
        return NULL;
    }
    t->val = qCopyValue(q);
    if (!t->val.a.A || !t->val.b.A) {
        qFreeValue(&t->val);
        free(t);
        return NULL;
    }
    return t;
}
Node* takeNumQ(NUMBQ* q) {
    if (!q) {
        return NULL;
    }
    if (!q->a.A || !q->b.A || q->a.n <= 0 || q->b.n <= 0) {
        qFreeValue(q);
        free(q);
        return NULL;
    }
    Node* t = newNode(N_NUM);
    if (!t) {
        qFreeValue(q);
        free(q);
        return NULL;
    }
    t->val = *q;
    free(q);
    return t;
}
static Node* makeNum(long long p, long long q) {
    char ps[32], qs[32];
    if (q == 0) {
        return NULL;
    }
    snprintf(ps, sizeof(ps), "%lld", p);
    snprintf(qs, sizeof(qs), "%lld", q);
    NUMBQ* h = qFromStrings(ps, qs);
    if (!h) {
        return NULL;
    }
    return takeNumQ(h);
}
Node* makeNumInt(long long v) { return makeNum(v, 1); }

Node* makeVar(const char* name) {
    if (!name || !name[0] || strlen(name) >= sizeof(((Node*)0)->var)) {
        return NULL;
    }
    Node* t = newNode(N_VAR);
    if (!t) {
        return NULL;
    }
    if (name) {
        strncpy(t->var, name, sizeof(t->var) - 1);
    }
    t->var[sizeof(t->var) - 1] = '\0';
    return t;
}
Node* makeBinary(NodeKind kind, Node* left, Node* right) {
    if (left == NULL || right == NULL) {
        freeTree(left);
        freeTree(right);
        return NULL;
    }
    Node* t = newNode(kind);
    if (!t) {
        freeTree(left);
        freeTree(right);
        return NULL;
    }
    t->left = left; t->right = right; return t;
}
Node* makeFunc(FuncKind func, Node* child) {
    if (child == NULL) {
        return NULL;
    }
    Node* t = newNode(N_FUNC);
    if (!t) {
        freeTree(child);
        return NULL;
    }
    t->func = func; t->left = child; return t;
}
Node* makeLogBase(Node* arg, Node* base) {
    if (arg == NULL || base == NULL) {
        freeTree(arg);
        freeTree(base);
        return NULL;
    }
    Node* t = newNode(N_LOGB);
    if (!t) {
        freeTree(arg);
        freeTree(base);
        return NULL;
    }
    t->left = arg; t->right = base; return t;
}

Node* cloneNode(Node* t) {
    if (!t) {
        return NULL;
    }
    Node* c = newNode(t->kind);
    if (!c) {
        return NULL;
    }
    c->func = t->func;
    memcpy(c->var, t->var, sizeof(c->var));
    if (t->kind == N_NUM) {
        c->val = qCopyValue(&t->val);
        if (!c->val.a.A || !c->val.b.A) {
            qFreeValue(&c->val);
            free(c);
            return NULL;
        }
    }
    return c;
}
Node* copyTree(Node* t) {
    if (!t) {
        return NULL;
    }
    Node* c = cloneNode(t);
    if (!c) {
        return NULL;
    }
    c->left = copyTree(t->left);
    c->right = copyTree(t->right);
    if ((t->left && !c->left) || (t->right && !c->right)) {
        freeTree(c);
        return NULL;
    }
    return c;
}
void freeTree(Node* t) {
    if (!t) {
        return;
    }
    freeTree(t->left);
    freeTree(t->right);
    if (t->kind == N_NUM) {
        qFreeValue(&t->val);
    }
    free(t);
}
int equalTree(Node* a, Node* b) {
    if (!a && !b) {
        return 1;
    }
    if (!a || !b) {
        return 0;
    }
    if (a->kind != b->kind) {
        return 0;
    }
    switch (a->kind) {
        case N_NUM: return qEqual(&a->val, &b->val);
        case N_VAR: return strcmp(a->var, b->var) == 0;
        case N_FUNC: return a->func == b->func && equalTree(a->left, b->left);
        default: return equalTree(a->left, b->left) && equalTree(a->right, b->right);
    }
}
int dependsOnVar(Node* t, const char* varName) {
    if (!t || !varName) {
        return 0;
    }
    if (t->kind == N_VAR) {
        return strcmp(t->var, varName) == 0;
    }
    return dependsOnVar(t->left, varName) || dependsOnVar(t->right, varName);
}
int isNumNode(Node* t) { return t && t->kind == N_NUM; }
int isVarNode(Node* t) { return t && t->kind == N_VAR; }
int isZeroNode(Node* t) { return t && t->kind == N_NUM && qIsZero(&t->val); }
int isOneNode(Node* t) { return t && t->kind == N_NUM && qIsOne(&t->val); }

char* numNodeToString(Node* t) {
    if (!t || t->kind != N_NUM) {
        return NULL;
    }
    return qToString(&t->val);
}
