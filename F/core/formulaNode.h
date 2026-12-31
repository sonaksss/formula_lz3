#pragma once

/*
узлы дерева: создание, копирование, освобождение, сравнение, проверки
конструкторы забирают детей себе, входные деревья не меняются
makeBinary/makeFunc/makeLogBase забирают детей даже при возврате NULL
(сами делают freeTree), при NULL детей ещё раз освобождать не надо;
один и тот же указатель нельзя передавать как двух детей
дробь двумя способами: parseInfix("1/2") - это N_DIV(1, 2), а постфиксный
токен "1/2" - один N_NUM(1/2); переразбор напечатанного дробного N_NUM
смысл сохраняет, структуру дерева - нет
*/

#include "formulaTypes.h"

Node* makeNumInt(long long v);  // узел-число v
Node* makeNumCopyQ(const NUMBQ* q);  // узел-число, глубокая копия значения q
Node* takeNumQ(NUMBQ* q);  // q (malloc) забирается во владение; NULL при q == NULL
Node* makeVar(const char* name);
Node* makeBinary(NodeKind kind, Node* left, Node* right);
Node* makeFunc(FuncKind func, Node* child);
Node* makeLogBase(Node* arg, Node* base);  // узел logb: аргумент, основание

Node* copyTree(Node* t);  // глубокое дерево
Node* cloneNode(Node* t);  // один узел без детей; NUMBQ скопирован, если узел числовой
void freeTree(Node* t);
int equalTree(Node* a, Node* b);
int dependsOnVar(Node* t, const char* varName);

int isNumNode(Node* t);
int isVarNode(Node* t);
int isZeroNode(Node* t);  // узел-число равен 0
int isOneNode(Node* t);  // узел-число равен 1

char* numNodeToString(Node* t);  // malloc-строка числового узла; NULL, если узел не N_NUM