#include "formulaText.h"
#include "formulaNode.h"
#include "formulaNumInternal.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

const char* funcName(FuncKind f) {
    switch (f) {
        case F_SIN: return "sin";
        case F_COS: return "cos";
        case F_TG: return "tg";
        case F_CTG: return "ctg";
        case F_SQRT: return "sqrt";
        case F_LN: return "ln";
    }
    return "?";
}

FuncKind funcFromName(const char* name, int *ok) {
    *ok = 1;
    if (strcmp(name, "sin") == 0) {
        return F_SIN;
    }
    if (strcmp(name, "cos") == 0) {
        return F_COS;
    }
    if (strcmp(name, "tg") == 0) {
        return F_TG;
    }
    if (strcmp(name, "ctg") == 0) {
        return F_CTG;
    }
    if (strcmp(name, "sqrt") == 0) {
        return F_SQRT;
    }
    if (strcmp(name, "ln") == 0) {
        return F_LN;
    }
    *ok = 0; return F_SIN;
}

// строковый буфер
void sbInit(StrBuf* sb) {
    if (!sb) {
        return;
    }
    sb->cap = 64; sb->len = 0; sb->error = 0;
    sb->buf = (char*)malloc(sb->cap);
    if (!sb->buf) {
        sb->cap = 0;
        sb->error = 1;
        return;
    }
    sb->buf[0] = '\0';
}
void sbAppend(StrBuf* sb, const char* s) {
    if (!sb || sb->error) {
        return;
    }
    if (!s || !sb->buf) {
        sb->error = 1;
        return;
    }
    size_t n = strlen(s);
    while (sb->len + n + 1 > sb->cap) {
        size_t newcap = sb->cap ? sb->cap * 2 : 64;
        char* tmp = (char*)realloc(sb->buf, newcap);
        if (!tmp) {
            sb->error = 1;
            return;
        }
        sb->buf = tmp;
        sb->cap = newcap;
    }
    memcpy(sb->buf + sb->len, s, n); sb->len += n; sb->buf[sb->len] = '\0';
}
void sbAppendChar(StrBuf* sb, char c) { char tmp[2] = {c, '\0'}; sbAppend(sb, tmp); }
char* sbFinish(StrBuf* sb) {
    if (!sb) {
        return NULL;
    }
    if (sb->error) {
        free(sb->buf);
        sb->buf = NULL; sb->len = sb->cap = 0; sb->error = 0;
        return NULL;
    }
    char* r = sb->buf;
    sb->buf = NULL; sb->len = sb->cap = 0; sb->error = 0;
    return r;
}

// токены префиксной и постфиксной записи
static int tokenListPush(TokenList *tl, const char* tok);
TokenList tokenizeString(const char* s) {
    TokenList tl; tl.tokens = NULL; tl.count = 0; tl.capacity = 0; tl.error = 0;
    if (!s) {
        return tl;
    }
    const char* p = s;
    while (*p) {
        while (*p && isspace((unsigned char)*p)) {
            p++;
        }
        if (!*p) {
            break;
        }
        const char* st = p;
        while (*p && !isspace((unsigned char)*p)) {
            p++;
        }
        size_t n = (size_t)(p - st);
        char* tok = (char*)malloc(n + 1);
        if (!tok) {
            freeTokenList(&tl);
            tl.error = 1;
            return tl;
        }
        memcpy(tok, st, n); tok[n] = '\0';
        int rc = tokenListPush(&tl, tok);
        free(tok);
        if (rc != 0) {
            freeTokenList(&tl);
            tl.error = 1;
            return tl;
        }
    }
    return tl;
}
static int tokenListPush(TokenList *tl, const char* tok) {
    if (!tl || !tok) {
        return -1;
    }
    if (tl->count >= tl->capacity) {
        int newcap = tl->capacity ? tl->capacity * 2 : 16;
        char** tmp = (char**)realloc(tl->tokens, (size_t)newcap * sizeof(char*));
        if (!tmp) {
            return -1;
        }
        tl->tokens = tmp;
        tl->capacity = newcap;
    }
    char* copy = (char*)malloc(strlen(tok) + 1);
    if (!copy) {
        return -1;
    }
    strcpy(copy, tok);
    tl->tokens[tl->count++] = copy;
    return 0;
}
void freeTokenList(TokenList *tl) {
    if (!tl) {
        return;
    }
    for (int i = 0; i < tl->count; i++) {
        free(tl->tokens[i]);
    }
    free(tl->tokens); tl->tokens = NULL; tl->count = tl->capacity = 0; tl->error = 0;
}

int isNumberToken(const char* tok) {
    if (!tok || !*tok) {
        return 0;
    }
    int i = 0;
    if (tok[i] == '-' || tok[i] == '+') {
        i++;
    }
    if (!isdigit((unsigned char)tok[i])) {
        return 0;
    }
    while (isdigit((unsigned char)tok[i])) {
        i++;
    }
    if (tok[i] == '/') {
        i++;
        if (tok[i] == '-' || tok[i] == '+') {
            i++;
        }
        if (!isdigit((unsigned char)tok[i])) {
            return 0;
        }
        while (isdigit((unsigned char)tok[i])) {
            i++;
        }
    }
    return tok[i] == '\0';
}
int isVarToken(const char* tok) {
    if (!tok || !(isalpha((unsigned char)tok[0]) || tok[0] == '_')) {
        return 0;
    }
    for (int i = 1; tok[i]; i++) {
        if (!(isalnum((unsigned char)tok[i]) || tok[i] == '_')) {
            return 0;
        }
    }
    int ok; funcFromName(tok, &ok);
    if (ok) {
        return 0;
    }
    if (strcmp(tok, "logb") == 0) {
        return 0;
    }
    return 1;
}
int isBinaryOpToken(const char* tok) {
    return tok && (strcmp(tok, "+") == 0 || strcmp(tok, "-") == 0 ||
                   strcmp(tok, "*") == 0 || strcmp(tok, "/") == 0 || strcmp(tok, "^") == 0);
}
int isFuncToken(const char* tok) {
    if (!tok) {
        return 0;
    }
    int ok; funcFromName(tok, &ok);
    return ok || strcmp(tok, "logb") == 0;
}
Node* parseNumberToken(const char* tok) {
    if (!isNumberToken(tok)) {
        return NULL;
    }
    const char* slash = strchr(tok, '/');
    if (slash) {
        size_t nl = (size_t)(slash - tok);
        char* ns = (char*)malloc(nl + 1);
        if (!ns) {
            return NULL;
        }
        memcpy(ns, tok, nl); ns[nl] = '\0';
        NUMBQ* h = qFromStrings(ns, slash + 1);
        free(ns);
        if (!h) {
            return NULL;
        }
        return takeNumQ(h);
    }
    NUMBQ* h = qFromStrings(tok, "1");
    if (!h) {
        return NULL;
    }
    return takeNumQ(h);
}
