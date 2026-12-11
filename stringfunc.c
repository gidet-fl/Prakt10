#include "stringfunc.h"

#define MAX_LINE 4096
#define MAX_CHARS 1024

int my_strlen(const char *s) {
    int len = 0;
    while (s[len] != '\0') {
        len++;
    }
    return len;
}

int my_strcmp(const char *s1, const char *s2) {
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0') {
        if ((unsigned char)s1[i] != (unsigned char)s2[i]) {
            return (unsigned char)s1[i] - (unsigned char)s2[i];
        }
        i++;
    }
    return (unsigned char)s1[i] - (unsigned char)s2[i];
}

void my_strcpy(char *dst, const char *src) {
    int i = 0;
    while (src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

int my_strchr_index(const char *s, char c) {
    int i = 0;
    while (s[i] != '\0') {
        if (s[i] == c) {
            return i;
        }
        i++;
    }
    return -1;
}

int my_isspace(char c) {
    return (c == ' ' || c == '\t' || c == '\n' || c == '\r');
}

int my_isdigit(char c) {
    return (c >= '0' && c <= '9');
}

static int utf8_len(unsigned char c) {
    if (c < 128) return 1;
    if (c >= 192 && c < 224) return 2;
    if (c >= 224 && c < 240) return 3;
    if (c >= 240) return 4;
    return 1;
}

static int is_letter(const char *s, int pos, int len) {
    unsigned char b1 = (unsigned char)s[pos];
    if (len == 1) {
        return ((b1 >= 'A' && b1 <= 'Z') || (b1 >= 'a' && b1 <= 'z'));
    }
    if (len == 2) {
        unsigned char b2 = (unsigned char)s[pos + 1];
        if (b1 == 208 && ((b2 >= 144 && b2 <= 191) || b2 == 129)) {
            return 1;
        }
        if (b1 == 209 && ((b2 >= 128 && b2 <= 143) || b2 == 145)) {
            return 1;
        }
    }
    return 0;
}

static int same_char(const char a[5], const char b[5]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return 0;
        }
        i++;
    }
    return (a[i] == '\0' && b[i] == '\0');
}

static int compare_char(const char a[5], const char b[5]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if ((unsigned char)a[i] != (unsigned char)b[i]) {
            return (unsigned char)a[i] - (unsigned char)b[i];
        }
        i++;
    }
    return (unsigned char)a[i] - (unsigned char)b[i];
}

/* Задача 1: посчитать частоту каждого символа во входном тексте */
int task_1(FILE *in, FILE *out) {
    char line[MAX_LINE];
    char symbols[MAX_CHARS][5];
    int counts[MAX_CHARS];
    int unique_count = 0;

    while (fgets(line, MAX_LINE, in) != NULL) {
        int i = 0;
        while (line[i] != '\0') {
            int len = utf8_len((unsigned char)line[i]);
            if (line[i + 1] == '\0' && len > 1) {
                len = 1;
            }

            char cur[5];
            for (int b = 0; b < len; b++) {
                cur[b] = line[i + b];
            }
            cur[len] = '\0';

            int found = -1;
            for (int k = 0; k < unique_count; k++) {
                if (same_char(symbols[k], cur)) {
                    found = k;
                    break;
                }
            }

            if (found != -1) {
                counts[found]++;
            } else if (unique_count < MAX_CHARS) {
                my_strcpy(symbols[unique_count], cur);
                counts[unique_count] = 1;
                unique_count++;
            }
            i += len;
        }
    }

    if (ferror(in)) {
        return ERR_IO;
    }

    /* Порядок вывода: по возрастанию числового кода байтов символа */
    for (int i = 0; i < unique_count; i++) {
        for (int j = 0; j + 1 < unique_count - i; j++) {
            if (compare_char(symbols[j], symbols[j + 1]) > 0) {
                char tmp_sym[5];
                my_strcpy(tmp_sym, symbols[j]);
                my_strcpy(symbols[j], symbols[j + 1]);
                my_strcpy(symbols[j + 1], tmp_sym);

                int tmp_cnt = counts[j];
                counts[j] = counts[j + 1];
                counts[j + 1] = tmp_cnt;
            }
        }
    }

    for (int i = 0; i < unique_count; i++) {
        if (symbols[i][0] == '\n' && symbols[i][1] == '\0') {
            fprintf(out, "\\n\t%d\n", counts[i]);
        } else if (symbols[i][0] == '\t' && symbols[i][1] == '\0') {
            fprintf(out, "\\t\t%d\n", counts[i]);
        } else if (symbols[i][0] == '\r' && symbols[i][1] == '\0') {
            fprintf(out, "\\r\t%d\n", counts[i]);
        } else {
            fputs(symbols[i], out);
            fprintf(out, "\t%d\n", counts[i]);
        }
    }

    return ERR_OK;
}

