#pragma once

// текстовый слой: имена функций, строковый буфер для печати
// и токены префиксной/постфиксной записи

#include "formulaTypes.h"

const char* funcName(FuncKind f);  // F_TG -> "tg", F_LN -> "ln" и т.д.
FuncKind funcFromName(const char* name, int *ok);  // обратное преобразование имени
typedef struct { char* buf; size_t len; size_t cap; int error; } StrBuf;  // error=1 после отказа malloc/realloc
void sbInit(StrBuf* sb);
void sbAppend(StrBuf* sb, const char* s);
void sbAppendChar(StrBuf* sb, char c);
char* sbFinish(StrBuf* sb);  // malloc-строка или NULL при ошибке выделения памяти

typedef struct { char** tokens; int count; int capacity; int error; } TokenList;  // error=1 при отказе выделения памяти
TokenList tokenizeString(const char* s);  // потом обязательно freeTokenList; пустой ввод — пустой список с error=0
void freeTokenList(TokenList *tl);
int isNumberToken(const char* tok);  // постфиксный число-токен: целое (в т.ч. отрицательное) или дробь через '/'
int isVarToken(const char* tok);
int isBinaryOpToken(const char* tok);  // + - * / ^
int isFuncToken(const char* tok);  // sin cos tg ctg sqrt ln logb
Node* parseNumberToken(const char* tok);  // новый узел N_NUM или NULL
