/* ENCODING: UTF-8 */

#include "stringfunc.h"
#include <stdio.h>

static void print_usage(void) {
    fprintf(stderr, "Используйте: ./main <маршрут> [параметр] < input > output\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_usage();
        return ERR_ARGS;
    }

    const char *route = argv[1];

    int is_valid = (my_strcmp(route, "1") == 0 ||
                    my_strcmp(route, "2/4") == 0 ||
                    my_strcmp(route, "3/7") == 0 ||
                    my_strcmp(route, "4/1") == 0);

    if (!is_valid) {
        fprintf(stderr, "Ошибка: маршрут не входит в вариант.\n");
        return ERR_ROUTE;
    }

    if (argc > 2) {
        fprintf(stderr, "Ошибка: маршрут не требует параметр.\n");
        print_usage();
        return ERR_ARGS;
    }

    if (my_strcmp(route, "1") == 0) {
        return task_1(stdin, stdout);
    }
    if (my_strcmp(route, "2/4") == 0) {
        return task_2_4(stdin, stdout);
    }
    if (my_strcmp(route, "3/7") == 0) {
        return task_3_7(stdin, stdout);
    }
    if (my_strcmp(route, "4/1") == 0) {
        return task_4_1(stdin, stdout);
    }

    return ERR_ROUTE;
}
