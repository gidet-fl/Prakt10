#ifndef STRINGFUNC_H
#define STRINGFUNC_H

#include <stdio.h>

#define ERR_OK 0
#define ERR_IO 1
#define ERR_ARGS 2
#define ERR_ROUTE 4

int my_strlen(const char *s);
int my_strcmp(const char *s1, const char *s2);
void my_strcpy(char *dst, const char *src);
int my_strchr_index(const char *s, char c);
int my_isspace(char c);
int my_isdigit(char c);

/* Задача 1: посчитать частоту каждого символа во входном тексте */
int task_1(FILE *in, FILE *out);

/* Задача 2/4: удалить первую букву каждого базового слова */
int task_2_4(FILE *in, FILE *out);

/* Задача 3/7: вычислить количество базовых слов между первой и последней запятой */
int task_3_7(FILE *in, FILE *out);

/* Задача 4/1: реверсировать каждое базовое слово */
int task_4_1(FILE *in, FILE *out);

#endif
