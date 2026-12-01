#include <ctype.h>
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "common.h"
#include "contracts.h"

static const char *LIB_PATHS[] = { "./lib1.so", "./lib2.so" };

static int load_library(const char *path,
                        void **out_handle,
                        sin_integral_func *out_integral,
                        sort_func *out_sort) {
    void *new_handle = dlopen(path, RTLD_LOCAL | RTLD_NOW);
    if (new_handle == NULL) {
        char err_buf[256];
        snprintf(err_buf, sizeof(err_buf), "Ошибка загрузки %s: %s\n", path, dlerror());
        write_str(STDERR_FILENO, err_buf);
        return 0;
    }

    dlerror();
    sin_integral_func new_integral = (sin_integral_func)dlsym(new_handle, "sin_integral");
    if (dlerror() != NULL || new_integral == NULL) {
        write_str(STDERR_FILENO, "Ошибка: функция sin_integral не найдена.\n");
        dlclose(new_handle);
        return 0;
    }

    sort_func new_sort = (sort_func)dlsym(new_handle, "sort");
    if (dlerror() != NULL || new_sort == NULL) {
        write_str(STDERR_FILENO, "Ошибка: функция sort не найдена.\n");
        dlclose(new_handle);
        return 0;
    }

    *out_handle = new_handle;
    *out_integral = new_integral;
    *out_sort = new_sort;
    return 1;
}

int main(void) {
    int current_index = 0;
    void *lib_handle = NULL;
    sin_integral_func current_integral = NULL;
    sort_func current_sort = NULL;

    if (!load_library(LIB_PATHS[current_index], &lib_handle, &current_integral, &current_sort)) {
        return EXIT_FAILURE;
    }

    write_str(STDOUT_FILENO,
              "Программа №2 (динамическая загрузка в рантайме).\n"
              "Команды:\n"
              "  0              - переключить реализацию библиотеки\n"
              "  1 a b e        - интеграл sin(x) на [a, b] с шагом e\n"
              "  2 x1 x2 ... xn - сортировка массива целых чисел\n"
              "  Ctrl+D         - выход\n\n");

    int eof_flag = 0;
    while (!eof_flag) {
        char *line = read_dynamic_line(STDIN_FILENO, &eof_flag);
        if (line == NULL) {
            break;
        }

        const char *ptr = line;
        while (*ptr != '\0' && isspace((unsigned char)*ptr)) {
            ptr++;
        }

        if (*ptr == '0') {
            const char *after_zero = ptr + 1;
            while (*after_zero != '\0' && isspace((unsigned char)*after_zero)) {
                after_zero++;
            }
            if (*after_zero == '\0') {
                int next_index = 1 - current_index;
                void *next_handle = NULL;
                sin_integral_func next_integral = NULL;
                sort_func next_sort = NULL;

                if (load_library(LIB_PATHS[next_index], &next_handle, &next_integral, &next_sort)) {
                    dlclose(lib_handle);
                    lib_handle = next_handle;
                    current_integral = next_integral;
                    current_sort = next_sort;
                    current_index = next_index;

                    char msg[128];
                    snprintf(msg, sizeof(msg), "Переключено на %s (реализация №%d)\n",
                             LIB_PATHS[current_index], current_index + 1);
                    write_str(STDOUT_FILENO, msg);
                } else {
                    write_str(STDERR_FILENO, "Переключение отменено.\n");
                }
                free(line);
                continue;
            }
        }

        process_command_line(line, current_integral, current_sort);
        free(line);
    }

    if (lib_handle != NULL) {
        dlclose(lib_handle);
    }

    return EXIT_SUCCESS;
}