/* Задача 2/4: удалить первую букву каждого базового слова */
int task_2_4(FILE *in, FILE *out) {
    char line[MAX_LINE];
    int in_word = 0;

    while (fgets(line, MAX_LINE, in) != NULL) {
        int i = 0;
        while (line[i] != '\0') {
            int len = utf8_len((unsigned char)line[i]);
            if (line[i + 1] == '\0' && len > 1) {
                len = 1;
            }

            char cur[5];
            for (int b = 0; b < len; b++) {
                cur[b] = line[i + b];
            }
            cur[len] = '\0';

            int let = is_letter(line, i, len);
            int dig = (len == 1 && my_isdigit(line[i]));

            if (let || dig) {
                if (!in_word) {
                    in_word = 1;
                    if (!let) {
                        fputs(cur, out);
                    }
                } else {
                    fputs(cur, out);
                }
            } else {
                in_word = 0;
                fputs(cur, out);
            }
            i += len;
        }
    }

    if (ferror(in)) {
        return ERR_IO;
    }
    return ERR_OK;
}

/* Задача 3/7: вычислить количество базовых слов между первой и последней запятой */
int task_3_7(FILE *in, FILE *out) {
    char line[MAX_LINE];
    int comma_count = 0;
    int in_word = 0;
    int words_after_first = 0;
    int words_between = 0;

    while (fgets(line, MAX_LINE, in) != NULL) {
        int i = 0;
        while (line[i] != '\0') {
            int len = utf8_len((unsigned char)line[i]);
            if (line[i + 1] == '\0' && len > 1) {
                len = 1;
            }

            if (len == 1 && line[i] == ',') {
                in_word = 0;
                comma_count++;
                if (comma_count == 1) {
                    words_after_first = 0;
                } else {
                    words_between = words_after_first;
                }
                i++;
                continue;
            }

            int let = is_letter(line, i, len);
            int dig = (len == 1 && my_isdigit(line[i]));

            if (let || dig) {
                if (!in_word) {
                    in_word = 1;
                    if (comma_count >= 1) {
                        words_after_first++;
                    }
                }
            } else {
                in_word = 0;
            }
            i += len;
        }
    }

    if (ferror(in)) {
        return ERR_IO;
    }

    if (comma_count < 2) {
        fprintf(out, "0\n");
    } else {
        fprintf(out, "%d\n", words_between);
    }

    return ERR_OK;
}

/* Задача 4/1: реверсировать каждое базовое слово */
int task_4_1(FILE *in, FILE *out) {
    char line[MAX_LINE];
    char word[MAX_LINE][5];
    int w_count = 0;

    while (fgets(line, MAX_LINE, in) != NULL) {
        int i = 0;
        while (line[i] != '\0') {
            int len = utf8_len((unsigned char)line[i]);
            if (line[i + 1] == '\0' && len > 1) {
                len = 1;
            }

            char cur[5];
            for (int b = 0; b < len; b++) {
                cur[b] = line[i + b];
            }
            cur[len] = '\0';

            int let = is_letter(line, i, len);
            int dig = (len == 1 && my_isdigit(line[i]));

            if (let || dig) {
                if (w_count < MAX_LINE) {
                    my_strcpy(word[w_count], cur);
                    w_count++;
                }
            } else {
                while (w_count > 0) {
                    w_count--;
                    fputs(word[w_count], out);
                }
                fputs(cur, out);
            }
            i += len;
        }
    }

    while (w_count > 0) {
        w_count--;
        fputs(word[w_count], out);
    }

    if (ferror(in)) {
        return ERR_IO;
    }
    return ERR_OK;
}
