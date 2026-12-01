#include <stdlib.h>
#include <unistd.h>
#include "common.h"
#include "contracts.h"

int main(void) {
    write_str(STDOUT_FILENO,
              "Программа 1 (линковка на этапе компиляции).\n"
              "Команды:\n"
              "  1 a b e        - интеграл sin(x) на [a, b] с шагом e\n"
              "  2 x1 x2 ... xn - сортировка массива целых чисел\n"
              "  Ctrl+D         - выход\n\n");

    int eof_flag = 0;
    while (!eof_flag) {
        char *line = read_dynamic_line(STDIN_FILENO, &eof_flag);
        if (line == NULL) {
            break;
        }
        process_command_line(line, sin_integral, sort);
        free(line);
    }

    return EXIT_SUCCESS;
}
